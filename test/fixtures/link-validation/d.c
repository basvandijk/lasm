/* An export with a name of its own, which is also the symbol of another function (as a canister's
 * hook is, src/ic/ic-entries.mjs). */
int state;
__attribute__((noinline)) void hook(void) { state++; }
__attribute__((export_name("hook"))) void entry(void) { hook(); hook(); }
