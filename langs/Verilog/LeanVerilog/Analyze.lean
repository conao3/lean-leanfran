import Lean
import Leanfran.Names
import Leanfran.Marshal.Signature
import LeanVerilog.Circuit

/-! The hardware types of Lean definitions and their ports. -/

open Lean Meta

namespace LeanVerilog

/-- Where the runtime object of a constructor keeps a field. -/
inductive Slot where
  | object (index : Nat)
  | scalar (offset : Nat)
  /-- The structure has one relevant field and is represented by it. -/
  | whole
  deriving BEq, Inhabited, Repr

inductive HwType where
  | bits (width : Nat)
  | enum (count : Nat)
  | option (payload : HwType)
  | struct (fields : Array (String × HwType × Slot))
  deriving Inhabited, Repr

def enumWidth (count : Nat) : Nat := Build.bitsFor (count - 1)

/-- The bits of the ports of a type, with the suffixes of their names. -/
partial def HwType.leaves : HwType → Array (String × Nat)
  | .bits width => leaf width
  | .enum count => leaf (enumWidth count)
  | .option payload => #[("_valid", 1)] ++ payload.leaves.map fun (s, w) => ("_payload" ++ s, w)
  | .struct fields => fields.flatMap fun (name, type, _) =>
    type.leaves.map fun (s, w) => ("_" ++ name ++ s, w)
where
  leaf (width : Nat) := if width == 0 then #[] else #[("", width)]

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
  with within".split Char.isWhitespace |>.toList.map (·.toString) |>.filter (!·.isEmpty)

/-- A Verilog identifier for a Lean name; it is not a keyword. -/
def identifier (text : String) : String :=
  let name := Leanfran.sanitize text
  let name := if name.isEmpty || name.front.isDigit then "_" ++ name else name
  if keywords.contains name then name ++ "_" else name

private def arbitrary (name : Name) : MetaM α :=
  throwError "`{name}` has arbitrary precision; use a fixed-width type such as `UInt32` or `BitVec n`"

private def unsupported (type : Expr) (reason : String) : MetaM α :=
  throwError "the type `{type}` is not synthesizable: {reason}"

private def bitVecWidth (width : Expr) : MetaM Nat := do
  let n? ← (evalNat (← instantiateMVars width)).run
  let some n := n? <|> (← whnfD width).rawNatLit? | throwError "the width of `BitVec {width}` is not constant"
  if n > maxWidth then throwError "`BitVec {n}` has more than {maxWidth} bits"
  return n

private def slotOf : Compiler.LCNF.CtorLayout → Nat → Option Slot
  | layout, i => match layout.fieldInfo[i]? with
    | some (.object index _) => some (.object index)
    | some (.scalar _ offset _) => some (.scalar offset)
    | _ => none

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
  | ``Option => return .option (← describe args[0]!)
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
  if ctors.length ≥ 1 && ctors.all (·.numFields == 0) then return .enum ctors.length
  let [ctor] := ctors | unsupported type "only enumerations and `Option` may have several constructors"
  let layout ← Compiler.LCNF.getCtorLayout ctor.name
  let trivial? ← Compiler.LCNF.hasTrivialImpureStructure? name
  let us := type.getAppFn.constLevels!
  let ctorType ← instantiateForall (ctor.type.instantiateLevelParams info.levelParams us) (args.extract 0 info.numParams)
  forallBoundedTelescope ctorType ctor.numFields fun fields _ => do
    for field in fields do
      let decl ← field.fvarId!.getDecl
      if ← isProp decl.type then unsupported type s!"the field `{decl.userName}` is a proof about its values"
    let mut out := #[]
    for h : i in [0:fields.size] do
      let decl ← fields[i].fvarId!.getDecl
      if decl.type.hasFVar then unsupported type s!"the type of the field `{decl.userName}` depends on another field"
      let fieldType ← describe decl.type
      let some slot := if trivial?.isSome then some .whole else slotOf layout i
        | unsupported type s!"the field `{decl.userName}` has no run-time value"
      out := out.push (Leanfran.sanitize (Leanfran.componentString decl.userName.eraseMacroScopes), fieldType, slot)
    return .struct out

structure Signature where
  params : Array (String × HwType)
  result : HwType
  deriving Inhabited

def signature (name : Name) (arity : Nat) : MetaM Signature := do
  if let some type := (← getEnv).find? name |>.map (·.type) then
    let effect ← forallTelescopeReducing type fun _ result => do
      return (← whnfR result).getAppFn.constName?
    if effect == some ``EST.Out || effect == some ``ST.Out then throwError "`IO` has side effects"
  let names : Leanfran.Marshal.ParamNames := {ident := identifier, separator := "_"}
  let (params, result, _) ← Leanfran.Marshal.valueSignature name arity names describe
  let params := params.filterMap fun | .value name type => some (name, type) | .world => none
  return {params, result}

/-- The next state and the output of a function `σ → ι → σ × ο`. -/
def stepTypes (name : Name) : MetaM Unit := do
  let some info := (← getEnv).find? name | throwError "unknown constant {name}"
  let expected := "a sequential module needs a function `σ → ι → σ × ο`"
  forallBoundedTelescope info.type (some 2) fun xs result => do
    let #[state, _] := xs | throwError "{expected}"
    let result ← whnfD result
    unless result.isAppOfArity ``Prod 2 do throwError "{expected}"
    unless ← isDefEq (← inferType state) result.appFn!.appArg! do
      throwError "{expected}, but the first component of the result is not the state type"

end LeanVerilog
