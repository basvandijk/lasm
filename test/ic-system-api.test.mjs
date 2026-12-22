// The Internet Computer's System API for Lean code (docs/IC.md): the declarations in the
// guide and in the conformance fixture are the functions of library/c/lasm_ic0_bindings.c
// with their Lean types, the canister's copy of that file and the one for other targets
// have the same functions, and src/ic/lasm_ic0.c defines and imports what src/ic/ic0.h
// declares. That the replica knows each import by its name and type is checked by
// scripts/ic/ic-ci.mjs: the fixture's module imports all of them.
import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { usesSystemApi } from '../src/lasm-library.mjs';

const root = fileURLToPath(new URL('../', import.meta.url));
const read = file => readFileSync(join(root, file), 'utf8');
const glue = read('library/c/lasm_ic0_bindings.c'), header = read('src/ic/ic0.h'), host = read('src/ic/lasm_ic0.c');
/** The functions of the glue: [name, C result, C parameters, how it makes its result]. */
const functions = [...glue.matchAll(/^IC0\((\w+), (\w+), \(([^)]*)\),\s*(\S.*)$/gm)].map(match => match.slice(1));
const declarations = text => [...text.matchAll(/^@\[extern "lasm_ic0_(\w+)"\] opaque (\w+)(.*) : BaseIO (.+)$/gm)].map(match => match.slice(1));

/** The Lean types of the C code's parameters and results; an object's by its name or by what makes it. */
const words = { uint8_t: 'Bool', uint32_t: 'UInt32', uint64_t: 'UInt64' }, costOrCode = '(Except UInt32 Nat)';
const parameterType = (type, name) => words[type] ?? (type === 'lean_obj_arg' ? 'IO Unit' : ['data', 'callee', 'principal', 'params'].includes(name) ? '@& ByteArray' : '@& String');
const resultType = (type, name, body) => words[type]
  ?? { stable_read: 'ByteArray', env_var_name: 'String', env_var_value: 'String', cost_sign_with_ecdsa: costOrCode, cost_sign_with_schnorr: costOrCode, cost_vetkd_derive_key: costOrCode }[name]
  ?? { COPY_BYTES: 'ByteArray', COPY_TEXT: 'String', NAT128: 'Nat' }[/^\w*/.exec(body)[0]] ?? 'Unit';
/** `(a b : T) (c : U)` as [T, T, U]. */
const parameterTypes = text => [...text.matchAll(/\(([\w ]+) : ([^)]+)\)/g)].flatMap(([, names, type]) => names.split(' ').map(() => type));

test('the guide and the conformance fixture declare every function, with the types of the C code', () => {
  const guide = declarations(read('docs/IC.md').split('\n## The System API for Lean code\n')[1]), fixture = declarations(read('test/fixtures/ic-abi/Main.lean'));
  assert.equal(functions.length, 54);
  assert.deepEqual(guide, fixture);
  assert.deepEqual(guide.map(([name]) => name), functions.map(([, name]) => name), 'all of them, in the order of the C file');
  for (const [i, [result, name, parameters, body]] of functions.entries()) {
    const [, lean, declared, type] = guide[i];
    assert.equal(lean, name.replace(/_(\w)/g, (_, letter) => letter.toUpperCase()));
    assert.deepEqual(parameterTypes(declared), parameters === 'void' ? [] : parameters.split(', ').map(parameter => parameterType(...parameter.split(' '))), name);
    assert.equal(type, resultType(result, name, body), name);
  }
  // The guide's other examples, and the example canister, declare functions of the list.
  const known = new Set(functions.map(([, name]) => name));
  for (const file of ['docs/IC.md', 'examples/ic/Main.lean'])
    for (const [, name] of read(file).matchAll(/"lasm_ic0_(\w+)"/g)) assert.ok(known.has(name), `${file}: ${name}`);
});

test('the glue is one list for canisters and for the other targets, where each function ends the program', () => {
  const [canister, other] = glue.slice(glue.indexOf('#ifdef LASM_IC'), glue.indexOf('#endif')).split('\n#else\n');
  assert.match(canister, /^#define IC0\(result, name, parameters, \.\.\.\) LEAN_EXPORT result lasm_ic0_##name parameters __VA_ARGS__$/m);
  assert.match(other, /^#define IC0\(result, name, parameters, \.\.\.\) LEAN_EXPORT result lasm_ic0_##name parameters \{ unavailable\(#name\); \}$/m);
  assert.doesNotMatch(glue.split('\n#endif\n')[1], /^#/m, 'no function is for one of them only');
  assert.match(glue, /^LEAN_EXPORT const char lasm_ic0_bindings\[\]/m, 'the symbol by which the link finds the other build\'s copy');
});

test('the host defines every function of ic0.h on an import of that name', () => {
  const signature = text => text.replace(/\s+/g, ' ').trim();
  const declared = [...header.matchAll(/^((?:_Noreturn )?\w+) (ic0_\w+)\(([^)]*)\);/gm)].map(([, type, name, parameters]) => signature(`${type} ${name}(${parameters})`));
  const sized = [...host.matchAll(/^SIZED\((\w+)\)$/gm)].flatMap(([, name]) => [`size_t ic0_${name}_size(void)`, `void ic0_${name}_copy(void *dst, size_t offset, size_t size)`]);
  const defined = [...host.matchAll(/^((?:_Noreturn )?\w+) (ic0_\w+)\(([^)]*)\) \{/gm)].map(([, type, name, parameters]) => signature(`${type} ${name}(${parameters})`));
  assert.ok(declared.length > 60);
  assert.deepEqual([...sized, ...defined].sort(), [...declared].sort());
  const imported = [...host.matchAll(/^IC0\(\w+, (\w+), /gm)].map(match => match[1]);
  assert.deepEqual(imported.map(name => `ic0_${name}`).sort(), declared.map(text => /ic0_\w+/.exec(text)[0]).sort());
  // Each calls the import of its own name, once.
  for (const [, name, body] of host.matchAll(/^(?:_Noreturn )?\w+ ic0_(\w+)\([^)]*\) \{([^}]*)\}/gm))
    assert.deepEqual([...body.matchAll(/\bimport_(\w+)\(/g)].map(match => match[1]), [name]);
});

test('a program gets the glue when its C declares one of the functions', context => {
  const directory = mkdtempSync(join(tmpdir(), 'lasm-ic0-'));
  context.after(() => rmSync(directory, { recursive: true, force: true }));
  const file = (name, text) => { writeFileSync(join(directory, name), text); return join(directory, name); };
  const plain = file('Plain.c', 'lean_object* initialize_Main(uint8_t builtin);\nlean_object* l_lasm_ic0_x(lean_object*);\n');
  const canister = file('Canister.c', 'lean_object* lasm_ic0_msg_reply();\n');
  assert.equal(usesSystemApi([]), false);
  assert.equal(usesSystemApi([plain]), false);
  assert.equal(usesSystemApi([plain, canister]), true);
});
