// Internet Computer CI (.github/workflows/wasi.yml, docs/IC.md).
// Builds two canisters from this source checkout with `--target ic` and checks them in
// PocketIC, a local Internet Computer that executes canisters as the network's replicas do:
//   - examples/ic, a canister with a query, an update and a counter that outlasts upgrades;
//   - test/fixtures/ic-abi, the target's conformance checks: the names of methods, the
//     canister's life, calls and their callbacks (also after an upgrade and after a
//     return to a snapshot), errors, output, clocks, tasks, stable memory. All of them
//     with 32-bit and with 64-bit addresses (--wasm64). Its module imports every function
//     of src/ic/ic0.h, so the replica checks each one's name and type when it installs the
//     module. A report of computations is compared with native Lean's (`lean --run`) and
//     with the Node build's;
//   - the module: its exports, that a second build reuses it, and that the same program
//     gives the same bytes in another directory;
//   - sizes and instructions, written to WORK/ic-results.json.
//   node scripts/ic/ic-ci.mjs WORK TOOLS
// TOOLS holds the pinned server (the workflow installs it): pocket-ic/pocket-ic.
// Needs LASM_APPLICATION_RUNTIME and LASM_EDGE_RUNTIME (as scripts/edge/workers-ci.mjs).
import { execFileSync, spawnSync } from 'node:child_process';
import { cpSync, mkdirSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import assert from 'node:assert/strict';
import { headlessEnvironment } from '../edge/headless.mjs';
import { encode, record, startPocketIc } from './pocket-ic.mjs';

const root = resolve(dirname(fileURLToPath(import.meta.url)), '../..');
const [workArg, toolsArg] = process.argv.slice(2);
if (!workArg || !toolsArg) { console.error('Usage: node scripts/ic/ic-ci.mjs WORK TOOLS'); process.exit(2); }
const work = resolve(workArg), server = join(resolve(toolsArg), 'pocket-ic/pocket-ic');
mkdirSync(work, { recursive: true });
const results = { started: new Date().toISOString(), host: `${process.platform}-${process.arch}`, node: process.version, builds: {}, instructions: {}, passed: [], failures: [],
  tools: { 'pocket-ic': execFileSync(server, ['--version'], { encoding: 'utf8', env: headlessEnvironment() }).trim() } };
const save = () => writeFileSync(join(work, 'ic-results.json'), JSON.stringify(results, null, 2) + '\n');
async function check(name, run) {
  try { await run(); results.passed.push(name); console.log(`ok   ${name}`); }
  catch (error) { results.failures.push({ name, error: String(error?.stack ?? error) }); console.error(`FAIL ${name}: ${error?.message ?? error}`); }
  save();
}

// ---- Builds ----
const passed = ['LASM_APPLICATION_RUNTIME', 'LASM_EDGE_RUNTIME', 'LASM_BUILD_JOBS', 'LASM_KEEP_LINK_WORK'].filter(key => process.env[key])
  .map(key => `${key}=${key === 'LASM_BUILD_JOBS' ? process.env[key] : resolve(process.env[key])}`);
const bounded = [join(root, 'scripts/full-lean/run-bounded.mjs'), '--', 'python3', join(root, 'scripts/full-lean/base-pages.py'), 'env', ...passed];
const project = (name, from) => {
  const to = join(work, name);
  rmSync(to, { recursive: true, force: true });
  cpSync(join(root, from), to, { recursive: true });
  return to;
};
function lasm(directory, args, label) {
  const started = Date.now();
  execFileSync(process.execPath, [...bounded, process.execPath, join(root, 'bin/lasm.mjs'), ...args], { cwd: directory, stdio: 'inherit', env: headlessEnvironment() });
  results.builds[label] = { seconds: (Date.now() - started) / 1000 };
}
const moduleOf = directory => readFileSync(join(directory, 'ic/main.wasm'));
const example = project('example', 'examples/ic'), abi = project('ic-abi', 'test/fixtures/ic-abi'), elsewhere = project('elsewhere/a longer path', 'examples/ic');
for (const [directory, label] of [[example, 'example'], [abi, 'ic-abi']]) {
  lasm(directory, ['build', 'Main.lean', '--target', 'ic'], label);
  Object.assign(results.builds[label], { bytes: moduleOf(directory).length, gzipBytes: readFileSync(join(directory, 'ic/main.wasm.gz')).length });
}
const first = moduleOf(example), narrow = moduleOf(abi);
lasm(abi, ['build', 'Main.lean', '--target', 'ic', '--wasm64', '--output', 'ic-wasm64'], 'ic-abi-wasm64');
const wide = readFileSync(join(abi, 'ic-wasm64/main.wasm'));
Object.assign(results.builds['ic-abi-wasm64'], { bytes: wide.length, gzipBytes: readFileSync(join(abi, 'ic-wasm64/main.wasm.gz')).length });
lasm(example, ['build', 'Main.lean', '--target', 'ic'], 'example-cached');
lasm(elsewhere, ['build', 'Main.lean', '--target', 'ic'], 'example-elsewhere');
lasm(abi, ['build', 'Main.lean'], 'ic-abi-node');

await check('a second build reuses the program', () => {
  assert.ok(moduleOf(example).equals(first)); // not deepEqual: for the difference of two modules Node needs more memory than there is
  assert.ok(results.builds['example-cached'].seconds < results.builds.example.seconds);
});
await check('the same program gives the same bytes in another directory', () => assert.ok(moduleOf(elsewhere).equals(first)));
await check('the module imports the System API and exports the entry points', () => {
  const functions = [...readFileSync(join(root, 'src/ic/ic0.h'), 'utf8').matchAll(/\bic0_(\w+)\(/g)].map(match => match[1]);
  const imported = bytes => WebAssembly.Module.imports(new WebAssembly.Module(bytes)).map(({ module, name }) => `${module}.${name}`).sort();
  for (const bytes of [narrow, wide]) assert.deepEqual(imported(bytes), functions.map(name => `ic0.${name}`).sort());
  const declared = [...readFileSync(join(abi, 'Main.lean'), 'utf8').matchAll(/^@\[export (canister_\w+)\]/gm)].map(match => match[1]);
  const method = symbol => symbol.replace(/^canister_(composite_query|query|update)_hex__(\w+)$/, (_, kind, hex) => `canister_${kind} ${Buffer.from(hex, 'hex')}`)
    .replace(/^canister_(composite_query|query|update)__/, 'canister_$1 ');
  for (const bytes of [narrow, wide])
    assert.deepEqual(WebAssembly.Module.exports(new WebAssembly.Module(bytes)).map(({ name }) => name).sort(), ['memory', ...declared.map(method)].sort());
});

// ---- Computations, on native Lean, on Node and in the canister ----
const { provisionLean } = await import(join(root, 'src/managed-lean.mjs'));
const lean = await provisionLean(join(abi, 'Main.lean'), {});
const run = (command, args) => {
  const r = spawnSync(command, args, { cwd: abi, env: { ...headlessEnvironment(), LEAN_PATH: join(lean.prefix, 'lib/lean') }, encoding: 'utf8', maxBuffer: 64 << 20, timeout: 300_000 });
  return { status: r.status, stdout: r.stdout, stderr: r.stderr, error: r.error };
};
const native = run(lean.lean, ['--run', 'Main.lean', 'report']);
await check('native Lean gives the report', () => assert.equal(native.status, 0, native.stderr));
await check('on Node, computations are native Lean\'s, and a call of the System API ends the program', () => {
  assert.equal(run(process.execPath, ['dist/main.mjs', 'report']).stdout, native.stdout);
  const called = run(process.execPath, ['dist/main.mjs', 'time']);
  assert.notEqual(called.status, 0);
  assert.match(called.stderr, /available only in a canister \(lasm build --target ic\): ic0\.time/);
});

// PocketIC 16.1.0 gives a module with 64-bit addresses 6 GiB, and the network 18 since December 2026. Node gives it 16.
await check('a heap of more than PocketIC has, in Node (--wasm64)', () => {
  const module = new WebAssembly.Module(wide), argument = Buffer.from('12');
  let memory, answer = '';
  const bytes = (address, size) => Buffer.from(memory.buffer, Number(address), Number(size));
  const system = { msg_arg_data_size: () => BigInt(argument.length), msg_arg_data_copy(to, from, size) { argument.copy(bytes(to, size), 0, Number(from)); },
    msg_reply_data_append(address, size) { answer += bytes(address, size); }, msg_reply() {}, debug_print() {}, time: () => 0n, performance_counter: () => 0n,
    trap(address, size) { throw new Error(String(bytes(address, size))); } };
  const { exports } = new WebAssembly.Instance(module, { ic0: Object.fromEntries(WebAssembly.Module.imports(module)
    .map(({ name }) => [name, system[name] ?? (() => { throw new Error(`ic0.${name} was called`); })])) });
  memory = exports.memory;
  exports.canister_init();
  exports['canister_update reserve']();
  assert.equal(answer, '0');
  assert.ok(memory.buffer.byteLength > 12 * 2 ** 30);
});

// ---- In PocketIC ----
const pic = await startPocketIc(server);
const text = async answer => String(await answer);
const install = async (wasm, argument) => { const canister = await pic.create(); await canister.install(wasm, 'install', argument); return canister; };
const canisterEvents = async of => String(await of.query('events'));
const unknown = /this responds to a call that the canister does not know/;
const checkExample = () => check('examples/ic', async () => {
  const canister = await install(first), candid = (type, ...bytes) => Buffer.from([...Buffer.from('DIDL'), 0, 1, type, ...bytes]);
  const word = value => { const bytes = Buffer.from(value); return candid(0x71, bytes.length, ...bytes); };
  assert.deepEqual(await canister.query('greet', word('Jürgen')), word('Hello, Jürgen!'));
  assert.deepEqual(await canister.update('add', candid(0x7d, 0xac, 0x02)), candid(0x7d, 0xac, 0x02)); // 300
  // 2^70, which takes 11 bytes of LEB128.
  assert.deepEqual(await canister.update('add', candid(0x7d, ...Array(10).fill(0x80), 0x01)), candid(0x7d, 0xac, 0x82, ...Array(8).fill(0x80), 0x01));
  await canister.install(first, 'upgrade');
  assert.deepEqual(await canister.query('get'), candid(0x7d, 0xac, 0x82, ...Array(8).fill(0x80), 0x01));
  await assert.rejects(canister.update('add', word('three')), /uncaught exception: the argument is not \(a nat\)/);
  assert.deepEqual((await canister.logs()).slice(0, 2), ['ready', 'ready']);
  const [candidSection] = WebAssembly.Module.customSections(new WebAssembly.Module(first), 'icp:public candid:service');
  assert.equal(Buffer.from(candidSection).toString(), readFileSync(join(example, 'ic/main.did'), 'utf8'));
});
/** The conformance checks of a module of the fixture. PocketIC gives it a heap of `heap` GiB, with room for `blocks` blocks
 * (its method `keep`), but not for 1000 more. Its addresses reach `reach` GiB. */
async function checkFixture(abiModule, { heap, blocks, reach, check }) {
  const canister = await install(abiModule, 'first'), other = await install(abiModule, 'other');
  const events = (of = canister) => canisterEvents(of);

  await check('the canister\'s life', async () => {
    assert.equal(await events(), 'main init(first)');
    const beats = Number(await canister.query('heartbeats'));
    await pic.tick(3);
    assert.equal(Number(await canister.query('heartbeats')), beats + 3);
    await assert.rejects(canister.update('refused'), { errorCode: 'CanisterRejectedMessage' });
    assert.equal(await text(canister.update('set_timer', '10')), '0');
    await pic.tick(2);
    assert.equal(await events(), 'main init(first)');
    const set = await pic.time() + 5_000_000_000n;
    await pic.advance(5);
    assert.ok(BigInt(await text(canister.update('set_timer', '20'))) > set); // the timer that this replaces
    await pic.advance(21);
    await pic.tick(2);
    assert.equal(await events(), 'main init(first) global_timer');
    await canister.install(abiModule, 'upgrade', 'second');
    const upgraded = 'main post_upgrade(second) after [main init(first) global_timer pre_upgrade]';
    assert.equal(await events(), upgraded);
    await canister.install(abiModule, 'upgrade', 'third');
    assert.equal(await events(), `main post_upgrade(third) after [${upgraded} pre_upgrade]`);
    await canister.install(abiModule, 'reinstall', 'again');
    assert.equal(await events(), 'main init(again)');
  });

  const MiB = 1048576;
  await check('the hook for little memory', async () => {
    const small = await install(abiModule);
    await small.configure({ wasm_memory_limit: 64 * MiB, wasm_memory_threshold: 32 * MiB });
    await small.update('keep', '1');
    await pic.tick();
    assert.equal(await events(small), 'main init()');
    await small.update('keep', '10');
    await pic.tick();
    assert.equal(await events(small), 'main init() on_low_wasm_memory');
  });

  await check(`a heap of up to ${heap} GiB`, async () => {
    const large = await install(abiModule);
    await large.configure({ wasm_memory_limit: heap * 1024 * MiB });
    for (let kept = 250; kept <= blocks; kept += 250) assert.equal(await text(large.update('keep', '250')), `${kept} true`);
    await assert.rejects(large.update('keep', '1000'), /out of memory/);
    assert.equal(await text(large.update('keep', '0')), `${blocks} true`);
    // With 64-bit addresses the last block is beyond 4 GiB, and the System API gets its address.
    assert.ok((await large.query('last_block')).equals(Buffer.concat([Buffer.alloc(512 * 1024 - 1, 7), Buffer.of((blocks - 1) % 256)])));
  });

  await check('methods whose names are not C identifiers', async () => {
    assert.equal(await text(canister.query('gün')), 'umlaut');
    assert.equal(await text(canister.query('a"b\\c??/d\ne')), 'escaped');
  });

  await check('arguments and answers of any bytes and sizes', async () => {
    const every = Buffer.from(Array.from({ length: 256 }, (_, i) => i));
    assert.deepEqual(await canister.query('echo', every), every);
    assert.deepEqual(await canister.query('echo'), Buffer.alloc(0));
    const large = Buffer.alloc(1_500_000, every);
    assert.ok((await canister.query('echo', large)).equals(large));
  });

  await check('what a message is told', async () => {
    const facts = async answer => Object.fromEntries((await text(answer)).split('\n').map(line => [line.slice(0, line.indexOf(' ')), line.slice(line.indexOf(' ') + 1)]));
    const { subnet, balance, liquid, time, version, ...told } = await facts(canister.query('facts'));
    // The anonymous caller, who created the canister; the 13 nodes of an application subnet.
    assert.deepEqual(told, { caller: '04', info: '0 0', self: canister.id, status: '1', nodes: '13', controller: 'true', replicated: 'false', deadline: '0', counter: 'true' });
    assert.equal(subnet.length, 58);
    assert.ok(BigInt(balance) > BigInt(liquid) && BigInt(liquid) > 900_000_000_000_000n);
    assert.ok(BigInt(time) <= await pic.time() && BigInt(time) > await pic.time() - 1_000_000_000n);
    const update = await facts(canister.update('facts_in_update'));
    assert.equal(update.replicated, 'true');
    assert.ok(Number(version) > 3 && Number(update.version) >= Number(version));
  });

  await check('certified data and the root key', async () => {
    assert.equal(await text(other.update('certificate_in_update')), 'none');
    await other.update('certify', 'certified data');
    assert.match(await text(other.query('certificate')), new RegExp(`^d9d9f7.*${Buffer.from('certified data').toString('hex')}`));
    assert.match(await text(other.update('root_key')), /^308182301d060d2b0601040182dc7c050301[0-9a-f]{230}$/);
  });

  await check('cycles and costs', async () => {
    assert.equal(await text(canister.update('burn', '1000')), '1000');
    const [call, create, noKey, noCurve, noSchnorr, noVetkd] = (await text(canister.query('costs'))).split(' ');
    assert.deepEqual({ call, create, noKey, noCurve, noSchnorr, noVetkd }, { call: 'true', create: 'true', noKey: 'error-2', noCurve: 'error-1', noSchnorr: 'error-2', noVetkd: 'error-2' });
    const request = record({ request_bytes: 'nat64', http_roundtrip_time_ms: 'nat64', raw_response_bytes: 'nat64', transformed_response_bytes: 'nat64', transform_instructions: 'nat64' });
    const cost = async size => Number(await canister.query('http_cost', encode(request, { request_bytes: 100, http_roundtrip_time_ms: 200, raw_response_bytes: size, transformed_response_bytes: size, transform_instructions: 0 })));
    assert.ok(await cost(1000) > 0 && await cost(1_000_000) > await cost(1000));
  });

  await check('environment variables', async () => {
    assert.equal(await text(other.query('environment')), ' false false none none');
    await other.configure({ environment_variables: [{ name: 'GREETING', value: 'grüß dich' }, { name: 'EMPTY', value: '' }] });
    assert.equal(await text(other.query('environment')), 'EMPTY=;GREETING=grüß dich true false (some (grüß dich)) none');
  });

  await check('stable memory', async () => {
    assert.equal(await text(other.update('stable')), '[0, 1, 2, 3, 4, 5, 6, 0] 2 true');
  });

  await check('calls and their callbacks', async () => {
    const call = (words, from = canister) => text(from.update('call', `${other.id} ${words}`));
    assert.equal(await call('echo 0 0 hello world'), 'reply [hello world] refunded 0');
    assert.equal(await call('accept 1000000 0 400000'), 'reply [accepted 400000 of 1000000, left 600000] refunded 600000');
    assert.equal(await call('reject 5 0 no, thanks'), 'reject 4 [no, thanks] refunded 5');
    assert.match(await call('nothing 0 0 x'), /^reject 5 \[.*no update method 'nothing'/s);
    assert.match(await call('fail 0 0 error'), /^reject 5 \[.*uncaught exception: an error/s);
    const [deadline, time] = /deadline (\d+)\ntime (\d+)/.exec(await call('facts_in_update 0 20 x')).slice(1).map(BigInt);
    assert.ok(deadline > time && deadline < time + 21_000_000_000n);
    // All the cycles that the canister may spend, so none are left for the call itself: it is not made, and no callback runs.
    assert.equal(await call('echo all 0 x'), 'not made: 2');
    await canister.install(abiModule, 'reinstall');
    await assert.rejects(call('echo 0 0 fail in the callback'), /uncaught exception: the callback fails/);
    assert.equal(await events(), 'main init() on_cleanup'); // the event of the callback that failed is undone
    assert.equal(await text(canister.update('many_calls', '200')), JSON.stringify(Array.from({ length: 200 }, (_, i) => i * 1001)).replaceAll(',', ', '));
    assert.equal(await text(canister.query('compose', 'xyz')), 'composed xyz');
    assert.equal(await text(canister.update('call_oneway')), '0');
    await pic.tick(2);
    assert.match(await events(), / note\(one way\)$/);
  });

  await check('responses to calls that the heap does not know', async () => {
    const waiting = await install(abiModule);
    const upgraded = await waiting.submit('hold');
    await pic.tick(2);
    await waiting.install(abiModule, 'upgrade');
    await assert.rejects(waiting.result(upgraded), unknown);
    const snapshot = await waiting.snapshot(), before = await events(waiting);
    await waiting.update('note', 'after the snapshot');
    const restored = await waiting.submit('hold');
    await pic.tick(2);
    await waiting.restore(snapshot);
    await assert.rejects(waiting.result(restored), unknown);
    assert.equal(await events(waiting), before);
    const answered = await waiting.submit('hold');
    await pic.tick(2);
    await waiting.update('release');
    assert.equal(await text(waiting.result(answered)), 'released');
  });

  await check('every way to fail traps, and undoes the message', async () => {
    const before = await events(), panic = 'CanisterCalledTrap', trapped = 'CanisterTrapped';
    for (const [way, errorCode, message] of [
      ['trap', panic, /'a trap'/], ['error', panic, /'uncaught exception: an error'/], ['panic', panic, /PANIC at fail Main:\d+:\d+: a panic/], ['index', panic, /index out of bounds/],
      ['exit', panic, /The program called exit\(3\)/], ['recursion', trapped, /stack overflow/], ['memory', panic, /out of memory/],
      ['wait', panic, /waits for something that cannot happen during this message execution/], ['sleep', panic, /IO\.sleep: a canister cannot wait/],
      ['stable read', trapped, /stable memory out of bounds/], ['stable write', panic, /a write to stable memory from outside the array/],
    ]) await assert.rejects(canister.update('fail', way), error => { assert.match(error.message, message, way); assert.equal(error.errorCode, errorCode, way); return true; });
    assert.equal(await events(), before);
    // The smallest read that is refused before there is an array for it.
    await assert.rejects(canister.update('read_stable', String(reach * 2 ** 30)), /a read of stable memory larger than a canister's heap/);
    await assert.rejects(canister.update('read_stable', String(reach * 2 ** 30 - 1)), /out of memory/);
  });

  await check('what a canister does not have is an error that a program can catch', async () => {
    const answers = (await text(canister.query('unavailable'))).split('\n');
    assert.deepEqual(answers.map(line => line.split(':')[0]), ['read', 'write', 'directory', 'random', 'process', 'timer']);
    for (const line of answers) assert.match(line, /unsupported operation .*: not available to a canister\)$/);
    assert.match(answers[3], /raw_rand/);
  });

  await check('tasks, mutexes and promises; what nobody waits for runs at the end', async () => {
    assert.equal(await text(other.update('tasks')), '55 28 (some 7) 42 false');
    assert.match(await events(other), / task$/);
  });

  await check('clocks show the time of the message, in UTC', async () => {
    const second = new Date(Number(await pic.time() / 1_000_000n)).toISOString().slice(0, 19);
    assert.match(await text(canister.query('clocks')), new RegExp(`^true true ${second}\\.\\d{9}\\[UTC\\]$`));
  });

  await check('printed lines are in the canister\'s log', async () => {
    const printing = await install(abiModule);
    await printing.update('print');
    assert.deepEqual(await printing.logs(), ['one line', 'an error\'s line', '', 'two', 'lines', 'straight', 'without an end']);
    await printing.update('print_long', '4099');
    assert.equal((await printing.logs()).at(-1), 'xxx');
    await assert.rejects(printing.update('fail', 'error'));
    assert.match((await printing.logs()).join('\n'), /said before; ?\n?uncaught exception: an error/);
  });

  await check('computations are native Lean\'s', async () => assert.equal(await text(canister.query('report')) + '\n', native.stdout));

  const [start, empty, report] = (await text(canister.query('instructions'))).split(' ').map(Number);
  return { start, empty, report };
}
try {
  await checkExample();
  results.instructions['32-bit'] = await checkFixture(narrow, { heap: 4, blocks: 1500, reach: 4, check });
  results.instructions['64-bit'] = await checkFixture(wide, { heap: 6, blocks: 2500, reach: 32, check: (name, run) => check(`${name} (--wasm64)`, run) });
  await check('an upgrade to 64-bit addresses, and back; the response to a call from before does no harm', async () => {
    const canister = await install(narrow, 'narrow');
    for (const [module, argument] of [[wide, 'wide'], [narrow, 'narrow']]) {
      const before = await canisterEvents(canister), held = await canister.submit('hold');
      await pic.tick(2);
      await canister.install(module, 'upgrade', argument);
      await assert.rejects(canister.result(held), unknown);
      assert.equal(await canisterEvents(canister), `main post_upgrade(${argument}) after [${before} pre_upgrade]`);
    }
  });
} finally { await pic.close(); }

results.finished = new Date().toISOString();
save();
console.log(JSON.stringify({ builds: results.builds, instructions: results.instructions }, null, 1));
if (results.failures.length) { console.error(`${results.failures.length} of ${results.failures.length + results.passed.length} Internet Computer checks failed.`); process.exit(1); }
console.log(`All ${results.passed.length} Internet Computer checks passed.`);
