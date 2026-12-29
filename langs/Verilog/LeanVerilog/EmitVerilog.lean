import Leanfran.Header
import LeanVerilog.Eval

/-! Verilog-2001 modules of Lean definitions. -/

open Lean

namespace LeanVerilog

inductive PortKind where
  | input
  | output
  /-- An output that is a register. -/
  | register
  deriving BEq, Inhabited

structure Port where
  name : String
  kind : PortKind
  width : Nat
  deriving Inhabited

instance : ToJson Port where
  toJson p := Json.mkObj [("name", p.name), ("direction", if p.kind == .input then "input" else "output"),
    ("width", p.width)]

structure Statistics where
  nodes : Nat
  maxWidth : Nat
  stateBits : Nat
  dividers : Nat
  maxDividerWidth : Nat
  deriving Inhabited, ToJson

structure VerilogModule where
  lean : Name
  name : String
  sequential : Bool
  ports : Array Port
  stats : Statistics
  source : String
  deriving Inhabited

instance : ToJson VerilogModule where
  toJson m := Json.mkObj [("lean", m.lean.toString), ("name", m.name),
    ("kind", if m.sequential then "sequential" else "combinational"), ("ports", toJson m.ports),
    ("stats", toJson m.stats)]

namespace Emit

def range (width : Nat) : String := if width == 1 then "" else s!"[{width - 1}:0] "

def literal (width value : Nat) (signed := false) : String :=
  if signed && value ≤ 1 && width > 1 then s!"{width}'sd{value}"
  else if signed then s!"{width}'sh{String.ofList (Nat.toDigits 16 value)}"
  else if width == 1 then s!"1'b{value}"
  else s!"{width}'h{String.ofList (Nat.toDigits 16 value)}"

/-- The nodes that `roots` depend on, in the order of their creation. -/
def reachable (netlist : Netlist) (roots : Array Node) : Array Node := Id.run do
  let mut seen : Std.HashSet Node := {}
  let mut stack := roots
  repeat
    let some n := stack.back? | break
    stack := stack.pop
    unless seen.contains n do
      seen := seen.insert n
      stack := stack ++ (netlist.op n).operands
  return seen.toArray.qsort fun a b => a.id < b.id

/-- Constants and ports are operands; every other node is a wire. -/
def operand (netlist : Netlist) (wires : Std.HashMap Nat String) (n : Node) : String :=
  match netlist.op n with
  | .const v => literal n.width v n.signed
  | .input name => name
  | _ => wires[n.id]!

/-- One operation. Its operands have the width of the wire that it defines, so no width is implicit. The netlist
    guards the divisors, so no operator has an undefined result. -/
def expression (netlist : Netlist) (wires : Std.HashMap Nat String) (n : Node) : String :=
  let o := operand netlist wires
  match netlist.op n with
  | .add a b => s!"{o a} + {o b}"
  | .sub a b => s!"{o a} - {o b}"
  | .mul a b => s!"{o a} * {o b}"
  | .div a b | .sdiv a b => s!"{o a} / {o b}"
  | .mod a b | .srem a b => s!"{o a} % {o b}"
  | .and a b => s!"{o a} & {o b}"
  | .or a b => s!"{o a} | {o b}"
  | .xor a b => s!"{o a} ^ {o b}"
  | .not a => s!"~{o a}"
  | .shl a s => s!"{o a} << {o s}"
  | .shr a s => s!"{o a} >> {o s}"
  | .sar a s => s!"{o a} >>> {o s}"
  | .eq a b => s!"{o a} == {o b}"
  | .ult a b | .slt a b => s!"{o a} < {o b}"
  | .mux c a b => s!"{o c} ? {o a} : {o b}"
  | .slice a low => s!"{o a}[{if n.width == 1 then s!"{low}" else s!"{low + n.width - 1}:{low}"}]"
  | .concat h l => "{" ++ o h ++ ", " ++ o l ++ "}"
  | .replicate a => "{" ++ toString n.width ++ "{" ++ o a ++ "}}"
  | .asSigned a => s!"$signed({o a})"
  | .asUnsigned a => s!"$unsigned({o a})"
  | .const _ | .input _ => o n

/-- Emit wires and count each reachable node once, including shared subexpressions. -/
def wires (netlist : Netlist) (used : Std.HashSet String) (roots : Array Node) (stateBits := 0) :
    String × Array String × Statistics := Id.run do
  let mut names := {}
  let mut out := ""
  let mut next := 1
  let live := reachable netlist roots
  let mut widest := 0
  let mut dividers := 0
  let mut maxDividerWidth := 0
  for n in live do
    widest := max widest n.width
    if netlist.op n matches .div .. | .mod .. | .sdiv .. | .srem .. then
      dividers := dividers + 1
      maxDividerWidth := max maxDividerWidth n.width
    if netlist.op n matches .const _ | .input _ then continue
    while used.contains s!"n{next}" do next := next + 1
    let name := s!"n{next}"
    next := next + 1
    let sign := if n.signed then "signed " else ""
    out := out ++ s!"    wire {sign}{range n.width}{name} = {expression netlist names n};\n"
    names := names.insert n.id name
  return (out, roots.map (operand netlist names),
    {nodes := live.size, maxWidth := widest, stateBits, dividers, maxDividerWidth})

def ports (name : String) (type : HwType) (kind : PortKind := .input) : Array Port :=
  type.leaves.map fun (suffix, width) => {name := name ++ suffix, kind, width}

/-- Reserve the names of ports. -/
def claim (used : Std.HashSet String) (ports : Array Port) : Except String (Std.HashSet String) :=
  ports.foldlM (init := used) fun used p => do
    if keywords.contains p.name then throw s!"the port `{p.name}` is a reserved word of Verilog"
    if used.contains p.name then throw s!"two ports have the name `{p.name}`"
    return used.insert p.name

def moduleText (lean : Name) (name : String) (ports : Array Port) (body : String) : String :=
  let port (p : Port) :=
    let kind := match p.kind with
      | .input => "input wire"
      | .output => "output wire"
      | .register => "output reg"
    s!"    {kind} {range p.width}{p.name}"
  s!"\n// Lean definition: {lean}\nmodule {name} (\n" ++ ",\n".intercalate (ports.toList.map port) ++ "\n);\n" ++
    body ++ "endmodule\n"

def evaluate (ctx : Leanfran.Synth.Context) (allowDividers : Bool) (x : Eval α) : Except String (α × Netlist) := do
  let ((value, _), netlist) ← ((ReaderT.run x ctx).run {}).run {allowDividers}
  return (value, netlist)

def combinational (ctx : Leanfran.Synth.Context) (allowDividers : Bool) (lean : Name) (name : String) (sig : Signature) :
    Except String VerilogModule := do
  let inputs := sig.params.flatMap fun (param, type) => ports param type
  let outputs := ports "out" sig.result .output
  let all := inputs ++ outputs
  if all.size > maxNodes then throw s!"more than {maxNodes} ports"
  let used ← claim {} all
  if outputs.isEmpty then throw "the result has no bits, so the module has no output"
  let (roots, netlist) ← evaluate ctx allowDividers do
    Eval.output sig.result (← Eval.call lean (← sig.params.mapM fun (param, type) => Eval.input param type))
  let (body, texts, stats) := wires netlist used roots
  let assignments := (outputs.zip texts).map fun (p, text) => s!"    assign {p.name} = {text};\n"
  return {lean, name, stats, sequential := false, ports := all
          source := moduleText lean name all (body ++ String.join assignments.toList)}

/-- The nodes of a constant initial state. -/
private def initialState (type : HwType) (init : Name) : Eval (Array Nat) := do
  (← Eval.output type (← Eval.call init #[])).mapM fun n => do
    let some value ← Build.const? n | Eval.reject s!"the initial state `{init}` is not constant"
    return value

/-- The first of `state`, `state_2`, ... whose registers have free names. -/
private partial def registerName (used : Std.HashSet String) (type : HwType) (k := 1) : String :=
  let name := if k == 1 then "state" else s!"state_{k}"
  if (ports name type).any fun p => used.contains p.name then registerName used type (k + 1) else name

/-- A module of a step function with registered outputs. A rising edge of `clk` resets it while `rst_n` is low, and
    otherwise takes a step when `en` is high. -/
def sequential (ctx : Leanfran.Synth.Context) (allowDividers : Bool) (lean init : Name) (name : String) (sig : Signature) :
    Except String VerilogModule := do
  let #[(_, stateType), (param, inputType)] := sig.params | throw "a sequential module needs two arguments"
  let .struct #[_, (_, outputType)] := sig.result | throw "a sequential module needs a pair as its result"
  let control := #["clk", "rst_n", "en"].map fun name => ({name, kind := .input, width := 1} : Port)
  let valid : Port := {name := "valid_out", kind := .register, width := 1}
  let inputs := ports param inputType
  let outputs := ports "out" outputType .register
  let all := control ++ inputs ++ outputs ++ #[valid]
  if all.size > maxNodes then throw s!"more than {maxNodes} ports"
  let used ← claim {} all
  let stateName := registerName used stateType
  let state := ports stateName stateType .register
  let used ← claim used state
  let (initial, _) ← evaluate ctx allowDividers (initialState stateType init)
  let (roots, netlist) ← evaluate ctx allowDividers do
    Eval.output sig.result (← Eval.call lean #[← Eval.input stateName stateType, ← Eval.input param inputType])
  let stateBits := state.foldl (fun bits port => bits + port.width) 0
  let (body, texts, stats) := wires netlist used roots stateBits
  let assign (p : Port) (value : String) := s!"            {p.name} <= {value};\n"
  let zero (p : Port) := assign p (literal p.width 0)
  let lines (values : Array String) := String.join values.toList
  let registers := lines (state.map fun p => s!"    reg {range p.width}{p.name};\n")
  let update := "    always @(posedge clk) begin\n        if (!rst_n) begin\n" ++
    lines ((state.zip initial).map fun (p, value) => assign p (literal p.width value)) ++ lines (outputs.map zero) ++
    zero valid ++ "        end else if (en) begin\n" ++
    lines (((state ++ outputs).zip texts).map fun (p, text) => assign p text) ++ assign valid "1'b1" ++
    "        end else begin\n" ++ zero valid ++ "        end\n    end\n"
  return {lean, name, stats, sequential := true, ports := all
          source := moduleText lean name all (registers ++ body ++ update)}

end Emit

def moduleName (strip name : Name) : String :=
  identifier ("_".intercalate ((Leanfran.stripName strip name).components.map Leanfran.componentString))

/-- The Verilog module of a definition, or the reason why it has none. A definition with an initial state is a step
    function of a clocked module. -/
def generateModule (library : Leanfran.Synth.Library) (strip lean : Name) (init? : Option Name) (allowDividers : Bool) :
    CoreM (Except String VerilogModule) := do
  let env ← getEnv
  let name := moduleName strip lean
  let types : MetaM Signature := do
    if let some init := init? then checkStep lean init
    signature lean
  try
    let sig ← types.run'
    if keywords.contains name then return .error s!"the module name `{name}` is a reserved word of Verilog"
    let roots := #[lean] ++ init?.toArray
    for root in roots do
      if (← collectAxioms root).contains ``sorryAx then return .error s!"`{root}` depends on `sorry`"
    let ctx : Leanfran.Synth.Context := {env, library}
    let result := match init? with
      | some init => Emit.sequential ctx allowDividers lean init name sig
      | none => Emit.combinational ctx allowDividers lean name sig
    -- Keep the detailed evaluation errors, then check even arguments that were never forced.
    if result.isOk then
      for root in roots do
        (Leanfran.Synth.Audit.check library root).run'
    return result
  catch error => return .error (← error.toMessageData.toString)

end LeanVerilog
