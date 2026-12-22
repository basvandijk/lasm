## WASI, Fastly and wasi-http

- **Smaller modules.** `--target wasi`, `fastly` and `wasi-http` now link the compact initializer wrappers of the edge and browser targets. The examples' modules are 20 to 23 % smaller: `examples/wasi-cli` went from 946,618 to 756,772 bytes (gzip 228,660 to 191,372), `examples/fastly` from 779,513 to 596,874. Programs behave as before.
