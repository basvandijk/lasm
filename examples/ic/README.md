# ic: a canister for the Internet Computer

A WebAssembly module that imports only the Internet Computer's System API. It has
two queries, an update method and a counter that outlasts upgrades, and its messages
are Candid. It uses no library: it calls the System API itself, and it knows as much
of Candid as it needs.

```sh
cd examples/ic
npx @lasm/cli build Main.lean --target ic         # ic/main.wasm, ic/main.wasm.gz, ic/main.did
```

[icp-cli](https://github.com/dfinity/icp-cli) or any other tool that installs
canisters takes the module. For a canister of the name `counter`:

```sh
icp canister install counter --wasm ic/main.wasm.gz
icp canister call counter greet '("Lean")'        # ("Hello, Lean!")
icp canister call counter add '(5)'               # (5)
```

CI installs, calls and upgrades it in PocketIC, a local Internet Computer
([wasi.yml](../../.github/workflows/wasi.yml)). Guide: [docs/IC.md](../../docs/IC.md).
