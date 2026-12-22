// Internet Computer builds (src/ic/ic-build.mjs): the program's cache identity and its
// cache beside the Node build (linked by the stand-in toolchain of
// test/fixtures/link-stand-ins), and the output: the module with its custom sections, its
// compressed copy, the Candid interface, build information, licences and the line printed.
import test from 'node:test';
import assert from 'node:assert/strict';
import { existsSync, mkdirSync, mkdtempSync, readFileSync, readdirSync, rmSync, writeFileSync } from 'node:fs';
import { dirname, join, relative } from 'node:path';
import { tmpdir } from 'node:os';
import { createHash } from 'node:crypto';
import { gunzipSync } from 'node:zlib';
import { cachedIcProgram, icProgramKey, linkCachedIcProgram, writeIcOutput } from '../src/ic/ic-build.mjs';
import { icLinkSettings, icSources } from '../src/ic/ic-link.mjs';
import { applicationNotices, leanRuntimeChanges, noticesSectionName } from '../src/notices.mjs';
import { responseFile } from '../src/platform.mjs';
import { installTools, temporaryDirectory, wasmObject } from './fixtures/link-stand-ins/toolchain.mjs';

const posix = process.platform !== 'win32';
const sha256 = bytes => createHash('sha256').update(bytes).digest('hex');
const emptyModule = Buffer.from([0x00, 0x61, 0x73, 0x6d, 0x01, 0x00, 0x00, 0x00]);
const nodeNotices = applicationNotices({ name: 'lean-4.35.0-wasm64', lean: '4.35.0', leanCommit: 'eb6cafb7290e8bd5f2937522d8d804f58f02bafc', emscripten: '6.0.9',
  libraries: ['Init', 'Std', 'Lean', 'leanrt', 'uv'].map(name => `lib/lib${name}.a`),
  patches: Object.fromEntries(Object.keys(leanRuntimeChanges).map(name => [name, '0'.repeat(64)])) },
['Lean', 'Emscripten', 'LLVM libc++', 'musl', 'mimalloc', 'libuv'].map(name => `=== ${name} ===\n${name} licence text\n`).join('\n'));
const customSections = (bytes, name) => WebAssembly.Module.customSections(new WebAssembly.Module(bytes), name).map(b => Buffer.from(b));

const settings = icLinkSettings(false), wide = icLinkSettings(true);

test('icProgramKey: every input of the program is part of its identity', () => {
  const base = { result: { signature: 'node' }, edge: { identity: 'edge' }, toolchain: { toolchain: 'clang-20' }, settings };
  const key = icProgramKey(base);
  assert.equal(icProgramKey({ ...base }), key, 'deterministic');
  const variants = [{ ...base, result: { signature: 'other' } }, { ...base, edge: { identity: 'other' } }, { ...base, toolchain: { toolchain: 'clang-21' } },
    { ...base, toolchain: undefined }, { ...base, settings: wide }];
  assert.equal(new Set([key, ...variants.map(icProgramKey)]).size, 1 + variants.length, 'each input changes the key');
  assert.equal(icProgramKey({ ...base, toolchain: undefined }), icProgramKey({ ...base, toolchain: {} }));
  // The fields, as the cache identity records them (schema 1).
  const here = new URL('../src/ic/', import.meta.url);
  assert.equal(key, sha256(JSON.stringify({ schema: 1, target: 'ic', node: 'node', runtime: 'edge', settings, toolchain: 'clang-20',
    sources: Object.fromEntries(icSources.map(file => [file, sha256(readFileSync(new URL(file, here)))])) })));
});

/** A Node build in a project's build cache with the link inputs the target's link reads (stand-in toolchain). */
function linkFixture() {
  const base = temporaryDirectory('lasm-ic-build-');
  const tools = installTools(join(base, 'toolchain'));
  const toolchain = { prefix: tools.prefix, cache: join(base, 'toolchain-cache'), toolchain: 'stand-in',
    env: { ...process.env, LASM_STAND_IN_SDK: '1', LASM_STAND_IN_EXPORTS: JSON.stringify(['canister_init', 'canister_query greet', 'lasm_ic_callback', 'lasm_ic_describe']) } };
  const linkWork = join(base, 'link');
  mkdirSync(linkWork, { recursive: true });
  const main = join(linkWork, 'module-0.o');
  writeFileSync(main, wasmObject({ functions: [{ name: '__main_argc_argv' }, { name: 'canister_query__greet', refs: ['msg_reply'] }], imports: { msg_reply: 'ic0' } }));
  writeFileSync(join(linkWork, 'link.rsp'), responseFile([main, '-Oz', '-sMEMORY64=1', 'program.cjs']));
  const nodeRuntime = { directory: join(base, 'node-runtime'), manifest: { libraries: [] } };
  const edge = { identity: 'edge', sysroot: { cache: join(base, 'edge-cache'), directory: 'wasm64-emscripten' }, libraries: {} };
  const cached = join(base, 'project/.lake/lasm/applications/0123/signature/dist');
  mkdirSync(cached, { recursive: true });
  return { base, tools, options: { result: { cached, signature: 'node', linkWork }, nodeRuntime, edge, toolchain, settings },
    root: join(base, 'project/.lake/lasm/applications/0123/ic') };
}

test('linkCachedIcProgram caches the linked program beside the Node build; cachedIcProgram finds it while it is intact', { skip: !posix }, () => {
  const f = linkFixture(), { result } = f.options, key = icProgramKey(f.options);
  assert.equal(cachedIcProgram(result, key, settings), null, 'nothing cached yet');
  // A staging directory an interrupted build of this process left behind is replaced.
  mkdirSync(join(f.root, `.${key}.${process.pid}.partial`, 'old'), { recursive: true });
  const linked = linkCachedIcProgram({ ...f.options, key }), directory = join(f.root, key);
  const wasm = readFileSync(join(directory, 'main.wasm'));
  assert.deepEqual(linked, { directory, meta: { key, sha256: sha256(wasm), entries: ['canister_query greet'], metadata: [] } });
  assert.equal(readFileSync(join(directory, 'program.json'), 'utf8'), JSON.stringify(linked.meta, null, 2) + '\n');
  // Only the program and its record: the link's work directory and the staging directory are gone.
  assert.deepEqual(readdirSync(directory).sort(), ['main.wasm', 'program.json']);
  assert.deepEqual(readdirSync(f.root), [key]);
  assert.deepEqual(cachedIcProgram(result, key, settings), linked);
  assert.equal(f.tools.calls('wasm-ld').length, 1);

  // A newer key supersedes the older program; entries starting with a dot (other builds' staging) stay.
  mkdirSync(join(f.root, '.other.partial'));
  const newer = 'b'.repeat(64), next = linkCachedIcProgram({ ...f.options, key: newer });
  assert.deepEqual(readdirSync(f.root).sort(), ['.other.partial', newer]);
  assert.equal(cachedIcProgram(result, key, settings), null);
  assert.deepEqual(cachedIcProgram(result, newer, settings), next);

  // A changed program, or a record of another key, is not reused.
  const at = join(f.root, newer);
  writeFileSync(join(at, 'main.wasm'), Buffer.concat([readFileSync(join(at, 'main.wasm')), Buffer.from([0])]));
  assert.equal(cachedIcProgram(result, newer, settings), null);
  const relinked = linkCachedIcProgram({ ...f.options, key: newer });
  assert.deepEqual(cachedIcProgram(result, newer, settings), relinked);
  for (const record of [JSON.stringify({ ...relinked.meta, key: 'c'.repeat(64) }), '{']) {
    writeFileSync(join(at, 'program.json'), record);
    assert.equal(cachedIcProgram(result, newer, settings), null);
  }
});

test('a program with 64-bit addresses is cached beside the one with 32-bit addresses', { skip: !posix }, () => {
  const f = linkFixture(), { result } = f.options, narrow = linkCachedIcProgram({ ...f.options, key: 'a'.repeat(64) });
  const linked = linkCachedIcProgram({ ...f.options, settings: wide, key: 'b'.repeat(64) });
  assert.equal(linked.directory, join(dirname(f.root), 'ic-wasm64', 'b'.repeat(64)));
  assert.deepEqual([cachedIcProgram(result, 'a'.repeat(64), settings), cachedIcProgram(result, 'b'.repeat(64), wide)], [narrow, linked]);
  assert.equal(cachedIcProgram(result, 'b'.repeat(64), settings), null);
});

test('linkCachedIcProgram: a failed link leaves the cache as it was; a build without link inputs is an internal error', { skip: !posix }, () => {
  const f = linkFixture(), first = linkCachedIcProgram({ ...f.options, key: 'a'.repeat(64) });
  f.tools.fail('wasm-ld', 'wasm-ld: error: stand-in failure\n');
  assert.throws(() => linkCachedIcProgram({ ...f.options, key: 'd'.repeat(64) }), error => /stand-in failure/.test(String(error.stderr)));
  assert.deepEqual(readdirSync(f.root), ['a'.repeat(64)], 'no staging directory is left');
  assert.deepEqual(cachedIcProgram(f.options.result, 'a'.repeat(64), settings), first);
  assert.throws(() => linkCachedIcProgram({ ...f.options, result: { ...f.options.result, linkWork: undefined }, key: 'e'.repeat(64) }),
    { message: 'The Internet Computer build needs the Node build\'s link inputs (internal error)' });
});

/** A project with a Lean source, a stand-in Node build and a stand-in linked program. */
function outputFixture(t, metadata = []) {
  const root = mkdtempSync(join(tmpdir(), 'lasm-ic-output-'));
  t.after(() => rmSync(root, { recursive: true, force: true }));
  const project = join(root, 'app'), program = join(root, 'program'), cached = join(project, '.lake/lasm/applications/0123/signature/dist');
  for (const directory of [cached, program]) mkdirSync(directory, { recursive: true });
  writeFileSync(join(project, 'Main.lean'), 'def main : IO Unit := pure ()\n');
  writeFileSync(join(cached, 'THIRD_PARTY_NOTICES.txt'), nodeNotices);
  writeFileSync(join(program, 'main.wasm'), emptyModule);
  const lines = [];
  return { root, project, lines, options: { target: 'ic', settings, source: join(project, 'Main.lean'), projectDirectory: project,
    result: { output: cached, cached, signature: 'signature', lean: '4.35.0' }, edge: { manifest: { files: { 'libleanrt.a': 'abc' } } },
    program: { directory: program, meta: { key: 'ic-key', entries: ['canister_query greet'],
      metadata: metadata.map(([name, content]) => ({ name, content: Buffer.from(content).toString('base64') })) } }, log: line => lines.push(line) } };
}

test('writeIcOutput: the module with its notices, its compressed copy, the build information and the line printed', t => {
  const f = outputFixture(t), destination = join(f.project, 'ic');
  const built = writeIcOutput(f.options);
  assert.deepEqual([built.output, built.wasm], [destination, join(destination, 'main.wasm')]);
  assert.deepEqual(readdirSync(destination).sort(), ['THIRD_PARTY_NOTICES.txt', 'build-info.json', 'main.wasm', 'main.wasm.gz']);
  const wasm = readFileSync(built.wasm), compressed = readFileSync(join(destination, 'main.wasm.gz')), notices = readFileSync(join(destination, 'THIRD_PARTY_NOTICES.txt'), 'utf8');
  assert.deepEqual(customSections(wasm, noticesSectionName).map(String), [notices], 'the licences are inside main.wasm too');
  assert.ok(notices.includes('\nThis Internet Computer output was compiled by Lasm. main.wasm contains'), 'the notices name the target');
  assert.ok(notices.includes('Lasm\'s C host for Internet Computer canisters (MIT)') && !notices.includes('WASI host'), 'the notices name this target\'s host');
  // gzip's header holds no time and no system (RFC 1952: 255, unknown): the same module gives the same file everywhere.
  assert.ok(gunzipSync(compressed).equals(wasm));
  assert.deepEqual([...compressed.subarray(0, 10)], [0x1f, 0x8b, 8, 0, 0, 0, 0, 0, 2, 255]);
  const info = { schema: 1, target: 'ic', profile: 'ic', nodeBuildSignature: 'signature', lean: '4.35.0', edgeRuntime: { 'libleanrt.a': 'abc' }, link: settings,
    programKey: 'ic-key', entries: ['canister_query greet'], metadata: [], wasm: 'main.wasm', sha256: sha256(wasm), compressedSha256: sha256(compressed) };
  assert.deepEqual(built.info, info);
  assert.equal(readFileSync(join(destination, 'build-info.json'), 'utf8'), JSON.stringify(info, null, 2) + '\n');
  const MiB = size => (size / 1048576).toFixed(2);
  assert.deepEqual(f.lines, [`Built ${relative(process.cwd(), f.options.source)} for the Internet Computer: ${relative(process.cwd(), built.wasm)}`
    + ` (${MiB(wasm.length)} MiB, ${MiB(compressed.length)} MiB compressed)`]);
  // A rebuild replaces Lasm's own output and gives the same bytes; a reused program says so.
  writeFileSync(join(destination, 'stale.txt'), 'old');
  writeIcOutput({ ...f.options, cacheHit: true });
  assert.equal(existsSync(join(destination, 'stale.txt')), false);
  assert.ok(readFileSync(join(destination, 'main.wasm.gz')).equals(compressed));
  assert.match(f.lines[1], /^Reused /);
  // A module with 64-bit addresses says so.
  assert.deepEqual(writeIcOutput({ ...f.options, settings: wide }).info.link, wide);
  assert.equal(f.lines[2], f.lines[0].replace(' compressed)', ' compressed; 64-bit addresses)'));
});

test('writeIcOutput: the metadata becomes custom sections, and the Candid interface main.did, whether it is public or private', t => {
  const candid = 'service : { gün: () -> (text) query }\n', binary = Buffer.from([0, 255, 128]);
  for (const visibility of ['public', 'private']) {
    const f = outputFixture(t, [['icp:public git_commit', 'abc'], [`icp:${visibility} candid:service`, candid], ['icp:private data', binary]]);
    const { wasm, info, output } = writeIcOutput(f.options), bytes = readFileSync(wasm);
    assert.equal(readFileSync(join(output, 'main.did'), 'utf8'), candid);
    assert.deepEqual(customSections(bytes, 'icp:public git_commit').map(String), ['abc']);
    assert.deepEqual(customSections(bytes, `icp:${visibility} candid:service`).map(String), [candid]);
    assert.deepEqual(customSections(bytes, 'icp:private data'), [binary]);
    assert.equal(customSections(bytes, noticesSectionName).length, 1);
    assert.deepEqual(info.metadata, ['icp:public git_commit', `icp:${visibility} candid:service`, 'icp:private data']);
  }
  const other = outputFixture(t, [['icp:public candid:service2', 'x'], ['icp:public candid:args', '()']]);
  assert.equal(existsSync(join(writeIcOutput(other.options).output, 'main.did')), false, 'only candid:service is the interface');
});

test('writeIcOutput refuses outputs holding the sources and directories it does not own', t => {
  const f = outputFixture(t), holdsSources = { message: 'The Internet Computer output directory must not contain the Lean sources' };
  for (const output of [f.project, f.root]) assert.throws(() => writeIcOutput({ ...f.options, output }), holdsSources);
  // A source outside the project does not make the project directory an output.
  assert.throws(() => writeIcOutput({ ...f.options, source: join(f.root, 'elsewhere.lean'), output: f.project }), holdsSources);
  // A staging directory an interrupted build left behind is replaced; beside the sources is fine.
  const beside = join(f.root, 'beside');
  mkdirSync(join(beside + '.lasm-staging', 'old'), { recursive: true });
  assert.equal(writeIcOutput({ ...f.options, output: beside }).output, beside);
  assert.equal(existsSync(beside + '.lasm-staging'), false);
  const mine = join(f.project, 'ic');
  mkdirSync(mine);
  for (const info of [undefined, '{', JSON.stringify({ profile: 'wasi' })]) {
    if (info) writeFileSync(join(mine, 'build-info.json'), info);
    else writeFileSync(join(mine, 'main.wasm'), 'x');
    assert.throws(() => writeIcOutput(f.options), /exists and is not a Lasm Internet Computer build/);
  }
  assert.equal(readFileSync(join(mine, 'main.wasm'), 'utf8'), 'x', 'left alone');
});
