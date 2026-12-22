// A client of the PocketIC server (https://github.com/dfinity/pocketic), a local Internet
// Computer that runs the replica's own execution environment, for scripts/ic/ic-ci.mjs: its
// REST API over fetch, and as much of Candid as the management canister's messages need.
import { spawn } from 'node:child_process';
import { mkdtempSync, readFileSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { headlessEnvironment } from '../edge/headless.mjs';

const pause = ms => new Promise(resolve => setTimeout(resolve, ms));
const base64 = bytes => Buffer.from(bytes).toString('base64');

// ---- Candid (https://github.com/dfinity/candid/blob/master/spec/Candid.md) ----
const primitive = { bool: -2, nat: -3, nat8: -5, nat64: -8, text: -15, principal: -24, null: -1 };
const opt = of => ({ kind: 'opt', of }), vec = of => ({ kind: 'vec', of }), blob = vec('nat8');
const composite = kind => fields => ({ kind, fields: Object.entries(fields).map(([name, type]) => ({ name, type, hash: fieldHash(name) })).sort((a, b) => a.hash - b.hash) });
export const record = composite('record');
const variant = composite('variant');
const opcode = { opt: -18, vec: -19, record: -20, variant: -21 };
const fieldHash = name => Buffer.from(name).reduce((hash, byte) => (Math.imul(hash, 223) + byte) >>> 0, 0);
function leb(value) { let n = BigInt(value); const out = []; do { let byte = Number(n & 127n); n >>= 7n; if (n) byte |= 128; out.push(byte); } while (n); return out; }
function sleb(value) { let n = BigInt(value); const out = []; for (;;) { const byte = Number(n & 127n); n >>= 7n; if (n === 0n && !(byte & 64) || n === -1n && byte & 64) return [...out, byte]; out.push(byte | 128); } }

/** The message with one value. A record is an object, a variant { case: value }, an absent option undefined. */
export function encode(type, value) {
  const table = [], indexes = new Map();
  const reference = type => {
    if (typeof type === 'string') return sleb(primitive[type]);
    if (!indexes.has(type)) {
      const index = table.push([]) - 1;
      indexes.set(type, index);
      table[index] = [...sleb(opcode[type.kind]), ...(type.of ? reference(type.of) : [...leb(type.fields.length), ...type.fields.flatMap(f => [...leb(f.hash), ...reference(f.type)])])];
    }
    return sleb(indexes.get(type));
  };
  const write = (type, value) => {
    if (type === blob) return [...leb(value.length), ...value];
    switch (type.kind ?? type) {
      case 'null': return [];
      case 'bool': return [value ? 1 : 0];
      case 'nat': return leb(value);
      case 'nat64': { const bytes = Buffer.alloc(8); bytes.writeBigUInt64LE(BigInt(value)); return [...bytes]; }
      case 'text': { const bytes = Buffer.from(value); return [...leb(bytes.length), ...bytes]; }
      case 'principal': return [1, ...leb(value.length), ...value];
      case 'opt': return value === undefined ? [0] : [1, ...write(type.of, value)];
      case 'vec': return [...leb(value.length), ...value.flatMap(item => write(type.of, item))];
      case 'record': return type.fields.flatMap(f => write(f.type, value[f.name]));
      case 'variant': { const index = type.fields.findIndex(f => Object.hasOwn(value, f.name)); return [...leb(index), ...write(type.fields[index].type, value[type.fields[index].name])]; }
    }
  };
  const root = reference(type);
  return Buffer.from([...Buffer.from('DIDL'), ...leb(table.length), ...table.flat(), 1, ...root, ...write(type, value)]);
}
/** The first value of a message; record fields and variant cases are named as `names` says, others by their hash. */
function decode(bytes, names = []) {
  const known = new Map(names.map(name => [fieldHash(name), name]));
  let at = 4;
  const unsigned = () => { let n = 0n, shift = 0n, byte; do { byte = bytes[at++]; n |= BigInt(byte & 127) << shift; shift += 7n; } while (byte & 128); return n; };
  const signed = () => { let n = 0n, shift = 0n, byte; do { byte = bytes[at++]; n |= BigInt(byte & 127) << shift; shift += 7n; } while (byte & 128); return Number(byte & 64 ? n - (1n << shift) : n); };
  const take = size => { at += Number(size); return bytes.subarray(at - Number(size), at); };
  const list = item => Array.from({ length: Number(unsigned()) }, item);
  const fields = () => list(() => { const hash = Number(unsigned()); return { name: known.get(hash) ?? hash, type: signed() }; });
  const table = list(() => { const code = signed(); return { code, ...(code === opcode.opt || code === opcode.vec ? { of: signed() } : { fields: fields() }) }; });
  const read = type => {
    if (type >= 0) {
      const { code, of, fields } = table[type];
      if (code === opcode.opt) return bytes[at++] ? read(of) : undefined;
      if (code === opcode.vec) { const size = unsigned(); return of === primitive.nat8 ? take(size) : Array.from({ length: Number(size) }, () => read(of)); }
      if (code === opcode.record) return Object.fromEntries(fields.map(f => [f.name, read(f.type)]));
      const chosen = fields[Number(unsigned())];
      return { [chosen.name]: read(chosen.type) };
    }
    switch (type) {
      case primitive.null: return null;
      case primitive.bool: return bytes[at++] === 1;
      case primitive.nat: return unsigned();
      case primitive.nat8: return bytes[at++];
      case primitive.nat64: return take(8).readBigUInt64LE();
      case primitive.text: return take(unsigned()).toString('utf8');
      case primitive.principal: at++; return take(unsigned());
      default: throw new Error(`Candid type ${type} is not one that this client reads`);
    }
  };
  const [type] = list(signed);
  return read(type);
}

// ---- The server ----
/** A message was rejected, or its method trapped. */
export class CallError extends Error {
  constructor({ reject_code, reject_message, error_code }) { super(reject_message); this.rejectCode = reject_code; this.errorCode = error_code; }
}
const anonymous = Buffer.from([4]), managementCanister = Buffer.alloc(0);
const settingsType = record({ environment_variables: opt(vec(record({ name: 'text', value: 'text' }))), wasm_memory_limit: opt('nat'), wasm_memory_threshold: opt('nat') });
const installMode = variant({ install: 'null', reinstall: 'null', upgrade: 'null' });

/** Starts a server with one application subnet; `close` ends it. */
export async function startPocketIc(binary) {
  const directory = mkdtempSync(join(tmpdir(), 'lasm-pocket-ic-')), portFile = join(directory, 'port');
  const server = spawn(binary, ['--port-file', portFile, '--ttl', '300'], { stdio: ['ignore', 'ignore', 'pipe'], env: headlessEnvironment() });
  let log = '', port;
  server.stderr.on('data', text => { log = (log + text).slice(-20000); });
  const close = () => { server.kill('SIGTERM'); rmSync(directory, { recursive: true, force: true }); };
  for (let waited = 0; !port; waited += 10) {
    if (server.exitCode !== null || waited > 60_000) { close(); throw new Error(`PocketIC did not start:\n${log}`); }
    await pause(10);
    try { const text = readFileSync(portFile, 'utf8'); if (text.endsWith('\n')) port = Number(text); } catch { /* not written yet */ }
  }
  // Times are numbers of nanoseconds in JSON, larger than a number of JavaScript is exact.
  const parse = text => JSON.parse(text, (_, value, { source } = {}) => typeof value === 'number' && !Number.isSafeInteger(value) ? BigInt(source) : value);
  const stringify = body => JSON.stringify(body, (_, value) => typeof value === 'bigint' ? JSON.rawJSON(String(value)) : value);
  async function request(method, path, body) {
    for (;;) {
      const response = await fetch(`http://127.0.0.1:${port}${path}`, { method, headers: { 'content-type': 'application/json' }, body: body && stringify(body) });
      const text = await response.text();
      if (response.ok && response.status !== 202) return text ? parse(text) : null;
      // 202: the operation goes on, and its result is read by its label; 409: the instance is busy with another one.
      if (response.status === 202) {
        const { state_label: label, op_id: operation } = JSON.parse(text), started = Date.now();
        while (Date.now() - started < 120_000) {
          const state = await fetch(`http://127.0.0.1:${port}/read_graph/${label}/${operation}`), result = await state.text();
          if (state.ok && result !== 'null') return parse(result);
          await pause(5);
        }
        throw new Error(`PocketIC ${method} ${path}: no result after two minutes`);
      }
      if (response.status !== 409) throw new Error(`PocketIC ${method} ${path}: HTTP ${response.status} ${text}`);
      await pause(5);
    }
  }
  const subnet = { state_config: 'New', dts_flag: 'Enabled', instruction_config: 'Production', cost_schedule: 'Normal' };
  const created = await request('POST', '/instances', { subnet_config_set: { system: [], cloud_engine: [], verified_application: [], application: [subnet] } });
  if (!created.Created) { close(); throw new Error(`PocketIC: ${JSON.stringify(created)}`); }
  const instance = `/instances/${created.Created.instance_id}`;
  const post = (path, body = {}) => request('POST', instance + path, body);
  const answer = result => { if (result.Err) throw new CallError(result.Err); return result.Ok; };
  const message = (canister, method, argument, { effective = canister } = {}) => ({ sender: base64(anonymous), canister_id: base64(canister), method, payload: base64(argument),
    effective_principal: effective.length ? { CanisterId: base64(effective) } : 'None' });
  const query = async (...call) => Buffer.from(answer(await post('/read/query', message(...call))), 'base64');
  const submit = async (...call) => answer(await post('/update/submit_ingress_message', message(...call)));
  const result = async submitted => Buffer.from(answer(await post('/update/await_ingress_message', submitted)), 'base64');
  const manage = async (method, fields, value, effective = managementCanister) => result(await submit(managementCanister, method, encode(record(fields), value), { effective }));

  const time = async () => BigInt((await request('GET', instance + '/read/get_time')).nanos_since_epoch);
  return {
    close: async () => { try { await request('DELETE', instance); } finally { close(); } },
    /** Runs so many rounds. */
    async tick(rounds = 1) { for (; rounds; rounds--) await post('/update/tick'); },
    /** Nanoseconds since 1970. Each round adds one, and `advance` so many seconds. */
    time,
    async advance(seconds) { await post('/update/set_time', { nanos_since_epoch: await time() + BigInt(seconds) * 1_000_000_000n }); },
    /** A new, empty canister. */
    async create(cycles = 1_000_000_000_000_000n) {
      const { canister_id: id } = decode(await manage('provisional_create_canister_with_cycles', { amount: opt('nat') }, { amount: cycles }), ['canister_id']);
      return {
        id: id.toString('hex'),
        /** mode: 'install', 'reinstall' or 'upgrade'. */
        install: (wasm, mode, argument = '') => manage('install_code', { mode: installMode, canister_id: 'principal', wasm_module: blob, arg: blob },
          { mode: { [mode]: null }, canister_id: id, wasm_module: wasm, arg: Buffer.from(argument) }, id),
        configure: settings => manage('update_settings', { canister_id: 'principal', settings: settingsType }, { canister_id: id, settings }, id),
        // The answers are Buffers, whose text String() gives.
        query: (method, argument = '') => query(id, method, Buffer.from(argument)),
        update: async (method, argument = '') => result(await submit(id, method, Buffer.from(argument))),
        /** An update call whose answer `result` waits for. */
        submit: (method, argument = '') => submit(id, method, Buffer.from(argument)),
        result,
        async snapshot() { return decode(await manage('take_canister_snapshot', { canister_id: 'principal' }, { canister_id: id }, id), ['id']).id; },
        restore: snapshot => manage('load_canister_snapshot', { canister_id: 'principal', snapshot_id: blob }, { canister_id: id, snapshot_id: snapshot }, id),
        async logs() {
          const reply = await query(managementCanister, 'fetch_canister_logs', encode(record({ canister_id: 'principal' }), { canister_id: id }), { effective: id });
          return decode(reply, ['canister_log_records', 'content']).canister_log_records.map(entry => String(entry.content));
        },
      };
    },
  };
}
