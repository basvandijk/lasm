// The Internet Computer link plan (src/ic/ic-link.mjs linkIcProgram) with a stand-in
// toolchain (test/fixtures/link-stand-ins): which sources clang compiles and how, which
// objects and archives wasm-ld links, in which order and with which flags, wasm-opt's
// two runs, the exports each step keeps, what --wasm64 changes, and the import check. The real link is checked
// by scripts/ic/ic-ci.mjs (.github/workflows/wasi.yml).
import test from 'node:test';
import assert from 'node:assert/strict';
import { existsSync, mkdirSync, readFileSync, readdirSync, writeFileSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { checkIcModule, icLinkSettings, icSources, linkIcProgram } from '../src/ic/ic-link.mjs';
import { compactInitializerWrappers } from '../src/edge/edge-initializers.mjs';
import { icGlueSource, glueLinkFlags } from '../src/lasm-library.mjs';
import { mimallocClangArguments, mimallocSources, mimallocUnits } from '../src/mimalloc/mimalloc.mjs';
import { responseFile } from '../src/platform.mjs';
import { targetStampSource } from '../src/target-stamp.mjs';
import { moduleImports } from '../src/wasi/lower-atomics.mjs';
import { installTools, programModule, temporaryDirectory, wasmObject } from './fixtures/link-stand-ins/toolchain.mjs';

const posix = process.platform !== 'win32';
const here = fileURLToPath(new URL('../src/ic/', import.meta.url));
const settings = icLinkSettings(false), wide = icLinkSettings(true);
const isMimalloc = args => args.includes('-DMI_MALLOC_OVERRIDE');
const exportNames = bytes => WebAssembly.Module.exports(new WebAssembly.Module(bytes)).map(e => e.name).sort();
const linkedExports = ['canister_init', 'canister_post_upgrade', 'canister_query greet', 'lasm_ic_callback', 'lasm_ic_describe', 'lasm_extra', '_start'];

/** A Node build's kept link directory and the runtimes the link reads. */
function fixture({ objects: extra = [], plan, methods = ['canister_query__greet'] } = {}) {
  const base = temporaryDirectory('lasm-ic-plan-');
  const tools = installTools(join(base, 'toolchain'));
  const toolchain = { prefix: tools.prefix, cache: join(base, 'toolchain-cache'),
    env: { ...process.env, LASM_STAND_IN_SDK: '1', LASM_STAND_IN_EXPORTS: JSON.stringify(linkedExports) } };
  const linkWork = join(base, 'link'), out = join(base, 'out');
  mkdirSync(linkWork, { recursive: true });
  const object = (name, spec) => { const file = join(linkWork, name); mkdirSync(dirname(file), { recursive: true }); writeFileSync(file, wasmObject(spec)); return file; };
  const main = object('module-0.o', { functions: [{ name: '__main_argc_argv' }, ...methods.map(name => ({ name, refs: ['msg_reply'] }))], imports: { msg_reply: 'ic0' } });
  const jsGlue = object('lasm-js.o', { functions: [{ name: 'lasm_js_available' }, { name: 'js_glue', refs: ['js_call'] }], imports: { js_call: 'bad_module' } });
  const marker = object('reachability.o', { functions: [{ name: 'canister_lookup' }] });
  const member = object('libInit-112.lasm-member.o', { functions: [{ name: 'canister_member' }] });
  // Names that only contain the glues' markers, and a symbol of the canister prefix that no other object sees.
  const second = object(join('with "quote" and space', 'module-1.o'), { functions: [{ name: 'xlasm_js_available' }, { name: 'lasm_ic0_bindings_x' }, { name: 'canister_local', local: true }] });
  const systemApi = object('lasm_ic0_bindings.o', { functions: [{ name: 'lasm_ic0_msg_reply', refs: ['unavailable'] }], data: [{ name: 'lasm_ic0_bindings' }], imports: { unavailable: 'bad_module' } });
  const extras = extra.map(([name, spec]) => object(name, spec));
  if (plan) writeFileSync(join(linkWork, 'initialization-plan.json'), JSON.stringify(plan));
  writeFileSync(join(linkWork, 'link.rsp'), responseFile([main, jsGlue, ...glueLinkFlags, '-Wl,--wrap=initialize_Main', marker, member, second, systemApi, ...extras,
    '-Oz', '-Wl,-Map=' + join(linkWork, 'final.map'), '-sMEMORY64=1', '/runtime/lib/libInit.a', 'program.cjs']));
  const nodeRuntime = { directory: join(base, 'node-runtime'), manifest: { libraries: ['lib/libInit.a', 'lib/liblasmsymbols.a', 'lib/libleanrt.a', 'lib/libLake.a'] } };
  const edge = { sysroot: { cache: join(base, 'edge-cache'), directory: 'wasm64-emscripten' },
    libraries: { 'libleanrt.a': join(base, 'edge', 'libleanrt.a'), 'libInit.a': join(base, 'edge', 'libInit.a') } };
  return { base, tools, options: { toolchain, nodeRuntime, edge, linkWork, out, settings }, out, objects: { main, jsGlue, marker, member, second, systemApi, extras } };
}
const compiles = f => f.tools.calls('clang').filter(args => !isMimalloc(args));
/** The compile line of the host's C, exactly. */
const hostCompile = (f, source, object, ...flags) => ['-target', 'wasm64-unknown-emscripten', `--sysroot=${join(f.options.toolchain.cache, 'sysroot')}`,
  '-Xclang', '-iwithsysroot/include/compat', '-O2', '-DNDEBUG', '-DLEAN_EMSCRIPTEN',
  `-DLASM_IC_ADDRESS=uint${f.options.settings.addressBits}_t`, `-DLASM_IC_MAXIMUM_MEMORY=${f.options.settings.maximumMiB}`, '-ffunction-sections', '-fdata-sections',
  `-ffile-prefix-map=${here}=lasm/`, '-I', join(f.options.nodeRuntime.directory, 'include'), '-I', here, ...flags, '-c', source, '-o', join(f.out, object)];
function withEnvironment(name, value, run) {
  const previous = process.env[name];
  process.env[name] = value;
  try { return run(); } finally { if (previous === undefined) delete process.env[name]; else process.env[name] = previous; }
}

test('the link compiles the host and the entry points, links the program\'s objects with the edge runtime, and optimizes', { skip: !posix }, () => {
  const f = fixture();
  const result = linkIcProgram(f.options);
  const program = join(f.out, 'main.wasm');
  assert.deepEqual(result, { program, bytes: readFileSync(program).length, entries: ['canister_query greet'], metadata: [] });
  // 1. The host, the System API with its imports, the exports; mimalloc as for the WASI targets.
  assert.deepEqual(compiles(f), [
    ...['lasm_ic_slots', 'lasm_ic', 'lasm_ic_libc', 'lasm_ic0'].map(name => hostCompile(f, join(here, `${name}.c`), `${name}.o`)),
    hostCompile(f, icGlueSource, 'lasm_ic0_bindings.o', '-DLASM_IC'), hostCompile(f, join(f.out, 'entries.c'), 'entries.o')]);
  assert.match(readFileSync(join(f.out, 'entries.c'), 'utf8'), /^__attribute__\(\(export_name\("canister_query greet"\)\)\) void lasm_ic_entry_2\(void\) \{ lasm_ic_run\(canister_query__greet\); \}$/m);
  assert.deepEqual(f.tools.calls('clang').filter(isMimalloc), mimallocUnits.map(([source, name]) => mimallocClangArguments({
    sysroot: join(f.options.toolchain.cache, 'sysroot'), settings: settings.mimalloc, source, object: join(f.out, name) })));
  // 2. The callbacks' slots first; then the program's objects without the lookup marker, the runtime's members, the
  // JavaScript glue with its wraps and the Node build's copy of the System API; then the host.
  const MiB = 1048576, own = name => join(f.out, `${name}.o`);
  assert.deepEqual(f.tools.calls('wasm-ld'), [['-o', join(f.out, 'linked.wasm'), own('lasm_ic_slots'), f.objects.main, '--wrap=initialize_Main', f.objects.second,
    ...['lasm_ic', 'lasm_ic_libc', 'lasm_ic0', 'lasm_ic0_bindings', 'entries', 'lasm_mimalloc', 'lasm_mimalloc_prim'].map(own), '--wrap=__cxa_throw',
    f.options.edge.libraries['libInit.a'], f.options.edge.libraries['libleanrt.a'], join(f.options.nodeRuntime.directory, 'lib', 'libLake.a'),
    `-L${join(f.options.edge.sysroot.cache, 'sysroot', 'lib', 'wasm64-emscripten')}`,
    '-lc_optz', '-lstubs', '-lnoexit', '-lc', '-lmimalloc', '-lclang_rt.builtins-legacysjlj', '-lc++-legacyexcept', '-lc++abi-legacyexcept', '-lunwind-legacyexcept',
    '-mwasm64', '--no-entry', '--stack-first', '-z', `stack-size=${MiB}`, `--initial-memory=${4 * MiB}`, `--max-memory=${4096 * MiB}`, '--table-base=1']]);
  // 3. wasm-opt lowers the module that describes itself, then optimizes the one that does not.
  const lowering = ['--enable-bulk-memory', '--enable-bulk-memory-opt', '--enable-nontrapping-float-to-int', '--enable-sign-ext', '--enable-mutable-globals',
    '--enable-exception-handling', '--enable-memory64', '--enable-multivalue', '--enable-reference-types', '--enable-call-indirect-overlong',
    '--strip-eh', '--memory64-lowering', '--table64-lowering'];
  const strip = ['--strip-debug', '--strip-producers', '--strip-target-features'];
  assert.deepEqual(f.tools.calls('wasm-opt'), [[...lowering, '-O0', ...strip, join(f.out, 'lowered.wasm'), '-o', join(f.out, 'described.wasm')],
    [...lowering, '-O3', '--one-caller-inline-max-function-size=3000', '--inline-max-combined-binary-size=100000', ...strip, join(f.out, 'lowered.wasm'), '-o', program]]);
  const entries = ['canister_init', 'canister_post_upgrade', 'canister_query greet'];
  assert.deepEqual(exportNames(readFileSync(join(f.out, 'described.wasm'))), [...entries, 'lasm_ic_callback', 'lasm_ic_describe', 'memory']);
  assert.deepEqual(exportNames(readFileSync(join(f.out, 'lowered.wasm'))), [...entries, 'lasm_ic_callback', 'memory'], 'the callbacks stay reachable while wasm-opt runs');
  assert.deepEqual(exportNames(readFileSync(program)), [...entries, 'memory']);
  assert.deepEqual(moduleImports(readFileSync(program)).map(i => `${i.module}.${i.name}`), ['ic0.msg_reply']);
});

test('--wasm64: the module keeps its 64-bit memory and table, and declares no maximum', { skip: !posix }, () => {
  const f = fixture();
  f.options.settings = wide;
  assert.deepEqual(linkIcProgram(f.options).entries, ['canister_query greet']);
  assert.ok(compiles(f).length > 5 && compiles(f).every(args => args.includes('-DLASM_IC_ADDRESS=uint64_t') && args.includes('-DLASM_IC_MAXIMUM_MEMORY=32768')));
  assert.deepEqual(compiles(f)[1], hostCompile(f, join(here, 'lasm_ic.c'), 'lasm_ic.o'));
  // The replica's maximum holds. The C code's is what mimalloc's page map covers; the other targets' covers 32 bits.
  assert.ok(!f.tools.calls('wasm-ld')[0].some(arg => arg.startsWith('--max-memory')));
  for (const args of f.tools.calls('clang').filter(isMimalloc)) assert.ok(args.includes('-DMI_DEFAULT_VIRTUAL_ADDRESS_BITS=35'));
  assert.equal(wide.maximumMiB * 1048576, 2 ** wide.mimalloc.addressBits);
  // The same steps without the two lowering passes.
  const g = fixture();
  linkIcProgram(g.options);
  const plain = (args, { out }) => args.map(arg => arg.replace(out, '<out>'));
  assert.deepEqual(f.tools.calls('wasm-opt').map(args => plain(args, f)),
    g.tools.calls('wasm-opt').map(args => plain(args, g).filter(arg => !/^--(memory|table)64-lowering$/.test(arg))));
  // Where Bun runs Lasm, the module that is run for its metadata is lowered all the same, and the program is not.
  const b = fixture();
  linkIcProgram({ ...b.options, settings: wide, runtime: 'bun' });
  assert.deepEqual(b.tools.calls('wasm-opt').map(args => args.filter(arg => /^--(memory|table)64-lowering$/.test(arg))), [['--memory64-lowering', '--table64-lowering'], []]);
});

test('one object of compact initializer wrappers replaces the Node build\'s, at the place of the first', { skip: !posix }, () => {
  const plan = { schema: 1, closure: ['initialize_Main', 'initialize_Init', 'initialize_Unused'], keep: ['initialize_Main', 'initialize_Init'],
    calls: { initialize_Main: ['initialize_Init', 'initialize_Unused'], initialize_Unused: ['initialize_Init'] } };
  const nodeWrappers = [['initializers-0.o', { functions: [{ name: '__wrap_initialize_Init' }] }], ['module-2.o', { functions: [{ name: 'l_more' }] }],
    ['initializers-1.o', { functions: [{ name: '__wrap_initialize_Main' }] }], ['my-initializers-1.o', { functions: [{ name: 'l_mine' }] }]];
  const f = fixture({ plan, objects: nodeWrappers });
  linkIcProgram(f.options);
  const source = join(f.out, 'initializers-compact.c'), compact = join(f.out, 'initializers-compact.o');
  assert.equal(readFileSync(source, 'utf8'), compactInitializerWrappers(plan));
  assert.deepEqual(compiles(f).filter(args => args.includes(source)), [hostCompile(f, source, 'initializers-compact.o')]);
  const [link] = f.tools.calls('wasm-ld');
  const program = link.slice(link.indexOf(f.objects.second) + 1, link.indexOf(join(f.out, 'lasm_ic.o')));
  assert.deepEqual(program, [compact, f.objects.extras[1], f.objects.extras[3]]);
  // A build whose wrappers have no plan beside them keeps them (a runtime whose link plans no initializers).
  const g = fixture({ objects: nodeWrappers });
  linkIcProgram(g.options);
  assert.ok(g.objects.extras.every(object => g.tools.calls('wasm-ld')[0].includes(object)));
  assert.equal(existsSync(join(g.out, 'initializers-compact.c')), false);
});

test('Lasm.target: the Node build\'s stamp is replaced by this target\'s, at its place', { skip: !posix }, () => {
  const f = fixture({ objects: [['lasm-target.o', { functions: [{ name: 'lasm_target' }] }]] });
  linkIcProgram(f.options);
  const source = join(f.out, 'lasm-target.c');
  assert.equal(readFileSync(source, 'utf8'), targetStampSource('ic'));
  assert.deepEqual(compiles(f).filter(args => args.includes(source)), [hostCompile(f, source, 'lasm-target.o')]);
  const [link] = f.tools.calls('wasm-ld');
  assert.ok(!link.includes(f.objects.extras[0]), 'the Node build\'s stamp is not linked');
  assert.equal(link.indexOf(join(f.out, 'lasm-target.o')), link.indexOf(f.objects.second) + 1);
});

test('the exports come from the program\'s own objects; one without an entry point is refused before anything is compiled', { skip: !posix }, () => {
  const f = fixture({ methods: ['canister_update__b', 'canister_query__a'], objects: [['module-2.o', { functions: [{ name: 'canister_heartbeat' }] }]] });
  assert.deepEqual(linkIcProgram(f.options).entries, ['canister_update b', 'canister_query a', 'canister_heartbeat']);
  const none = fixture({ methods: [] });
  assert.throws(() => linkIcProgram(none.options), { message: 'The program has no canister entry point. Export one by its C name, for example @[export canister_query__greet] def greet : IO Unit := …' });
  const wrong = fixture({ methods: ['canister_greet'] });
  assert.throws(() => linkIcProgram(wrong.options), /canister_greet is not an entry point of a canister/);
  for (const g of [none, wrong]) assert.deepEqual(g.tools.calls('clang'), []);
});

test('LASM_TEST_UNOPTIMIZED runs only the lowering passes', { skip: !posix }, () => {
  const f = fixture();
  withEnvironment('LASM_TEST_UNOPTIMIZED', '1', () => linkIcProgram(f.options));
  for (const args of f.tools.calls('wasm-opt')) assert.deepEqual(args.filter(arg => /^-O|inline/.test(arg)), ['-O0']);
});

test('LASM_TEST_LINK_EVIDENCE: the link with its map, and the optimizing wasm-opt step, are kept', { skip: !posix }, () => {
  const f = fixture(), evidence = join(f.base, 'evidence');
  f.options.toolchain.env.LASM_STAND_IN_PLAIN_MAP = '1';
  withEnvironment('LASM_TEST_LINK_EVIDENCE', evidence, () => linkIcProgram(f.options));
  assert.equal(f.tools.calls('wasm-ld')[0].at(-1), `-Map=${join(f.out, 'linked.map')}`);
  const kept = readdirSync(evidence).sort();
  assert.deepEqual(kept.map(name => name.replace(/^.*-\d{3}-/, '')), ['ic', 'ic-wasm-opt']);
  const link = JSON.parse(readFileSync(join(evidence, kept[0], 'evidence.json'), 'utf8')), opt = JSON.parse(readFileSync(join(evidence, kept[1], 'evidence.json'), 'utf8'));
  assert.deepEqual([link.mode, link.files], ['ic', ['linked.wasm', 'link.map']]);
  assert.ok(Object.keys(link.objects).length > 0 && Object.keys(link.objects).every(file => file.endsWith('.o')));
  assert.deepEqual([opt.mode, opt.files], ['ic', ['in.wasm', 'out.wasm']]);
  assert.ok(opt.args.includes('<in>') && opt.args.includes('<out>') && opt.args.includes('-O3'));
  // Without it wasm-ld writes no map.
  const g = fixture();
  linkIcProgram(g.options);
  assert.ok(!g.tools.calls('wasm-ld')[0].some(arg => arg.startsWith('-Map=')));
});

test('errors: no system libraries, tool failures with and without --verbose', { skip: !posix }, () => {
  const f = fixture();
  assert.throws(() => linkIcProgram({ ...f.options, edge: { ...f.options.edge, sysroot: undefined } }),
    { message: 'This edge runtime has no system libraries; the Internet Computer link needs them' });
  assert.deepEqual(f.tools.calls(), [], 'nothing runs before the check');
  f.tools.fail('wasm-ld', 'wasm-ld: error: stand-in failure\n');
  assert.throws(() => linkIcProgram(f.options), error => /stand-in failure/.test(String(error.stderr)));
  assert.throws(() => linkIcProgram({ ...f.options, verbose: true }), error => error.stderr == null && error.status === 1);
});

test('on Windows the wasm-ld arguments go through a response file', { skip: !posix }, () => {
  const f = fixture();
  for (const name of ['clang', 'llvm-nm', 'wasm-ld', 'wasm-opt']) writeFileSync(join(f.tools.prefix, 'bin', name + '.exe'), readFileSync(join(f.tools.prefix, 'bin', name)), { mode: 0o755 });
  const platform = Object.getOwnPropertyDescriptor(process, 'platform');
  Object.defineProperty(process, 'platform', { value: 'win32' });
  try { linkIcProgram(f.options); } finally { Object.defineProperty(process, 'platform', platform); }
  const [link] = f.tools.calls('wasm-ld');
  assert.deepEqual([link[0], link[2], link.at(-1)], ['-o', join(f.out, 'lasm_ic_slots.o'), '--table-base=1'], 'the stand-in reads the response file back');
  assert.ok(readFileSync(join(f.out, 'wasm-ld.rsp'), 'utf8').includes('"' + f.objects.second.replaceAll('\\', '\\\\').replaceAll('"', '\\"') + '"'));
});

test('settings and the sources of the cache identity', () => {
  const common = { stackMiB: 1, initialMiB: 4, optimize: ['-O3', '--one-caller-inline-max-function-size=3000', '--inline-max-combined-binary-size=100000'] };
  assert.deepEqual(settings, { ...common, addressBits: 32, maximumMiB: 4096, mimalloc: { sliceKiB: 8, arenaMiB: 2 } });
  assert.deepEqual(wide, { ...common, addressBits: 64, maximumMiB: 32768, mimalloc: { sliceKiB: 8, arenaMiB: 2, addressBits: 35 } });
  assert.deepEqual(icLinkSettings(undefined), settings, 'without --wasm64');
  for (const each of [settings, wide]) assert.ok([each, each.optimize, each.mimalloc].every(Object.isFrozen));
  // Every file of src/ic but the one that writes the output, and what the link takes from elsewhere.
  assert.deepEqual(icSources.filter(file => !file.startsWith('../')).sort(), readdirSync(here).filter(file => file !== 'ic-build.mjs').sort());
  assert.deepEqual(icSources.filter(file => file.startsWith('../')), ['../../library/c/lasm_ic0_bindings.c', '../wasi/lower-atomics.mjs', '../edge/edge-initializers.mjs',
    '../glue/glue.mjs', '../glue/lasm-glue.wasm', ...mimallocSources.map(file => `../mimalloc/${file}`)]);
  for (const name of icSources) assert.ok(existsSync(join(here, name)), name);
});

test('the program may import functions of the System API and nothing else', () => {
  checkIcModule(programModule([['ic0', 'msg_reply'], ['ic0', 'stable64_read'], ['ic0', 'trap']]));
  checkIcModule(programModule([]));
  assert.throws(() => checkIcModule(programModule([['ic0', 'msg_reply'], ['env', 'a'], ['ic0', 'msg_replies'], ['wasi_snapshot_preview1', 'fd_write'], ['ic0', 'stable_size']])),
    { message: 'The program needs imports that the Internet Computer does not provide: env.a, ic0.msg_replies, wasi_snapshot_preview1.fd_write, ic0.stable_size' });
  // Every function the host imports is one of the header's, with its name.
  const host = readFileSync(join(here, 'lasm_ic0.c'), 'utf8'), names = [...host.matchAll(/^IC0\([\w ]+, (\w+), /gm)].map(match => match[1]);
  assert.ok(names.length > 60 && new Set(names).size === names.length, String(names.length));
  checkIcModule(programModule(names.map(name => ['ic0', name])));
});
