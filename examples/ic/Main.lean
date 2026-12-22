/-
A canister for the Internet Computer (docs/IC.md):
  lasm build Main.lean --target ic
It greets, and it has a counter that outlasts upgrades. Its messages are Candid, the Internet
Computer's format for them, of which it knows the two types that it uses. A library for
canisters would do that part, and would keep the state as well.
CI (.github/workflows/wasi.yml) runs it in PocketIC, a local Internet Computer.
-/

/-! ## The functions of the System API that it calls -/

@[extern "lasm_ic0_msg_arg_data"] opaque argData : BaseIO ByteArray
@[extern "lasm_ic0_msg_reply_data_append"] opaque replyDataAppend (data : @& ByteArray) : BaseIO Unit
@[extern "lasm_ic0_msg_reply"] opaque msgReply : BaseIO Unit
@[extern "lasm_ic0_stable_size"] opaque stableSize : BaseIO UInt64
@[extern "lasm_ic0_stable_grow"] opaque stableGrow (pages : UInt64) : BaseIO UInt64
@[extern "lasm_ic0_stable_read"] opaque stableRead (offset size : UInt64) : BaseIO ByteArray
@[extern "lasm_ic0_stable_write"] opaque stableWrite (offset : UInt64) (data : @& ByteArray) (start size : UInt64) : BaseIO Unit

/-! ## As much Candid as it needs -/

/-- Seven bits of the number in each byte, the lowest first; all but the last have their high bit set. -/
partial def leb128 (n : Nat) (bytes : ByteArray := .empty) : ByteArray :=
  if n < 128 then bytes.push n.toUInt8 else leb128 (n / 128) (bytes.push (n % 128 + 128).toUInt8)

/-- The number at the start of `bytes`, and the bytes after it. -/
def readLeb128 : List UInt8 → Option (Nat × List UInt8)
  | [] => none
  | byte :: rest => if byte < 128 then some (byte.toNat, rest) else do
      let (high, rest) ← readLeb128 rest
      return (high * 128 + (byte.toNat - 128), rest)

/-- A message with one value: the magic word, no type definitions, one value, its type's code, the value. -/
def message (type : UInt8) (value : ByteArray) : ByteArray := "DIDL".toUTF8 ++ ⟨#[0, 1, type]⟩ ++ value
def natType : UInt8 := 0x7d
def textType : UInt8 := 0x71

/-- The value in the argument, which has to be one of this type and nothing else. -/
def argument (type : UInt8) (name : String) (read : List UInt8 → Option α) : IO α := do
  let bytes ← argData
  if (bytes.extract 0 7).data == (message type .empty).data then
    if let some value := read (bytes.extract 7 bytes.size).toList then return value
  throw (IO.userError s!"the argument is not (a {name})")
def natArgument : IO Nat := argument natType "nat" fun bytes => do
  let (n, []) ← readLeb128 bytes | none
  return n
def textArgument : IO String := argument textType "text" fun bytes => do
  let (size, bytes) ← readLeb128 bytes
  guard (size == bytes.length)
  String.fromUTF8? ⟨bytes.toArray⟩

def reply (bytes : ByteArray) : IO Unit := do replyDataAppend bytes; msgReply
def replyNat (n : Nat) : IO Unit := reply (message natType (leb128 n))
def replyText (text : String) : IO Unit := reply (message textType (leb128 text.utf8ByteSize ++ text.toUTF8))

/-! ## The canister -/

/-- The heap, and this with it, stays from message to message. -/
initialize counter : IO.Ref Nat ← IO.mkRef 0

@[export canister_query__greet] def greet : IO Unit := do replyText s!"Hello, {← textArgument}!"
@[export canister_query__get] def get : IO Unit := do replyNat (← counter.get)
@[export canister_update__add] def add : IO Unit := do
  let n ← natArgument
  counter.modify (· + n)
  get

/-- An upgrade discards the heap and keeps the stable memory. -/
@[export canister_pre_upgrade] def save : IO Unit := do
  let bytes := leb128 (← counter.get)
  let pages := (bytes.size.toUInt64 + 65535) / 65536
  if (← stableSize) < pages then discard <| stableGrow (pages - (← stableSize))
  stableWrite 0 bytes 0 bytes.size.toUInt64
@[export canister_post_upgrade] def restore : IO Unit := do
  let some (n, _) := readLeb128 (← stableRead 0 ((← stableSize) * 65536)).toList | throw (IO.userError "there is no saved counter")
  counter.set n

/-- The canister's interface, for its callers. -/
@[export lasm_ic_metadata] def metadata : BaseIO (Array (String × ByteArray)) :=
  return #[("icp:public candid:service", "service : {
  greet : (text) -> (text) query;
  get : () -> (nat) query;
  add : (nat) -> (nat);
}
".toUTF8)]

/-- Runs when the canister is installed and when it is upgraded. -/
def main : IO Unit := IO.println "ready"
