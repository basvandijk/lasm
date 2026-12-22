// Reading the metadata a canister declares (src/ic/ic-describe.mjs, docs/IC.md): the
// module is started once, on a stand-in for the System API, and gives its custom
// sections. The modules here are encoded by hand; scripts/ic/ic-ci.mjs reads the
// metadata of real programs.
import test from 'node:test';
import assert from 'node:assert/strict';
import { describeModule } from '../src/ic/ic-describe.mjs';

const u32 = n => { const out = []; do { let b = n & 0x7f; n >>>= 7; if (n) b |= 0x80; out.push(b); } while (n); return out; };
const s32 = n => { const out = []; for (;;) { const b = n & 0x7f; n >>= 7; if (n === 0 && !(b & 0x40) || n === -1 && b & 0x40) { out.push(b); return out; } out.push(b | 0x80); } };
const section = (id, body) => [id, ...u32(body.length), ...body];
const vec = items => [...u32(items.length), ...items.flat()];
const name = text => { const bytes = [...Buffer.from(text)]; return [...u32(bytes.length), ...bytes]; };
const I32 = 0x7f, I64 = 0x7e;
const i32 = value => [0x41, ...s32(value)], i64 = value => [0x42, ...s32(value)], call = index => [0x10, ...u32(index)], drop = 0x1a, unreachable = 0x00;
const le32 = value => [value & 255, value >>> 8 & 255, value >>> 16 & 255, value >>> 24 & 255];

/** A module with a memory of 32 pages, `data` ([[address, bytes]]), `imports`
 * ([[name, parameters, results]] of ic0) and an export lasm_ic_describe with the body `code`.
 * With `wide`, its addresses have 64 bits. */
function moduleWith({ code, imports = [], data = [], wide = false }) {
  const types = [...imports.map(([, parameters, results]) => [0x60, ...vec(parameters.map(t => [t])), ...vec(results.map(t => [t]))]), [0x60, 0, 1, wide ? I64 : I32]];
  const body = [0, ...code, 0x0b];
  return Uint8Array.from([0, 0x61, 0x73, 0x6d, 1, 0, 0, 0, ...section(1, vec(types)),
    ...(imports.length ? section(2, vec(imports.map(([field], i) => [...name('ic0'), ...name(field), 0, ...u32(i)]))) : []),
    ...section(3, vec([u32(imports.length)])), ...section(5, vec([[wide ? 4 : 0, 32]])),
    ...section(7, vec([[...name('memory'), 2, 0], [...name('lasm_ic_describe'), 0, ...u32(imports.length)]])),
    ...section(10, vec([[...u32(body.length), ...body]])),
    ...(data.length ? section(11, vec(data.map(([address, bytes]) => [0, ...(wide ? i64 : i32)(address), 0x0b, ...u32(bytes.length), ...bytes]))) : [])]);
}
/** What lasm_ic_describe (src/ic/lasm_ic.c) leaves in memory for these sections, at 64: the address and size of the list, at 128. */
function described(sections, wide = false) {
  const number = value => [...le32(value), ...(wide ? le32(0) : [])];
  const blob = [...le32(sections.length), ...sections.flatMap(([title, content]) => [title, content].flatMap(part => { const bytes = [...Buffer.from(part)]; return [...le32(bytes.length), ...bytes]; }))];
  return { code: (wide ? i64 : i32)(64), data: [[64, [...number(128), ...number(blob.length)]], [128, blob]], wide };
}
const read = sections => describeModule(moduleWith(described(sections)));

test('the sections a program declares, with their names and contents as they are', () => {
  assert.deepEqual(read([]), []);
  const content = Buffer.from([0, 255, 10, 0]);
  assert.deepEqual(read([['icp:public candid:service', 'service : {}\n'], ['icp:private gün\n', content], ['icp:public ', '']]), [
    { name: 'icp:public candid:service', content: Buffer.from('service : {}\n') }, { name: 'icp:private gün\n', content }, { name: 'icp:public ', content: Buffer.alloc(0) }]);
});

test('the interface specification\'s limits: names, one section of a name, 16 sections, 1 MiB', () => {
  for (const title of ['candid:service', 'icp:public', 'icp:secret x', ' icp:public x', 'ICP:public x'])
    assert.throws(() => read([[title, '']]), { message: `The metadata section ${JSON.stringify(title)} must be named "icp:public <name>" or "icp:private <name>"` });
  assert.throws(() => read([['icp:public a', '1'], ['icp:private a', '2']]), { message: 'Two metadata sections are named "a"' });
  const many = count => Array.from({ length: count }, (_, i) => [`icp:public ${i}`, '']);
  assert.equal(read(many(16)).length, 16);
  assert.throws(() => read(many(17)), { message: 'A canister can have at most 16 metadata sections, not 17' });
  // The names count without their prefix.
  const large = size => [['icp:public ab', Buffer.alloc(size)], ['icp:private c', '']];
  assert.equal(read(large(1048576 - 3))[0].content.length, 1048573);
  assert.throws(() => read(large(1048576 - 2)), { message: 'A canister\'s metadata can have at most 1 MiB in total, not 1048577 bytes' });
});

test('the stand-in for the System API answers questions with nothing or zero', () => {
  // Each answer is the address of an empty list plus the result, so a result other than zero would be read as sections.
  for (const [field, parameters, results] of [['msg_arg_data_size', [], [I32]], ['canister_self_size', [], [I32]], ['env_var_count', [], [I32]],
    ['msg_reject_code', [], [I32]], ['data_certificate_present', [], [I32]], ['env_var_value_size', [I32, I32], [I32]], ['env_var_name_exists', [I32, I32], [I32]]]) {
    const code = [...parameters.flatMap(() => i32(7)), ...call(0), ...i32(64), 0x6a];
    assert.deepEqual(describeModule(moduleWith({ code, imports: [[field, parameters, results]], data: described([]).data })), [], field);
  }
  for (const field of ['time', 'canister_version', 'stable64_size', 'msg_deadline'])
    assert.deepEqual(describeModule(moduleWith({ code: [...call(0), 0xa7, ...i32(64), 0x6a], imports: [[field, [], [I64]]], data: described([]).data })), [], field);
  // Copies write nothing; a balance is 16 bytes of zeros, here over the size of a list that would have one section.
  const copy = moduleWith({ code: [...i32(64), ...i32(0), ...i32(4), ...call(0), ...i32(64)], imports: [['msg_caller_copy', [I32, I32, I32], []]], data: described([]).data });
  assert.deepEqual(describeModule(copy), []);
  const balance = moduleWith({ code: [...i32(128), ...call(0), ...i32(64)], imports: [['canister_cycle_balance128', [I32], []]], data: described([['', '']]).data });
  assert.deepEqual(describeModule(balance), []);
});

test('a program that traps, or does something that only a canister can, stops the build with the reason', () => {
  const stopped = 'The canister stopped while it was started at build time to read its metadata: ';
  const text = 'uncaught exception: no', printed = 'first\u00fc', data = [[256, [...Buffer.from(text)]], [512, [...Buffer.from(printed)]]];
  const trap = [...i32(256), ...i32(Buffer.byteLength(text))], print = [...i32(512), ...i32(Buffer.byteLength(printed))];
  assert.throws(() => describeModule(moduleWith({ code: [...trap, ...call(0), unreachable], imports: [['trap', [I32, I32], []]], data })), { message: stopped + text });
  // What it printed before comes after the reason, a line each.
  assert.throws(() => describeModule(moduleWith({ code: [...print, ...call(1), ...print, ...call(1), ...trap, ...call(0), unreachable],
    imports: [['trap', [I32, I32], []], ['debug_print', [I32, I32], []]], data })), { message: `${stopped}${text}\n${printed}\n${printed}` });
  // A trap of WebAssembly itself.
  assert.throws(() => describeModule(moduleWith({ code: [unreachable] })), error => error.message.startsWith(stopped + 'RuntimeError: ') && /unreachable/.test(error.message));
  for (const [field, parameters, results] of [['call_perform', [], [I32]], ['msg_reply', [], []], ['stable64_grow', [I64], [I64]], ['global_timer_set', [I64], [I64]], ['certified_data_set', [I32, I32], []]]) {
    const code = [...parameters.flatMap(type => type === I64 ? [0x42, 0] : i32(0)), ...call(0), ...results.map(() => drop), ...i32(64)];
    assert.throws(() => describeModule(moduleWith({ code, imports: [[field, parameters, results]], data: described([]).data })), { message: `${stopped}ic0.${field} was called by an initializer. `
      + 'While Lasm reads a canister\'s metadata there is no Internet Computer behind the System API: make this call from an entry point, for example canister_init' });
  }
});

test('a module with 64-bit addresses gives and takes addresses and sizes of 64 bits', () => {
  const settings = { addressBits: 64 }, { data } = described([], true), content = Buffer.from([0, 255]);
  const run = options => describeModule(moduleWith({ data, ...options, wide: true }), settings);
  assert.deepEqual(run(described([['icp:public a', content], ['icp:private b', '']], true)), [{ name: 'icp:public a', content }, { name: 'icp:private b', content: Buffer.alloc(0) }]);
  for (const [field, parameters] of [['msg_arg_data_size', []], ['env_var_count', []], ['env_var_value_size', [I64, I64]]])
    assert.deepEqual(run({ code: [...parameters.flatMap(() => i64(7)), ...call(0), ...i64(64), 0x7c], imports: [[field, parameters, [I64]]] }), [], field);
  assert.deepEqual(run({ code: [...i64(128), ...call(0), ...i64(64)], imports: [['canister_cycle_balance128', [I64], []]], data: described([['', '']], true).data }), []);
  assert.throws(() => run({ code: [...i64(256), ...i64(6), ...call(0), unreachable], imports: [['trap', [I64, I64], []]], data: [[256, [...Buffer.from('reason')]]] }),
    { message: 'The canister stopped while it was started at build time to read its metadata: reason' });
});
