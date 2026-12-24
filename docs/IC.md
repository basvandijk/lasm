# The Internet Computer

`lasm build Main.lean --target ic` turns a Lean program into a canister: a
WebAssembly module for the [Internet Computer](https://internetcomputer.org)
that imports nothing but its System API (`ic0`). There is no JavaScript in it
and no WASI.

This guide is about the target, which provides what only a compiler can: how a
Lean definition becomes an entry point of the canister, how Lean code calls the
System API, and what Lean's runtime does in a canister. The rest is for
libraries, such as a codec for Candid (the format of messages), `await`, or
state that outlasts an upgrade.

| | `--target ic` |
| --- | --- |
| Output | `ic/main.wasm`; `ic/main.wasm.gz`, the same compressed; `ic/main.did`, if the program declares its [Candid interface](#metadata); `build-info.json`; `THIRD_PARTY_NOTICES.txt`, also embedded in the Wasm as its `lasm.notices` section |
| Runs on | The Internet Computer; PocketIC and other local replicas |
| `main` | Runs when the canister is installed and when it is upgraded |
| Imports | Functions of `ic0` |

`--output DIR` puts these files into `DIR` instead. `--wasm64` makes a module with
64-bit addresses, for a heap of more than 4 GiB
([below](#32-bit-and-64-bit-addresses)).

CI ([`wasi.yml`](../.github/workflows/wasi.yml),
[`scripts/ic/ic-ci.mjs`](../scripts/ic/ic-ci.mjs)) builds
[`examples/ic`](../examples/ic/Main.lean) and the target's conformance fixture
([`test/fixtures/ic-abi`](../test/fixtures/ic-abi/Main.lean)) from source and
checks them in [PocketIC](https://github.com/dfinity/pocketic) 16.1.0, a local
Internet Computer that executes canisters as the network's replicas do.

## Quick start

```lean
@[extern "lasm_ic0_msg_reply_data_append"] opaque msgReplyDataAppend (data : @& ByteArray) : BaseIO Unit
@[extern "lasm_ic0_msg_reply"] opaque msgReply : BaseIO Unit

/-- `greet : () -> (text) query`. The answer is a Candid message: "DIDL", no type definitions, one
value, of the type `text`, with 5 bytes. -/
@[export canister_query__greet] def greet : BaseIO Unit := do
  msgReplyDataAppend ("DIDL".toUTF8 ++ ⟨#[0, 1, 0x71, 5]⟩ ++ "Hello".toUTF8)
  msgReply

def main : IO Unit := pure ()
```

```sh
npx lasm build Main.lean --target ic      # ic/main.wasm, ic/main.wasm.gz
```

Any tool that installs a canister takes the module, for example
[icp-cli](https://github.com/dfinity/icp-cli):

```sh
icp canister install my-canister --wasm ic/main.wasm.gz
icp canister call my-canister greet '()'
```

[`examples/ic`](../examples/ic/Main.lean) has arguments, an update method and a
counter that outlasts upgrades.

## Entry points

A definition of the type `IO Unit` or `BaseIO Unit` becomes an entry point by
its C name. The names in the System API (`canister_query greet`) are not C
identifiers, so methods are exported under names of their own:

| `@[export …]` | The module exports |
| --- | --- |
| `canister_query__greet` | `canister_query greet` |
| `canister_update__greet` | `canister_update greet` |
| `canister_composite_query__greet` | `canister_composite_query greet` |
| `canister_query_hex__67c3bc6e` | `canister_query gün`: the name's UTF-8 bytes in hexadecimal, for any name that is not a C identifier. The other two kinds have this form too |
| `canister_init`, `canister_pre_upgrade`, `canister_post_upgrade`, `canister_inspect_message`, `canister_heartbeat`, `canister_global_timer`, `canister_on_low_wasm_memory` | The same |

Any other symbol that begins with `canister_` is an error, and so are two
methods with one name.

`canister_init` and `canister_post_upgrade` start Lean: they run the program's
module initializers, then `main`, and then the entry point of that name, if the
program has it. Every other entry point runs one Lean definition on the heap
that the ones before it left behind, so an `IO.Ref` that `initialize` makes is
the canister's state. An upgrade discards the heap; what is to outlast it has to
be in stable memory by the end of `canister_pre_upgrade`.

## The System API for Lean code

For each function of the System API there is a C function `lasm_ic0_<name>` on
Lean's own types: bytes are `ByteArray`, text is `String`, cycles are `Nat`. A
program or a library declares those that it uses. These are all of them:

```lean
-- The message: its argument, its sender, and the answer to it or to a call.
@[extern "lasm_ic0_msg_arg_data"] opaque msgArgData : BaseIO ByteArray
@[extern "lasm_ic0_msg_caller"] opaque msgCaller : BaseIO ByteArray
@[extern "lasm_ic0_msg_caller_info_data"] opaque msgCallerInfoData : BaseIO ByteArray
@[extern "lasm_ic0_msg_caller_info_signer"] opaque msgCallerInfoSigner : BaseIO ByteArray
@[extern "lasm_ic0_msg_reject_code"] opaque msgRejectCode : BaseIO UInt32
@[extern "lasm_ic0_msg_reject_msg"] opaque msgRejectMsg : BaseIO String
@[extern "lasm_ic0_msg_deadline"] opaque msgDeadline : BaseIO UInt64
@[extern "lasm_ic0_msg_method_name"] opaque msgMethodName : BaseIO String
@[extern "lasm_ic0_accept_message"] opaque acceptMessage : BaseIO Unit
@[extern "lasm_ic0_msg_reply_data_append"] opaque msgReplyDataAppend (data : @& ByteArray) : BaseIO Unit
@[extern "lasm_ic0_msg_reply"] opaque msgReply : BaseIO Unit
@[extern "lasm_ic0_msg_reject"] opaque msgReject (message : @& String) : BaseIO Unit

-- Cycles; a 128-bit amount that is passed is its high and its low half.
@[extern "lasm_ic0_msg_cycles_available"] opaque msgCyclesAvailable : BaseIO Nat
@[extern "lasm_ic0_msg_cycles_refunded"] opaque msgCyclesRefunded : BaseIO Nat
@[extern "lasm_ic0_msg_cycles_accept"] opaque msgCyclesAccept (high low : UInt64) : BaseIO Nat
@[extern "lasm_ic0_cycles_burn"] opaque cyclesBurn (high low : UInt64) : BaseIO Nat
@[extern "lasm_ic0_canister_cycle_balance"] opaque canisterCycleBalance : BaseIO Nat
@[extern "lasm_ic0_canister_liquid_cycle_balance"] opaque canisterLiquidCycleBalance : BaseIO Nat

-- The canister and its subnet.
@[extern "lasm_ic0_canister_self"] opaque canisterSelf : BaseIO ByteArray
@[extern "lasm_ic0_canister_status"] opaque canisterStatus : BaseIO UInt32
@[extern "lasm_ic0_canister_version"] opaque canisterVersion : BaseIO UInt64
@[extern "lasm_ic0_subnet_self"] opaque subnetSelf : BaseIO ByteArray
@[extern "lasm_ic0_subnet_self_node_count"] opaque subnetSelfNodeCount : BaseIO UInt32
@[extern "lasm_ic0_is_controller"] opaque isController (principal : @& ByteArray) : BaseIO Bool

-- Calls (see below).
@[extern "lasm_ic0_call_new"] opaque callNew (callee : @& ByteArray) (method : @& String) (onReply onReject onCleanup : IO Unit) : BaseIO Unit
@[extern "lasm_ic0_call_new_oneway"] opaque callNewOneway (callee : @& ByteArray) (method : @& String) : BaseIO Unit
@[extern "lasm_ic0_call_data_append"] opaque callDataAppend (data : @& ByteArray) : BaseIO Unit
@[extern "lasm_ic0_call_with_best_effort_response"] opaque callWithBestEffortResponse (seconds : UInt32) : BaseIO Unit
@[extern "lasm_ic0_call_cycles_add"] opaque callCyclesAdd (high low : UInt64) : BaseIO Unit
@[extern "lasm_ic0_call_perform"] opaque callPerform : BaseIO UInt32

-- Stable memory: `stableWrite` writes `size` bytes of `data`, from the byte `start` on.
@[extern "lasm_ic0_stable_size"] opaque stableSize : BaseIO UInt64
@[extern "lasm_ic0_stable_grow"] opaque stableGrow (pages : UInt64) : BaseIO UInt64
@[extern "lasm_ic0_stable_read"] opaque stableRead (offset size : UInt64) : BaseIO ByteArray
@[extern "lasm_ic0_stable_write"] opaque stableWrite (offset : UInt64) (data : @& ByteArray) (start size : UInt64) : BaseIO Unit

-- Certified data and the root key.
@[extern "lasm_ic0_root_key"] opaque rootKey : BaseIO ByteArray
@[extern "lasm_ic0_certified_data_set"] opaque certifiedDataSet (data : @& ByteArray) : BaseIO Unit
@[extern "lasm_ic0_data_certificate_present"] opaque dataCertificatePresent : BaseIO Bool
@[extern "lasm_ic0_data_certificate"] opaque dataCertificate : BaseIO ByteArray

-- Time, counters and the kind of execution.
@[extern "lasm_ic0_time"] opaque time : BaseIO UInt64
@[extern "lasm_ic0_global_timer_set"] opaque globalTimerSet (timestamp : UInt64) : BaseIO UInt64
@[extern "lasm_ic0_performance_counter"] opaque performanceCounter (type : UInt32) : BaseIO UInt64
@[extern "lasm_ic0_in_replicated_execution"] opaque inReplicatedExecution : BaseIO Bool

-- What a call costs; an error is the code of the System API.
@[extern "lasm_ic0_cost_call"] opaque costCall (methodNameSize payloadSize : UInt64) : BaseIO Nat
@[extern "lasm_ic0_cost_create_canister"] opaque costCreateCanister : BaseIO Nat
@[extern "lasm_ic0_cost_http_request"] opaque costHttpRequest (params : @& ByteArray) : BaseIO Nat
@[extern "lasm_ic0_cost_sign_with_ecdsa"] opaque costSignWithEcdsa (key : @& String) (curve : UInt32) : BaseIO (Except UInt32 Nat)
@[extern "lasm_ic0_cost_sign_with_schnorr"] opaque costSignWithSchnorr (key : @& String) (algorithm : UInt32) : BaseIO (Except UInt32 Nat)
@[extern "lasm_ic0_cost_vetkd_derive_key"] opaque costVetkdDeriveKey (key : @& String) (curve : UInt32) : BaseIO (Except UInt32 Nat)

-- Environment variables.
@[extern "lasm_ic0_env_var_count"] opaque envVarCount : BaseIO UInt32
@[extern "lasm_ic0_env_var_name"] opaque envVarName (index : UInt32) : BaseIO String
@[extern "lasm_ic0_env_var_name_exists"] opaque envVarNameExists (name : @& String) : BaseIO Bool
@[extern "lasm_ic0_env_var_value"] opaque envVarValue (name : @& String) : BaseIO String

-- The log, and the end of the message.
@[extern "lasm_ic0_debug_print"] opaque debugPrint (text : @& String) : BaseIO Unit
@[extern "lasm_ic0_trap"] opaque trap (text : @& String) : BaseIO Unit
```

A call takes three actions. `callPerform` answers 0 if the call was made. Then
one of the actions runs in a later message execution: `onReply` or `onReject`
for the response, and `onCleanup` if that one trapped. Otherwise none runs.
With `callNewOneway` there are no actions, and nobody learns of the response.

[The interface specification](https://docs.internetcomputer.org/references/ic-interface-spec)
says what each function does and which entry points may call it. The replica
traps where one may not.

In a build for any other target these functions end the program with a message.
So a canister also builds for Node, and what does not call them can be tested
there.

## What works

| Lean feature | In a canister | Notes |
| --- | --- | --- |
| All pure Lean, big numbers, `Std` data structures, strings | ✓ | |
| `IO.Ref`, `initialize`, `throw`, `try`/`catch` | ✓ | |
| `IO.println`, `IO.eprintln` | ✓ | Line by line to `ic0.debug_print`: the canister's log |
| `IO.getEnv` | ✓ | The canister's environment variables |
| `IO.monoMsNow`, `IO.monoNanosNow`, wall clock, `Std.Time` | ✓ | `ic0.time`, which stands still during a message execution. The local time zone is UTC |
| `Task.spawn`, `IO.asTask`, `Task.get`, `IO.wait`, `IO.Promise`, `Std.Mutex`, `Std.Async` without timers | ✓ | On one thread, as on the edge. A task runs when something waits for it, and those that are left run at the end of the entry point |
| Waiting for what cannot happen during the message execution (`IO.sleep`, a promise that nobody can resolve) | — | Traps: a canister gives up control only by returning. Set a timer, or make a call |
| `IO.getRandomBytes` | — | Every node of a subnet has to compute the same: an `unsupportedOperation` error. The management canister's `raw_rand` gives random bytes |
| `IO.rand` | — | Lean seeds its generator with random bytes when a program that uses it starts, so the build of such a program stops with that error. `randNat (mkStdGen seed)` works, with a seed from `raw_rand` |
| Files, processes, sockets, signals, timers of `Std.Async` | — | `unsupportedOperation` errors |
| `Lasm.JS` | — | No JavaScript: `Lasm.JS.isAvailable` is false and calls fail clearly |
| Memory | Up to 4 GiB, or 18 GiB with [`--wasm64`](#32-bit-and-64-bit-addresses) | The canister's setting `wasm_memory_limit` stops updates earlier: at 3 GiB, unless it is raised |
| Deep recursion | Bounded | By the replica's limit on the Wasm stack, and a C stack of 1 MiB |

### Errors

An IO error that nobody catches traps with its message (`uncaught exception:
…`), and so does whatever ends a native Lean program: a panic (`panic!`, an
index out of bounds with `xs[i]!`), `IO.Process.exit`, an exhausted memory, an
exception in Lean's C++ code. A trap undoes the message execution, so none
leaves a state that is only half changed. A recursion that is too deep is a trap
of the replica's own.

### Responses after an upgrade

The replica keeps two numbers for each callback of a call: its place in the
module's table, and an argument. The response may come when the canister has
been upgraded, or has gone back to a snapshot. So the callbacks have the same
three places in every canister that Lasm links, and the argument is not an
address but a number that the heap maps to the call's actions, and that the
canister most probably never gives again. A response to a call that the heap
does not know traps and changes nothing. A canister should still be stopped
before an upgrade: the actions that waited for the response are gone.

### 32-bit and 64-bit addresses

Lasm compiles to wasm64, and lowers a canister's memory and table to 32 bits
unless `--wasm64` is given. The network runs both kinds of module. It gives a
64-bit one a heap of 18 GiB instead of 4, but charges twice as much for its
instructions ([costs](https://docs.internetcomputer.org/references/cycle-costs)),
so 32 bits are the default. (Installing and upgrading cost the same for both.) A
program is the same for both: `USize` has 64 bits either way.

More than 3 GiB need the canister's setting `wasm_memory_limit` as well, with
either kind of module. One message can touch 6 GiB of the heap. That was also the
limit of a 64-bit canister's heap until
[December 2026](https://github.com/dfinity/ic/commit/4f8e8c0243b9eff0dc60eef8c8440ea9c099a0f3),
and still is in PocketIC 16.1.0 and in the network's documentation. The module
itself declares no maximum.

An upgrade can change a canister from one to the other. The response to a call
from before is then refused, as after any upgrade.

## Metadata

A program that exports `lasm_ic_metadata`, an `Array (String × ByteArray)` or an
action that gives one, declares custom sections of its module:

```lean
@[export lasm_ic_metadata] def metadata : BaseIO (Array (String × ByteArray)) :=
  return #[("icp:public candid:service", "service : { greet : () -> (text) query }\n".toUTF8)]
```

To read them, Lasm starts the program once when it links it, on a stand-in for
the System API. That also shows that its initializers and `main` do not trap
where there is nothing to call. The section `candid:service` is also written to
`main.did`. The interface specification's limits (16 sections, 1 MiB) are
checked.

## How it is built

```
Lean ─▶ C ─▶ wasm64 objects (the Node build, cached) ──┐
                                                       ├─ wasm-ld ─▶ lower atomics ─▶ wasm-opt ─▶ main.wasm
  edge runtime: single-threaded libleanrt, libleancpp, │    --strip-eh --memory64-lowering
  liblasmhost, Emscripten's libc (no threads)          │    --table64-lowering -O3
  Lasm's C host for canisters (src/ic/) ───────────────┘
```

- **The WASI targets' pipeline.** The Node build's application objects are
  relinked with the edge runtime's archives and a C host, with the managed link
  toolchain's clang, wasm-ld and wasm-opt ([WASI.md](WASI.md#how-it-is-built)).
  Nothing new is downloaded, and there is no build of Lean's runtime for this
  target.
- **The host.** [`src/ic/lasm_ic.c`](../src/ic/lasm_ic.c) implements the Lean
  runtime's host operations on the System API, and runs the entry points.
  [`src/ic/ic-entries.mjs`](../src/ic/ic-entries.mjs) makes the module's exports
  from the program's `canister_*` symbols.
- **32 or 64 bits.** `--memory64-lowering` and `--table64-lowering` make a 32-bit
  module. With `--wasm64` they are left out, and the host is compiled for the
  System API of 64-bit modules, whose addresses and sizes are `i64`.
- **Initializers.** Canisters pay for the size of their module as well, so the
  link replaces the Node build's initializer wrappers with the compact ones of
  the edge link ([`edge-initializers.mjs`](../src/edge/edge-initializers.mjs)).
- **`-O3`, not `-Oz`.** A canister pays for each instruction that it executes.
- **Functions of a limited size.** The replica refuses a module if one of its
  functions is too complex: a call or a branch counts 50, most other
  instructions 1 to 3, and a function may have a million. By default wasm-opt
  inlines a function that has only one caller, whatever its size, and so makes
  such functions of many small ones. The link sets two limits: a function of
  more than 3,000 of wasm-opt's expressions stays one
  (`--one-caller-inline-max-function-size`), and nothing is inlined into a
  function that has grown to 100 kB (`--inline-max-combined-binary-size`).
- **Imports.** The link fails if the module imports anything but the functions
  of [`src/ic/ic0.h`](../src/ic/ic0.h).
- **The same bytes.** The same program gives the same `main.wasm`, wherever the
  project is, so its hash (`sha256` in `build-info.json`) can be compared with
  the module hash of a canister that it was installed in. `main.wasm.gz` is
  compressed by Node, and Node's versions do not all compress alike: its hash
  (`compressedSha256`) is the same only with the same version.

## Measurements

By `scripts/ic/ic-ci.mjs` with PocketIC 16.1.0 on x64 Linux with Node 26.13.1
(the times on 2026-12-22, the sizes on 2026-12-24; `LASM_BUILD_JOBS=4`, not yet in
CI, which keeps the same numbers in its `ic-results.json`).

| Module | `main.wasm` | `main.wasm.gz` | Build |
| --- | --- | --- | --- |
| `examples/ic` | 466,525 bytes (0.44 MiB) | 127,444 | 8.4 s; unchanged 0.8 s |
| The conformance fixture | 917,836 bytes (0.88 MiB) | 232,898 | 13.4 s |
| … with `--wasm64`, right after it | 881,048 bytes (0.84 MiB) | 225,423 | 8.0 s |

Without the compact initializer wrappers, a canister that only greets would be
594,267 bytes (149,999 compressed) instead of 453,433 (123,061).

**Instructions.** The fixture's start, up to the end of `main`, takes 3.5 million
of the 300 billion that an installation may execute, and an update that does
nothing takes 245 of 40 billion
([limits](https://docs.internetcomputer.org/references/resource-limits)).

**Recursion.** A small function that is not tail-recursive (`sumTo (x :: xs) = x +
sumTo xs`) reaches 109,217 calls, and `deepSum n = (n + 1) + deepSum n` 81,912.

## Not done

- **A library for canisters.** Candid, `await`, stable data structures and
  timers can be built on the functions above, and are not part of Lasm.
- **Evidence beyond PocketIC.** CI installs nothing on the network.
