import Lean
import Leanfran.Names
import Leanfran.Marshal.Signature
import LeanVerilog.Netlist

/-! The hardware types of Lean definitions and their ports. -/

open Lean Meta

namespace LeanVerilog

inductive HwType where
  | bits (width : Nat)
  | fin (bound : Nat)
  /-- Constructors without fields. -/
  | enum (count : Nat)
  /-- One constructor, with the suffixes of the ports of its fields. -/
  | struct (fields : Array (String × HwType))
  /-- Several constructors: the suffix of the tag port, and the fields of each constructor. -/
  | sum (tag : String) (ctors : Array (Array (String × HwType)))
  deriving Inhabited, Repr

def enumWidth (count : Nat) : Nat := Build.bitsFor (count - 1)

/-- The ports of a type: the suffixes of their names and their widths. A type without bits has no port. -/
partial def HwType.leaves : HwType → Array (String × Nat)
  | .bits width => leaf width
  | .fin count | .enum count => leaf (enumWidth count)
  | .struct fields => nested fields
  | .sum tag ctors => #[(tag, enumWidth ctors.size)] ++ ctors.flatMap nested
where
  leaf (width : Nat) := if width == 0 then #[] else #[("", width)]
  nested (fields : Array (String × HwType)) := fields.flatMap fun (name, type) =>
    type.leaves.map fun (suffix, width) => (name ++ suffix, width)

/-- IEEE 1364-2001 keywords, and those of IEEE 1800-2017 that tools reserve in Verilog files. -/
def keywords : Std.HashSet String := .ofList <| "always and assign automatic begin buf bufif0 bufif1 case casex
  casez cell cmos config deassign default defparam design disable edge else end endcase endconfig endfunction
  endgenerate endmodule endprimitive endspecify endtable endtask event for force forever fork function generate
  genvar highz0 highz1 if ifnone incdir include initial inout input instance integer join large liblist library
  localparam macromodule medium module nand negedge nmos nor noshowcancelled not notif0 notif1 or output
  parameter pmos posedge primitive pull0 pull1 pulldown pullup pulsestyle_ondetect pulsestyle_onevent rcmos real
  realtime reg release repeat rnmos rpmos rtran rtranif0 rtranif1 scalared showcancelled signed small specify
  specparam strong0 strong1 supply0 supply1 table task time tran tranif0 tranif1 tri tri0 tri1 triand trior
  trireg unsigned use uwire vectored wait wand weak0 weak1 while wire wor xnor xor accept_on alias always_comb
  always_ff always_latch assert assume before bind bins binsof bit break byte chandle checker class clocking
  const constraint context continue cover covergroup coverpoint cross dist do endchecker endclass endclocking
  endgroup endinterface endpackage endprogram endproperty endsequence enum eventually expect export extends
  extern final first_match foreach forkjoin global iff ignore_bins illegal_bins implements implies import inside
  int interconnect interface intersect join_any join_none let local logic longint matches modport nettype new
  nexttime null package packed priority program property protected pure rand randc randcase randsequence ref
  reject_on restrict return s_always s_eventually s_nexttime s_until s_until_with sequence shortint shortreal
  soft solve static string strong struct super sync_accept_on sync_reject_on tagged this throughout timeprecision
  timeunit type typedef union unique unique0 until until_with untyped var virtual void wait_order weak wildcard
  with within".split Char.isWhitespace |>.toList.map (fun word => word.toString) |>.filter (fun word => !word.isEmpty)

/-- A Lean name in the characters of a Verilog identifier. -/
def identifier (text : String) : String :=
  let name := Leanfran.sanitize text
  if name.isEmpty || name.front.isDigit then "_" ++ name else name

private def arbitrary (name : Name) : MetaM α :=
  throwError "`{name}` has arbitrary precision; use a fixed-width type such as `UInt32` or `BitVec n`"

private def unsupported (type : Expr) (reason : String) : MetaM α :=
  throwError "the type `{type}` is not synthesizable: {reason}"

/-- Charge at least one slot per element, even for nested vectors without bits. -/
private partial def expansionSize : HwType → Nat
  | .struct fields => max 1 (size fields)
  | .sum _ ctors => ctors.foldl (fun n fields => n + size fields) 1
  | _ => 1
where
  size (fields : Array (String × HwType)) := fields.foldl (fun n field => n + expansionSize field.2) 0

private def constantSize (width : Expr) (what : MessageData) : MetaM Nat := do
  let n? ← (evalNat (← instantiateMVars width)).run
  let some n := n? <|> (← whnfD width).rawNatLit? | throwError "{what} is not constant"
  return n

private def bitVecWidth (width : Expr) : MetaM Nat := do
  let n ← constantSize width m!"the width of `BitVec {width}`"
  if n > maxWidth then throwError "`BitVec {n}` has more than {maxWidth} bits"
  return n

/-- The hardware type of a Lean type, or an error that says why it has none. -/
partial def describe (type : Expr) : MetaM HwType := do
  let type ← whnfD type
  if type.isForall then unsupported type "functions are closures at run time"
  let some name := type.getAppFn.constName? | unsupported type "it is not a concrete type"
  let args := type.getAppArgs
  match name with
  | ``Bool => return .bits 1
  | ``UInt8 | ``Int8 => return .bits 8
  | ``UInt16 | ``Int16 => return .bits 16
  | ``UInt32 | ``Int32 => return .bits 32
  | ``UInt64 | ``Int64 => return .bits 64
  | ``USize | ``ISize => unsupported type "its width depends on the platform"
  | ``BitVec => return .bits (← bitVecWidth args[0]!)
  | ``Fin =>
    let n ← constantSize args[0]! "the bound of Fin"
    if n == 0 || n > 2 ^ maxWidth then unsupported type s!"Fin needs a bound from 1 to 2^{maxWidth}"
    return .fin n
  | ``Vector =>
    let n ← constantSize args[1]! "the length of Vector"
    let elem ← describe args[0]!
    if n * expansionSize elem > maxNodes then unsupported type s!"Vector exceeds {maxNodes} ports or elements"
    return .struct ((Array.range n).map fun i => (s!"_{i}", elem))
  | ``Nat | ``Int => arbitrary name
  | ``Float | ``Float32 => unsupported type "floating point has no hardware translation"
  | ``String | ``Char | ``Substring.Raw => unsupported type "text has no hardware translation"
  | ``Array | ``List | ``ByteArray | ``FloatArray => unsupported type "its length is dynamic"
  | ``EST.Out | ``ST.Out => unsupported type "`IO` has side effects"
  | _ => pure ()
  let some (.inductInfo info) := (← getEnv).find? name | unsupported type "it is not an inductive type"
  if info.isRec || info.isNested then unsupported type "it is recursive and needs heap allocation"
  if info.numIndices != 0 then unsupported type "it is an indexed family"
  let ctors ← info.ctors.mapM getConstInfoCtor
  if ctors.isEmpty then unsupported type "it has no values"
  if ctors.all fun ctor => ctor.numFields == 0 then return .enum ctors.length
  let us := type.getAppFn.constLevels!
  let fieldsOf (ctor : ConstructorVal) : MetaM (Array (String × HwType)) := do
    let ctorType ← instantiateForall (ctor.type.instantiateLevelParams info.levelParams us)
      (args.extract 0 info.numParams)
    forallBoundedTelescope ctorType ctor.numFields fun fields _ => fields.zipIdx.mapM fun (field, i) => do
      let decl ← field.fvarId!.getDecl
      if ← isProp decl.type then unsupported type s!"the field `{decl.userName}` is a proof about its values"
      if decl.type.hasFVar then unsupported type s!"the type of the field `{decl.userName}` depends on another field"
      -- A field without a name has its number.
      let label := if decl.userName.hasMacroScopes then toString i
        else Leanfran.sanitize (Leanfran.componentString decl.userName)
      return ("_" ++ label, ← describe decl.type)
  match name, ctors with
  | ``Option, _ => return .sum "_valid" #[#[], #[("_payload", ← describe args[0]!)]]
  | _, [ctor] => return .struct (← fieldsOf ctor)
  | _, _ => return .sum "_tag" (← ctors.toArray.mapM fun ctor => do
      let label := "_" ++ Leanfran.sanitize (Leanfran.componentString ctor.name)
      return (← fieldsOf ctor).map fun (field, type) => (label ++ field, type))

structure Signature where
  params : Array (String × HwType)
  result : HwType
  deriving Inhabited

def signature (name : Name) : MetaM Signature := do
  let some info := (← getEnv).find? name | throwError "unknown definition"
  let (arity, effect) ← forallTelescopeReducing info.type fun xs result => do
    return (xs.size, (← whnfR result).getAppFn.constName?)
  if effect == some ``EST.Out || effect == some ``ST.Out then throwError "`IO` has side effects"
  let names : Leanfran.Marshal.ParamNames := {ident := identifier, separator := "_"}
  let (params, result, _) ← Leanfran.Marshal.valueSignature name arity names describe
  let params := params.filterMap fun | .value name type => some (name, type) | .world => none
  return {params, result}

/-- Check that `name` is a step function `σ → ι → σ × ο` and `init` is a state. -/
def checkStep (name init : Name) : MetaM Unit := do
  let some info := (← getEnv).find? name | throwError "unknown definition"
  let some initInfo := (← getEnv).find? init | throwError "unknown initial state `{init}`"
  let expected := "a sequential module needs a function `σ → ι → σ × ο`"
  forallBoundedTelescope info.type (some 2) fun xs result => do
    let #[state, _] := xs | throwError "{expected}"
    let result ← whnfD result
    unless result.isAppOfArity ``Prod 2 do throwError "{expected}"
    let state ← inferType state
    unless ← isDefEq state result.appFn!.appArg! do
      throwError "{expected}, but the first component of the result is not the state type"
    unless initInfo.levelParams.isEmpty && (← isDefEq state initInfo.type) do
      throwError "the initial state `{init}` has the type `{initInfo.type}`, not the state type `{state}`"

end LeanVerilog
