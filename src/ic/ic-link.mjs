// The Internet Computer link (docs/IC.md): the Node build's application objects relinked
// with the edge runtime's single-threaded Lean runtime and Lasm's C host for canisters
// into a module that imports nothing but the System API ("ic0").
//
//   1. The program's objects, as in the WASI link (src/wasi/wasi-link.mjs). Their canister_*
//      symbols are the canister's entry points (ic-entries.mjs).
//   2. clang compiles the host (lasm_ic*.c), the System API's glue for Lean code, the
//      module's exports, the Node build's initializer wrappers in their compact form
//      (src/edge/edge-initializers.mjs, as in the edge link) and Lasm's mimalloc.
//   3. wasm-ld links them with the archives that the WASI link uses.
//   4. lower-atomics.mjs and wasm-opt make it a module without threads and exceptions, and a
//      wasm32 one unless `--wasm64` is given.
//   5. The program is started once, on a stand-in for the System API, to read the metadata
//      it declares (ic-describe.mjs). wasm-opt -O3 then optimizes it, without the function
//      that was called for that.
import { existsSync, readFileSync, writeFileSync, mkdirSync } from 'node:fs';
import { basename, join } from 'node:path';
import { execFileSync } from 'node:child_process';
import { fileURLToPath } from 'node:url';
import { executableName } from '../platform.mjs';
import { jsRuntime } from '../js-runtime.mjs';
import { icGlueSource, glueLinkFlags } from '../lasm-library.mjs';
import { emscriptenResponseFile } from '../link-driver/link.mjs';
import { linkEvidenceDirectory, saveLinkEvidence, testUnoptimized } from '../test-switches.mjs';
import { compactInitializerWrappers } from '../edge/edge-initializers.mjs';
import { lowerAtomics, moduleImports, keepExports } from '../wasi/lower-atomics.mjs';
import { systemLibraries, inputFeatures, readResponse } from '../wasi/wasi-link.mjs';
import { targetStampObject, targetStampSource } from '../target-stamp.mjs';
import { mimallocSettings, mimallocSources, mimallocClangArguments, mimallocUnits } from '../mimalloc/mimalloc.mjs';
import { canisterEntries, entriesSource } from './ic-entries.mjs';
import { describeModule } from './ic-describe.mjs';

const here = fileURLToPath(new URL('./', import.meta.url));
const hostSources = ['lasm_ic_slots.c', 'lasm_ic.c', 'lasm_ic_libc.c', 'lasm_ic0.c'];
/** Every file whose contents decide the program: part of its cache identity. */
export const icSources = [...hostSources, 'lasm_ic.h', 'ic0.h', 'ic-link.mjs', 'ic-entries.mjs', 'ic-describe.mjs', '../../library/c/lasm_ic0_bindings.c',
  '../wasi/lower-atomics.mjs', '../edge/edge-initializers.mjs', '../glue/glue.mjs', '../glue/lasm-glue.wasm', ...mimallocSources.map(file => `../mimalloc/${file}`)];

/** The C shadow stack holds Lean's address-taken locals; recursion is bounded by the
 * replica's own limit on the Wasm stack first. The module may use all of the heap that the
 * replica gives it: 4 GiB, or with 64-bit addresses (`wasm64`) 18 GiB at the end of 2026.
 * Then it declares no maximum, so that the replica's holds, and `maximumMiB` is what
 * mimalloc's page map covers: 35 bits. `mimalloc`: as for the other targets whose memory is
 * paid for (src/mimalloc, issue #246).
 *
 * `optimize`: -O3, not -Oz, since a canister pays for the instructions it executes. The limits
 * are there because the replica refuses a module with a function that is too complex. By
 * default wasm-opt inlines a function that has only one caller, whatever its size, and so makes
 * such a function of many that are not. With them a function of more than 3000 expressions
 * stays one, and nothing is inlined into a function that has grown to 100 kB. */
export const icLinkSettings = wasm64 => Object.freeze({ stackMiB: 1, initialMiB: 4,
  optimize: Object.freeze(['-O3', '--one-caller-inline-max-function-size=3000', '--inline-max-combined-binary-size=100000']),
  ...(wasm64 ? { addressBits: 64, maximumMiB: 32768, mimalloc: Object.freeze({ ...mimallocSettings, addressBits: 35 }) }
    : { addressBits: 32, maximumMiB: 4096, mimalloc: mimallocSettings }) });

/** toolchain: provisionLinkToolchain()'s result; linkWork: the Node build's kept link
 * directory (link.rsp, initialization-plan.json, objects); out: a work directory; settings:
 * icLinkSettings(). Returns the linked program, its entry points and the custom sections it declares. */
export function linkIcProgram({ toolchain, nodeRuntime, edge, linkWork, out, settings, verbose = false, runtime = jsRuntime }) {
  const MiB = 1048576;
  if (!edge.sysroot) throw new Error('This edge runtime has no system libraries; the Internet Computer link needs them');
  const tool = name => join(toolchain.prefix, 'bin', executableName(name));
  const stdio = verbose ? ['ignore', 'inherit', 'inherit'] : ['ignore', 'pipe', 'pipe'];
  const run = (name, args) => execFileSync(tool(name), args, { env: toolchain.env, stdio, timeout: 1_800_000, maxBuffer: 256 << 20, windowsHide: true });
  mkdirSync(out, { recursive: true });
  const sysroot = join(toolchain.cache, 'sysroot');
  const compile = (source, name, ...flags) => {
    const object = join(out, name);
    run('clang', ['-target', 'wasm64-unknown-emscripten', `--sysroot=${sysroot}`, '-Xclang', '-iwithsysroot/include/compat',
      '-O2', '-DNDEBUG', '-DLEAN_EMSCRIPTEN', `-DLASM_IC_ADDRESS=uint${settings.addressBits}_t`, `-DLASM_IC_MAXIMUM_MEMORY=${settings.maximumMiB}`,
      '-ffunction-sections', '-fdata-sections',
      '-ffile-prefix-map=' + here + '=lasm/', '-I', join(nodeRuntime.directory, 'include'), '-I', here, ...flags, '-c', source, '-o', object]);
    return object;
  };
  const compileText = (text, name) => {
    writeFileSync(join(out, `${name}.c`), text);
    return compile(join(out, `${name}.c`), `${name}.o`);
  };

  // 1. The program's objects and what they define, without Lasm.JS's JavaScript glue and what goes with it
  // (as in the WASI link) and without the Node build's copy of the System API, whose calls fail.
  const definitions = file => execFileSync(tool('llvm-nm'), ['--defined-only', '--extern-only', '--just-symbol-name', file],
    { encoding: 'utf8', maxBuffer: 64 << 20, windowsHide: true }).split(/\r?\n/).filter(Boolean);
  let inputs = [];
  const symbols = [];
  for (const arg of readResponse(join(linkWork, 'link.rsp'))) {
    if (arg.startsWith('-Wl,--wrap=') && !glueLinkFlags.includes(arg)) inputs.push(arg.slice(4));
    if (!arg.endsWith('.o') || basename(arg) === 'reachability.o' || arg.endsWith('.lasm-member.o')) continue;
    const defined = definitions(arg);
    if (defined.includes('lasm_js_available') || defined.includes('lasm_ic0_bindings')) continue;
    inputs.push(arg);
    symbols.push(defined);
  }
  const entries = canisterEntries(symbols.flat());
  if (!entries.length) throw new Error('The program has no canister entry point. Export one by its C name, for example '
    + '@[export canister_query__greet] def greet : IO Unit := …');

  // 2. The host, the System API for Lean code, the module's exports and mimalloc.
  const objects = hostSources.map(source => compile(join(here, source), source.replace(/\.c$/, '.o')));
  objects.push(compile(icGlueSource, 'lasm_ic0_bindings.o', '-DLASM_IC'), compileText(entriesSource(entries), 'entries'));
  for (const [source, name] of mimallocUnits) {
    const object = join(out, name);
    run('clang', mimallocClangArguments({ sysroot, settings: settings.mimalloc, source, object }));
    objects.push(object);
  }
  // In the program itself: the target's own stamp (src/target-stamp.mjs), and one object of
  // initializer wrappers for the Node build's, which call each other in chains.
  inputs = inputs.map(arg => basename(arg) === targetStampObject ? compileText(targetStampSource('ic'), targetStampObject.replace(/\.o$/, '')) : arg);
  const plan = join(linkWork, 'initialization-plan.json'), wrappers = /[\\/]initializers-\d+\.o$/;
  const first = inputs.findIndex(arg => wrappers.test(arg));
  if (first >= 0 && existsSync(plan)) {
    inputs[first] = compileText(compactInitializerWrappers(JSON.parse(readFileSync(plan, 'utf8'))), 'initializers-compact');
    inputs = inputs.filter(arg => !wrappers.test(arg));
  }

  // 3. The link. lasm_ic.c defines the functions of runtime/edge.cpp, so that member is not linked.
  const archive = name => edge.libraries[`lib${name}.a`] ?? join(nodeRuntime.directory, 'lib', `lib${name}.a`);
  const libraries = nodeRuntime.manifest.libraries.map(file => file.replace(/^lib\/lib(.+)\.a$/, '$1'))
    .filter(name => name !== 'lasmsymbols').map(archive);
  const linked = join(out, 'linked.wasm'), lowered = join(out, 'lowered.wasm'), described = join(out, 'described.wasm'), program = join(out, 'main.wasm');
  // The callbacks' places in the table (lasm_ic_slots.c) come from its being the first object.
  const [slots, ...host] = objects;
  const linkArgs = ['-o', linked, slots, ...inputs, ...host, '--wrap=__cxa_throw', ...libraries,
    `-L${join(edge.sysroot.cache, 'sysroot', 'lib', edge.sysroot.directory)}`, ...systemLibraries.map(name => `-l${name}`),
    '-mwasm64', '--no-entry', '--stack-first', '-z', `stack-size=${settings.stackMiB * MiB}`,
    `--initial-memory=${settings.initialMiB * MiB}`, ...(settings.addressBits === 64 ? [] : [`--max-memory=${settings.maximumMiB * MiB}`]), '--table-base=1'];
  // LASM_TEST_LINK_EVIDENCE (src/test-switches.mjs): wasm-ld's map too, kept with its output.
  const evidenceMap = linkEvidenceDirectory() && join(out, 'linked.map');
  if (evidenceMap) linkArgs.push(`-Map=${evidenceMap}`);
  // A response file on Windows, whose command lines are limited to 32,767 characters.
  if (process.platform === 'win32') {
    const responseFile = join(out, 'wasm-ld.rsp');
    writeFileSync(responseFile, emscriptenResponseFile(linkArgs, 'win32'));
    run('wasm-ld', ['@' + responseFile]);
  } else run('wasm-ld', linkArgs);
  if (evidenceMap) saveLinkEvidence('ic', { 'linked.wasm': linked, 'link.map': evidenceMap }, { mode: 'ic', args: linkArgs },
    process.env, linkArgs.filter(arg => arg.endsWith('.o')));

  // 4. One thread, no exception handling, and 32-bit memory and tables unless the module is to have 64 bits.
  // Where Bun runs Lasm, the module that is run for its metadata has 32 all the same: Bun has no 64-bit memories by default.
  const to32 = ['--memory64-lowering', '--table64-lowering'], wide = settings.addressBits === 64;
  const lowering = [...inputFeatures, '--strip-eh', ...(wide ? [] : to32)];
  const strip = ['--strip-debug', '--strip-producers', '--strip-target-features'];
  const isEntry = name => name === 'memory' || name.startsWith('canister_');
  writeFileSync(lowered, keepExports(lowerAtomics(readFileSync(linked)), name => isEntry(name) || name === 'lasm_ic_callback' || name === 'lasm_ic_describe'));
  run('wasm-opt', [...lowering, ...(wide && runtime === 'bun' ? to32 : []), '-O0', ...strip, lowered, '-o', described]);

  // 5. The metadata, then the program without the function that reads it, optimized. wasm-opt empties
  // functions that are only in the table and that no indirect call of their type can reach. The replica
  // calls a call's callbacks there; the export lasm_ic_callback stands for it until the end.
  const metadata = describeModule(readFileSync(described), settings);
  writeFileSync(lowered, keepExports(readFileSync(lowered), name => isEntry(name) || name === 'lasm_ic_callback'));
  const wasmOptArgs = [...lowering, ...(testUnoptimized() ? ['-O0'] : settings.optimize), ...strip, lowered, '-o', program];
  run('wasm-opt', wasmOptArgs);
  saveLinkEvidence('ic-wasm-opt', { 'in.wasm': lowered, 'out.wasm': program }, { mode: 'ic', args: wasmOptArgs.map(arg => arg === lowered ? '<in>' : arg === program ? '<out>' : arg) });
  const bytes = keepExports(readFileSync(program), isEntry);
  checkIcModule(bytes);
  writeFileSync(program, bytes);
  return { program, bytes: bytes.length, entries: entries.map(entry => entry.export), metadata };
}

/** The module must import nothing but the System API's functions. */
export function checkIcModule(bytes) {
  const header = readFileSync(join(here, 'ic0.h'), 'utf8');
  const known = new Set([...header.matchAll(/\bic0_(\w+)\(/g)].map(match => match[1]));
  const unexpected = moduleImports(bytes).filter(i => i.module !== 'ic0' || i.kind !== 0 || !known.has(i.name));
  if (unexpected.length)
    throw new Error(`The program needs imports that the Internet Computer does not provide: ${unexpected.map(i => `${i.module}.${i.name}`).join(', ')}`);
}
