/-
Lasm.target in a canister for the Internet Computer (scripts/ci/target-report.mjs):
`main` prints it when the canister starts, for which it needs an entry point.
-/
import Lasm.Target

@[export canister_init] def init : IO Unit := pure ()

def main : IO Unit := IO.println s!"lasm target {Lasm.target}"
