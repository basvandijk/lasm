/-
The Internet Computer target's conformance fixture (docs/IC.md): a canister that
declares and calls every function of the System API that Lasm binds, and has an entry
point for each thing that the target promises.
  lasm build Main.lean --target ic
scripts/ic/ic-ci.mjs installs it in PocketIC, calls the entry points and checks what they
answer. Arguments and answers are plain text, not Candid, which is a library's business.
On native Lean and on Node, `report` as the program's argument prints what the method `report`
answers, and `time` calls the System API, which only a canister can.
-/
import Std.Async
import Std.Data.HashMap
import Std.Sync.Mutex
import Std.Time
open Std.Async (Async async await)

namespace IC0
-- The declarations of docs/IC.md, word for word (test/ic-system-api.test.mjs).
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

@[extern "lasm_ic0_msg_cycles_available"] opaque msgCyclesAvailable : BaseIO Nat
@[extern "lasm_ic0_msg_cycles_refunded"] opaque msgCyclesRefunded : BaseIO Nat
@[extern "lasm_ic0_msg_cycles_accept"] opaque msgCyclesAccept (high low : UInt64) : BaseIO Nat
@[extern "lasm_ic0_cycles_burn"] opaque cyclesBurn (high low : UInt64) : BaseIO Nat
@[extern "lasm_ic0_canister_cycle_balance"] opaque canisterCycleBalance : BaseIO Nat
@[extern "lasm_ic0_canister_liquid_cycle_balance"] opaque canisterLiquidCycleBalance : BaseIO Nat

@[extern "lasm_ic0_canister_self"] opaque canisterSelf : BaseIO ByteArray
@[extern "lasm_ic0_canister_status"] opaque canisterStatus : BaseIO UInt32
@[extern "lasm_ic0_canister_version"] opaque canisterVersion : BaseIO UInt64
@[extern "lasm_ic0_subnet_self"] opaque subnetSelf : BaseIO ByteArray
@[extern "lasm_ic0_subnet_self_node_count"] opaque subnetSelfNodeCount : BaseIO UInt32
@[extern "lasm_ic0_is_controller"] opaque isController (principal : @& ByteArray) : BaseIO Bool

@[extern "lasm_ic0_call_new"] opaque callNew (callee : @& ByteArray) (method : @& String) (onReply onReject onCleanup : IO Unit) : BaseIO Unit
@[extern "lasm_ic0_call_new_oneway"] opaque callNewOneway (callee : @& ByteArray) (method : @& String) : BaseIO Unit
@[extern "lasm_ic0_call_data_append"] opaque callDataAppend (data : @& ByteArray) : BaseIO Unit
@[extern "lasm_ic0_call_with_best_effort_response"] opaque callWithBestEffortResponse (seconds : UInt32) : BaseIO Unit
@[extern "lasm_ic0_call_cycles_add"] opaque callCyclesAdd (high low : UInt64) : BaseIO Unit
@[extern "lasm_ic0_call_perform"] opaque callPerform : BaseIO UInt32

@[extern "lasm_ic0_stable_size"] opaque stableSize : BaseIO UInt64
@[extern "lasm_ic0_stable_grow"] opaque stableGrow (pages : UInt64) : BaseIO UInt64
@[extern "lasm_ic0_stable_read"] opaque stableRead (offset size : UInt64) : BaseIO ByteArray
@[extern "lasm_ic0_stable_write"] opaque stableWrite (offset : UInt64) (data : @& ByteArray) (start size : UInt64) : BaseIO Unit

@[extern "lasm_ic0_root_key"] opaque rootKey : BaseIO ByteArray
@[extern "lasm_ic0_certified_data_set"] opaque certifiedDataSet (data : @& ByteArray) : BaseIO Unit
@[extern "lasm_ic0_data_certificate_present"] opaque dataCertificatePresent : BaseIO Bool
@[extern "lasm_ic0_data_certificate"] opaque dataCertificate : BaseIO ByteArray

@[extern "lasm_ic0_time"] opaque time : BaseIO UInt64
@[extern "lasm_ic0_global_timer_set"] opaque globalTimerSet (timestamp : UInt64) : BaseIO UInt64
@[extern "lasm_ic0_performance_counter"] opaque performanceCounter (type : UInt32) : BaseIO UInt64
@[extern "lasm_ic0_in_replicated_execution"] opaque inReplicatedExecution : BaseIO Bool

@[extern "lasm_ic0_cost_call"] opaque costCall (methodNameSize payloadSize : UInt64) : BaseIO Nat
@[extern "lasm_ic0_cost_create_canister"] opaque costCreateCanister : BaseIO Nat
@[extern "lasm_ic0_cost_http_request"] opaque costHttpRequest (params : @& ByteArray) : BaseIO Nat
@[extern "lasm_ic0_cost_sign_with_ecdsa"] opaque costSignWithEcdsa (key : @& String) (curve : UInt32) : BaseIO (Except UInt32 Nat)
@[extern "lasm_ic0_cost_sign_with_schnorr"] opaque costSignWithSchnorr (key : @& String) (algorithm : UInt32) : BaseIO (Except UInt32 Nat)
@[extern "lasm_ic0_cost_vetkd_derive_key"] opaque costVetkdDeriveKey (key : @& String) (curve : UInt32) : BaseIO (Except UInt32 Nat)

@[extern "lasm_ic0_env_var_count"] opaque envVarCount : BaseIO UInt32
@[extern "lasm_ic0_env_var_name"] opaque envVarName (index : UInt32) : BaseIO String
@[extern "lasm_ic0_env_var_name_exists"] opaque envVarNameExists (name : @& String) : BaseIO Bool
@[extern "lasm_ic0_env_var_value"] opaque envVarValue (name : @& String) : BaseIO String

@[extern "lasm_ic0_debug_print"] opaque debugPrint (text : @& String) : BaseIO Unit
@[extern "lasm_ic0_trap"] opaque trap (text : @& String) : BaseIO Unit
end IC0

/-! ## Text in, text out -/

def hexDigits (bytes : ByteArray) : String :=
  bytes.foldl (fun text b => (text.push (Nat.digitChar (b.toNat / 16))).push (Nat.digitChar (b.toNat % 16))) ""

def fromHex (text : String) : ByteArray :=
  let digit (c : Char) := if c.isDigit then c.toNat - '0'.toNat else c.toNat - 'a'.toNat + 10
  let rec go : List Char → ByteArray → ByteArray
    | high :: low :: rest, bytes => go rest (bytes.push (digit high * 16 + digit low).toUInt8)
    | _, bytes => bytes
  go text.toList .empty

def argument : IO String := do
  let some text := String.fromUTF8? (← IC0.msgArgData) | throw (IO.userError "the argument is not text")
  return text

/-- The answer, in two pieces. -/
def reply (text : String) : IO Unit := do
  let bytes := text.toUTF8
  IC0.msgReplyDataAppend (bytes.extract 0 (bytes.size / 2))
  IC0.msgReplyDataAppend (bytes.extract (bytes.size / 2) bytes.size)
  IC0.msgReply

/-! ## The canister's life: `main`, the hooks, what an upgrade keeps -/

/-- What has happened since the last install or upgrade, in order. -/
initialize events : IO.Ref (Array String) ← IO.mkRef #[]
initialize heartbeats : IO.Ref Nat ← IO.mkRef 0
def event (name : String) : BaseIO Unit := events.modify (·.push name)

@[export canister_init] def onInit : IO Unit := do event s!"init({← argument})"

/-- The events go into stable memory: two bytes of size, then the text. -/
@[export canister_pre_upgrade] def onPreUpgrade : IO Unit := do
  event "pre_upgrade"
  let text := (" ".intercalate (← events.get).toList).toUTF8
  if (← IC0.stableSize) == 0 then discard <| IC0.stableGrow 1
  IC0.stableWrite 0 ⟨#[(text.size / 256).toUInt8, text.size.toUInt8]⟩ 0 2
  IC0.stableWrite 2 text 0 text.size.toUInt64

@[export canister_post_upgrade] def onPostUpgrade : IO Unit := do
  let size := (← IC0.stableRead 0 2).foldl (fun size byte => size * 256 + byte.toNat) 0
  let text ← IC0.stableRead 2 size.toUInt64
  event s!"post_upgrade({← argument}) after [{String.fromUTF8! text}]"

@[export canister_inspect_message] def onInspect : IO Unit := do
  if (← IC0.msgMethodName) != "refused" then IC0.acceptMessage
@[export canister_heartbeat] def onHeartbeat : IO Unit := heartbeats.modify (· + 1)
@[export canister_global_timer] def onTimer : IO Unit := event "global_timer"
@[export canister_on_low_wasm_memory] def onLowMemory : IO Unit := event "on_low_wasm_memory"

@[export canister_query__events] def getEvents : IO Unit := do reply (" ".intercalate (← events.get).toList)
@[export canister_query__heartbeats] def getHeartbeats : IO Unit := do reply (toString (← heartbeats.get))
@[export canister_update__refused] def refused : IO Unit := do reply "not refused"
@[export canister_update__note] def note : IO Unit := do event s!"note({← argument})"; reply ""

/-! ## Methods and their names -/

@[export canister_query__echo] def echo : IO Unit := do
  IC0.msgReplyDataAppend (← IC0.msgArgData)
  IC0.msgReply
-- `gün`, and a name that C has to escape: a"b\c??/d, a line end, e.
@[export canister_query_hex__67c3bc6e] def umlaut : IO Unit := reply "umlaut"
@[export canister_query_hex__6122625c633f3f2f640a65] def escaped : IO Unit := reply "escaped"

/-! ## What a message is told -/

def facts : IO Unit := do
  let caller ← IC0.msgCaller
  let lines := [s!"caller {hexDigits caller}", s!"info {(← IC0.msgCallerInfoData).size} {(← IC0.msgCallerInfoSigner).size}",
    s!"self {hexDigits (← IC0.canisterSelf)}", s!"status {← IC0.canisterStatus}", s!"version {← IC0.canisterVersion}",
    s!"subnet {hexDigits (← IC0.subnetSelf)}", s!"nodes {← IC0.subnetSelfNodeCount}", s!"controller {← IC0.isController caller}",
    s!"replicated {← IC0.inReplicatedExecution}", s!"deadline {← IC0.msgDeadline}", s!"time {← IC0.time}",
    s!"balance {← IC0.canisterCycleBalance}", s!"liquid {← IC0.canisterLiquidCycleBalance}",
    s!"counter {decide ((← IC0.performanceCounter 0) > 0)}"]
  reply ("\n".intercalate lines)
@[export canister_query__facts] def factsInQuery : IO Unit := facts
@[export canister_update__facts_in_update] def factsInUpdate : IO Unit := facts

@[export canister_update__root_key] def getRootKey : IO Unit := do reply (hexDigits (← IC0.rootKey))
@[export canister_update__certify] def certify : IO Unit := do IC0.certifiedDataSet (← IC0.msgArgData); reply ""
def certificate : IO Unit := do
  if ← IC0.dataCertificatePresent then reply (hexDigits (← IC0.dataCertificate)) else reply "none"
@[export canister_query__certificate] def certificateInQuery : IO Unit := certificate
@[export canister_update__certificate_in_update] def certificateInUpdate : IO Unit := certificate
/-- Sets the timer to so many seconds from now, and answers with the setting that this replaces. -/
@[export canister_update__set_timer] def setTimer : IO Unit := do
  reply (toString (← IC0.globalTimerSet ((← IC0.time) + (← argument).toNat!.toUInt64 * 1000000000)))

@[export canister_update__burn] def burn : IO Unit := do reply (toString (← IC0.cyclesBurn 0 (← argument).toNat!.toUInt64))
/-- Takes so many cycles of those that came with the call. -/
@[export canister_update__accept] def accept : IO Unit := do
  let available ← IC0.msgCyclesAvailable
  let accepted ← IC0.msgCyclesAccept 0 (← argument).toNat!.toUInt64
  reply s!"accepted {accepted} of {available}, left {← IC0.msgCyclesAvailable}"

@[export canister_query__costs] def costs : IO Unit := do
  let show' (cost : Except UInt32 Nat) := match cost with | .ok n => s!"{decide (n > 0)}" | .error code => s!"error-{code}"
  let smaller ← IC0.costCall 4 100
  reply (" ".intercalate [toString (smaller > 0 && (← IC0.costCall 4 100000) > smaller), show' (.ok (← IC0.costCreateCanister)),
    show' (← IC0.costSignWithEcdsa "no such key" 0), show' (← IC0.costSignWithEcdsa "key_1" 77),
    show' (← IC0.costSignWithSchnorr "no such key" 1), show' (← IC0.costVetkdDeriveKey "no such key" 0)])
/-- The cost of an HTTP request with the parameters in the argument, which are Candid. -/
@[export canister_query__http_cost] def httpCost : IO Unit := do reply (toString (← IC0.costHttpRequest (← IC0.msgArgData)))

@[export canister_query__environment] def environment : IO Unit := do
  let mut lines := #[]
  for i in [0:(← IC0.envVarCount).toNat] do
    let name ← IC0.envVarName i.toUInt32
    lines := lines.push s!"{name}={← IC0.envVarValue name}"
  reply (";".intercalate (lines.qsort (· < ·)).toList ++ s!" {← IC0.envVarNameExists "GREETING"} {← IC0.envVarNameExists "NONE"} "
    ++ s!"{← IO.getEnv "GREETING"} {← IO.getEnv "NONE"}")

/-! ## Stable memory -/

/-- Grows it by a page and moves bytes across the page's border, from the middle of an array. -/
@[export canister_update__stable] def stable : IO Unit := do
  let before ← IC0.stableGrow 1
  let border := (before + 1) * 65536 - 3
  let failed ← IC0.stableGrow 0xffffffffffff
  discard <| IC0.stableGrow 1
  IC0.stableWrite border (ByteArray.mk #[0, 1, 2, 3, 4, 5, 6, 7]) 1 6
  reply s!"{(← IC0.stableRead (border - 1) 8).toList} {(← IC0.stableSize) - before} {failed == 0xffffffffffffffff}"

/-! ## Calls -/

/-- `<canister, in hexadecimal> <method> <cycles, or all> <seconds> <argument>`: calls it and answers
with what the callbacks are told. `seconds`, unless it is 0, makes the call a best-effort one. -/
@[export canister_update__call] def call : IO Unit := do
  let canister :: method :: cycles :: seconds :: rest := (← argument).splitOn " " | throw (IO.userError "too few words")
  let data := " ".intercalate rest
  IC0.callNew (fromHex canister) method
    (onReply := do
      event "on_reply"
      if data == "fail in the callback" then throw (IO.userError "the callback fails")
      reply s!"reply [{String.fromUTF8! (← IC0.msgArgData)}] refunded {← IC0.msgCyclesRefunded}")
    (onReject := do reply s!"reject {← IC0.msgRejectCode} [{← IC0.msgRejectMsg}] refunded {← IC0.msgCyclesRefunded}")
    (onCleanup := event "on_cleanup")
  IC0.callDataAppend data.toUTF8
  if seconds != "0" then IC0.callWithBestEffortResponse seconds.toNat!.toUInt32
  if cycles != "0" then
    let amount ← if cycles == "all" then IC0.canisterLiquidCycleBalance else pure cycles.toNat!
    IC0.callCyclesAdd 0 amount.toUInt64
  let code ← IC0.callPerform
  if code != 0 then reply s!"not made: {code}"

@[export canister_update__reject] def reject : IO Unit := do IC0.msgReject (← argument)
@[export canister_update__call_oneway] def callOneway : IO Unit := do
  IC0.callNewOneway (← IC0.canisterSelf) "note"
  IC0.callDataAppend "one way".toUTF8
  reply (toString (← IC0.callPerform))
/-- Many calls at a time, whose answers come in some order: each callback has its own call's data. -/
@[export canister_update__many_calls] def manyCalls : IO Unit := do
  let count := (← argument).toNat!
  let results ← IO.mkRef (#[] : Array Nat)
  for i in [0:count] do
    IC0.callNew (← IC0.canisterSelf) "echo"
      (onReply := do
        results.modify (·.push (i * 1000 + (String.fromUTF8! (← IC0.msgArgData)).toNat!))
        if (← results.get).size == count then reply (toString ((← results.get).qsort (· < ·)).toList))
      (onReject := do throw (IO.userError (← IC0.msgRejectMsg)))
      (onCleanup := pure ())
    IC0.callDataAppend (toString i).toUTF8
    discard IC0.callPerform
@[export canister_composite_query__compose] def compose : IO Unit := do
  IC0.callNew (← IC0.canisterSelf) "echo" (do reply s!"composed {String.fromUTF8! (← IC0.msgArgData)}") (do reply (← IC0.msgRejectMsg)) (pure ())
  IC0.callDataAppend (← IC0.msgArgData)
  discard IC0.callPerform

/-- `hold` answers when `release` has been called; until then it calls itself. -/
initialize released : IO.Ref Bool ← IO.mkRef false
partial def answerWhenReleased : IO Unit := do
  if ← released.get then reply "released" else
    IC0.callNew (← IC0.canisterSelf) "echo" answerWhenReleased (do reply (← IC0.msgRejectMsg)) (pure ())
    discard IC0.callPerform
@[export canister_update__hold] def hold : IO Unit := do released.set false; answerWhenReleased
@[export canister_update__release] def release : IO Unit := do released.set true; reply ""

/-! ## The runtime -/

def depth : Nat → Nat
  | 0 => 0
  | n + 1 => depth n + 1

/-- Each way to fail. The event before it is undone with the rest of the message. -/
@[export canister_update__fail] def fail : IO Unit := do
  event "a message that fails"
  IO.print "said before; "
  match ← argument with
  | "trap" => IC0.trap "a trap"
  | "error" => throw (IO.userError "an error")
  | "panic" => reply (panic! "a panic")
  | "index" => reply (toString (#[1, 2, 3].toList.toArray[(← argument).length]! : Nat))
  | "exit" => IO.Process.exit 3
  | "recursion" => reply (toString (depth 1000000000))
  | "memory" => reply (toString (ByteArray.emptyWithCapacity (31 * 1024 ^ 3)).size)
  | "wait" => let promise : IO.Promise Nat ← IO.Promise.new; reply (toString (← IO.wait promise.result?)); promise.resolve 1
  | "sleep" => IO.sleep 1; reply "slept"
  | "stable read" => reply (toString (← IC0.stableRead 0xffffffffff 1).size)
  | "stable write" => IC0.stableWrite 0 (ByteArray.mk #[1]) 1 1; reply "written"
  | other => throw (IO.userError s!"unknown: {other}")

/-- What only a computer with files, processes and chance could do is an error that a program can catch. -/
@[export canister_query__unavailable] def unavailable : IO Unit := do
  let actions : List (String × IO Unit) := [("read", discard <| IO.FS.readFile "file"), ("write", IO.FS.writeFile "file" ""), ("directory", IO.FS.createDir "directory"),
    ("random", discard <| IO.getRandomBytes 4), ("process", discard <| IO.Process.output { cmd := "true" }),
    ("timer", Async.block (Std.Async.sleep 1))]
  let messages ← actions.mapM fun (name, action) => do try action; return s!"{name}: no error" catch e => return s!"{name}: {e}"
  reply ("\n".intercalate messages)

/-- Tasks: some that are waited for, and one that nobody waits for, which runs before the entry point ends. -/
@[export canister_update__tasks] def tasks : IO Unit := do
  let summands ← (List.range 10).mapM fun i => IO.asTask (pure (i + 1))
  let mut total := 0
  for task in summands do total := total + (← IO.ofExcept (← IO.wait task))
  let mutex ← Std.Mutex.new (0 : Nat)
  let additions ← (List.range 8).mapM fun i => (IO.asTask (mutex.atomically (modify (· + i))) : IO _)
  for task in additions do discard <| IO.wait task
  let promise : IO.Promise Nat ← IO.Promise.new
  discard <| IO.asTask (promise.resolve 7)
  let awaited ← (Async.block (do return (← await (← async (pure 40))) + 2) : IO Nat)
  discard <| IO.asTask (event "task")
  reply s!"{total} {← mutex.atomically get} {← IO.wait promise.result?} {awaited} {(← events.get).contains "task"}"

@[export canister_update__print] def print : IO Unit := do
  IO.print "one "; IO.println "line"; IO.eprintln "an error's line"; IO.println ""
  IO.print "two\nlines\n"
  IC0.debugPrint "straight"
  IO.print "without an end"
  reply ""
/-- One line of so many characters: more than the host keeps of a line goes out in pieces. -/
@[export canister_update__print_long] def printLong : IO Unit := do
  IO.println (String.ofList (List.replicate (← argument).toNat! 'x')); reply ""
/-- Reads so many bytes from the start of stable memory. -/
@[export canister_update__read_stable] def readStable : IO Unit := do
  reply (toString (← IC0.stableRead 0 (← argument).toNat!.toUInt64).size)
/-- Makes an array with room for so many GiB, and uses none of it. -/
@[export canister_update__reserve] def reserve : IO Unit := do
  reply (toString (ByteArray.emptyWithCapacity ((← argument).toNat! * 1024 ^ 3)).size)
/-- Keeps so many more blocks of 512 KiB in use. The answer tells how many there are, and whether
all of them have their contents. -/
initialize blocks : IO.Ref (Array ByteArray) ← IO.mkRef #[]
@[export canister_update__keep] def keep : IO Unit := do
  let block := (List.range 19).foldl (fun half _ => half ++ half) (ByteArray.mk #[7])
  for _ in [0:(← argument).toNat!] do blocks.modify fun kept => kept.push (block.set! (block.size - 1) kept.size.toUInt8)
  let kept ← blocks.get
  let whole := (List.range kept.size).all fun i => kept[i]![0]! == 7 && kept[i]![block.size - 1]! == i.toUInt8
  reply s!"{kept.size} {whole}"
@[export canister_query__last_block] def lastBlock : IO Unit := do IC0.msgReplyDataAppend (← blocks.get).back!; IC0.msgReply

@[export canister_query__clocks] def clocks : IO Unit := do
  let time ← IC0.time
  reply s!"{(← IO.monoNanosNow) == time.toNat} {(← IO.monoMsNow) == time.toNat / 1000000} {← Std.Time.DateTime.now}"

/-! ## Computations, which give what they give on native Lean -/

def report : IO String := do
  let mut lines : Array String := #[]
  let big := 3 ^ 401 + 1
  lines := lines.push s!"naturals {2 ^ 521 - 1} {big / 7 ^ 90} {big % 10 ^ 40} {Nat.gcd (2 ^ 200) (6 ^ 90)} {(2 ^ 300 : Nat).log2} {big >>> 500} {big &&& (2 ^ 80 - 1)}"
  lines := lines.push s!"integers {(-7 : Int) / 2} {(-7 : Int) % 2} {Int.tdiv (-7) 2} {Int.fmod (-7) 2} {(-(2 ^ 70) : Int) + 1} {(12 : Int) - 2 ^ 65}"
  lines := lines.push s!"machine {(250 : UInt8) + 10} {(0 : UInt64) - 1} {(1 : UInt32) <<< 31} {(-1 : Int8)} {System.Platform.numBits} {USize.size}"
  lines := lines.push s!"floats {0.1 + 0.2} {Float.sin 1.0} {Float.exp 10.5} {Float.sqrt 2.0} {1.0 / 0.0} {0.0 / 0.0} {1e300 * 1e10} {Float.ofScientific 12345 true 7} {(2.5 : Float).round} {(1e20 : Float).toUInt64} {(0.1 : Float).toBits}"
  let text := "Grüße, 世界 😀"
  lines := lines.push s!"text {text.length} {text.utf8ByteSize} {text.toUpper} {text.splitOn " "} {String.ofList text.toList.reverse} {hash text} {repr "\t\"é\n"} {decide ("a" < "ä")} {String.fromUTF8? ⟨#[0xff]⟩}"
  let mut words : Std.HashMap String Nat := {}
  for word in "a man a plan a canal panama a".splitOn " " do words := words.insert word (words.getD word 0 + 1)
  lines := lines.push s!"map {words.toList} {words.size} {words["a"]?} {words["b"]?}"
  let numbers := (Array.range 200).map fun i => (i * 7919) % 211
  lines := lines.push s!"arrays {numbers.qsort (· < ·) |>.toList.take 12} {numbers.foldl (· + ·) 0} {(numbers.map (·.toUInt8.toNat)).foldl Nat.xor 0}"
  lines := lines.push s!"recursion {depth 10000} {(List.range 1000).foldr (· + ·) 0}"
  let caught ← try throw (IO.userError "thrown"); pure "" catch e => pure (toString e)
  lines := lines.push s!"errors {caught} {(IO.Error.noFileOrDirectory "f" 2 "none" : IO.Error)}"
  return "\n".intercalate lines.toList
@[export canister_query__report] def getReport : IO Unit := do reply (← report)
/-- The instructions that it took to start, up to `main`; those of an empty message; those of one with the report. -/
initialize started : IO.Ref UInt64 ← IO.mkRef 0
@[export canister_query__instructions] def instructions : IO Unit := do
  let empty ← IC0.performanceCounter 0
  discard report
  reply s!"{← started.get} {empty} {← IC0.performanceCounter 0}"

@[export lasm_ic_metadata] def metadata : BaseIO (Array (String × ByteArray)) :=
  return #[("icp:public candid:service", "service : { events: () -> () query }\n".toUTF8), ("icp:private bytes", ⟨#[0, 255]⟩)]

def main : List String → IO Unit
  | ["report"] => do IO.println (← report)
  | ["time"] => do IO.println (← IC0.time)
  | _ => do started.set (← IC0.performanceCounter 0); event "main"
