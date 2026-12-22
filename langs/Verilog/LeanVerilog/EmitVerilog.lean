import Leanfran.Header
import LeanVerilog.Eval

/-! Verilog-2001 modules of Lean definitions. -/

open Lean

namespace LeanVerilog

structure Port where
  name : String
  output : Bool
  width : Nat
  deriving Inhabited

instance : ToJson Port where
  toJson p := Json.mkObj [("name", p.name), ("direction", if p.output then "output" else "input"), ("width", p.width)]

structure VerilogModule where
  lean : Name
  name : String
  sequential : Bool
  ports : Array Port
  source : String
  deriving Inhabited

instance : ToJson VerilogModule where
  toJson m := Json.mkObj [("lean", m.lean.toString), ("name", m.name),
    ("kind", if m.sequential then "sequential" else "combinational"), ("ports", toJson m.ports)]

namespace Emit

def range (width : Nat) : String := if width == 1 then "" else s!"[{width - 1}:0] "

def literal (width value : Nat) : String :=
  if width == 1 then s!"1'b{value}"
  else s!"{width}'h{String.ofList (Nat.toDigits 16 value)}"

/-- The nodes that `roots` depend on, in the order of their creation. -/
def reachable (circuit : Circuit) (roots : Array Node) : Array Node := Id.run do
  let mut seen : Std.HashSet Node := {}
  let mut stack := roots
  repeat
    let some n := stack.back? | break
    stack := stack.pop
    unless seen.contains n do
      seen := seen.insert n
      stack := stack ++ (circuit.op n).operands
  return seen.toArray.qsort (·.id < ·.id)

/-- Constants, ports and selected bits are operands; every other node is a wire. -/
partial def operand (circuit : Circuit) (wires : Std.HashMap Nat String) (n : Node) : String :=
  match circuit.op n with
  | .const v => literal n.width v
  | .input name => name
  | .slice a low =>
    let bits := if n.width == 1 then s!"{low}" else s!"{low + n.width - 1}:{low}"
    s!"{operand circuit wires a}[{bits}]"
  | _ => wires[n.id]!

/-- The operands of an expression have the width of the wire that it defines, so no width is implicit. -/
def expression (circuit : Circuit) (wires : Std.HashMap Nat String) (n : Node) : String :=
  let o := operand circuit wires
  match circuit.op n with
  | .add a b => s!"{o a} + {o b}"
  | .sub a b => s!"{o a} - {o b}"
  | .mul a b => s!"{o a} * {o b}"
  | .div a b => s!"({o b} == {literal b.width 0}) ? {literal n.width 0} : {o a} / {o b}"
  | .mod a b => s!"({o b} == {literal b.width 0}) ? {o a} : {o a} % {o b}"
  | .and a b => s!"{o a} & {o b}"
  | .or a b => s!"{o a} | {o b}"
  | .xor a b => s!"{o a} ^ {o b}"
  | .not a => s!"~{o a}"
  | .shl a s => s!"{o a} << {o s}"
  | .shr a s => s!"{o a} >> {o s}"
  | .sar a s => s!"$signed({o a}) >>> {o s}"
  | .eq a b => s!"{o a} == {o b}"
  | .ult a b => s!"{o a} < {o b}"
  | .slt a b => s!"$signed({o a}) < $signed({o b})"
  | .mux c a b => s!"{o c} ? {o a} : {o b}"
  | .concat h l => "{" ++ o h ++ ", " ++ o l ++ "}"
  | .replicate a => "{" ++ toString n.width ++ "{" ++ o a ++ "}}"
  | .const _ | .input _ | .slice .. => o n

/-- The declarations of the wires, and the text of each root. -/
def wires (circuit : Circuit) (used : Std.HashSet String) (roots : Array Node) : String × Array String := Id.run do
  let mut names := {}
  let mut out := ""
  let mut next := 1
  for n in reachable circuit roots do
    match circuit.op n with
    | .const _ | .input _ | .slice .. => continue
    | _ =>
      while used.contains s!"n{next}" do next := next + 1
      let name := s!"n{next}"
      next := next + 1
      out := out ++ s!"    wire {range n.width}{name} = {expression circuit names n};\n"
      names := names.insert n.id name
  return (out, roots.map (operand circuit names))

def ports (name : String) (type : HwType) (output := false) : Array Port :=
  type.leaves.map fun (suffix, width) => {name := name ++ suffix, output, width}

private def claim (used : Std.HashSet String) (ports : Array Port) : Except String (Std.HashSet String) :=
  ports.foldlM (init := used) fun used p =>
    if used.contains p.name then throw s!"two ports have the name `{p.name}`" else pure (used.insert p.name)

/-- The first of `name`, `name_2`, … whose ports are free. -/
private partial def free (used : Std.HashSet String) (name : String) (type : HwType) (k := 1) : String :=
  let candidate := if k == 1 then name else s!"{name}_{k}"
  if (ports candidate type).any (used.contains ·.name) then free used name type (k + 1) else candidate

def moduleText (lean : Name) (name : String) (ports : Array Port) (body : String) : String :=
  let port (p : Port) := s!"    {if p.output then "output" else "input"} wire {range p.width}{p.name}"
  s!"\n// Lean definition: {lean}\nmodule {name} (\n" ++ ",\n".intercalate (ports.toList.map port) ++ "\n);\n" ++
    body ++ "endmodule\n"

private def assignments (ports : Array Port) (texts : Array String) : String :=
  String.join ((ports.zip texts).toList.map fun (p, text) => s!"    assign {p.name} = {text};\n")

def combinational (env : Environment) (lean : Name) (name : String) (sig : Signature) :
    Except String VerilogModule := do
  let outputs := ports "out" sig.result true
  if outputs.isEmpty then throw "the result has no bits"
  let mut used ← claim {} outputs
  let mut inputs := #[]
  let mut params := #[]
  for (param, type) in sig.params do
    let param := free used param type
    params := params.push (param, type)
    inputs := inputs ++ ports param type
    used ← claim used (ports param type)
  let build : Build (Array Node) := do
    let args ← params.mapM fun (param, type) => Eval.input param type
    Eval.output sig.result (← Eval.call {env, self := lean} lean args)
  let (roots, circuit) ← build.run {}
  let (body, texts) := wires circuit used roots
  let ports := inputs ++ outputs
  return {lean, name, sequential := false, ports
          source := moduleText lean name ports (body ++ assignments outputs texts)}

/-- A synchronous module of a step function. While `rst_n` is low, a rising clock edge loads `init_state`;
    otherwise it stores the next state when `valid_in` is high. The output is that of the current state and input. -/
def sequential (env : Environment) (lean : Name) (name : String) (sig : Signature) :
    Except String VerilogModule := do
  let #[(_, stateType), (param, inputType)] := sig.params | throw "a sequential module needs two arguments"
  let .struct #[_, (_, outputType, _)] := sig.result | throw "a sequential module needs a pair as its result"
  let control := #["clk", "rst_n"].map fun name => ({name, output := false, width := 1} : Port)
  let initial := ports "init_state" stateType
  let valid : Port := {name := "valid_in", output := false, width := 1}
  let state := ports "state" stateType
  let outputs := ports "out" outputType true
  if state.isEmpty then throw "the state has no bits"
  if outputs.isEmpty then throw "the output has no bits"
  let used ← claim {} (control ++ initial ++ #[valid] ++ state ++ outputs)
  let param := free used param inputType
  let inputs := ports param inputType
  let used ← claim used inputs
  let build : Build (Array Node) := do
    let state ← Eval.input "state" stateType
    let result ← Eval.call {env, self := lean} lean #[state, ← Eval.input param inputType]
    Eval.output sig.result result
  let (roots, circuit) ← build.run {}
  let (body, texts) := wires circuit used roots
  let lines (indent : String) (values : Array String) := String.join <|
    (state.zip values).toList.map fun (p, value) => s!"{indent}{p.name} <= {value};\n"
  let registers := String.join (state.toList.map fun p => s!"    reg {range p.width}{p.name};\n")
  let update := "    always @(posedge clk) begin\n        if (!rst_n) begin\n" ++
    lines "            " (initial.map (·.name)) ++ "        end else if (valid_in) begin\n" ++
    lines "            " (texts.extract 0 state.size) ++ "        end\n    end\n"
  let ports := control ++ initial ++ #[valid] ++ inputs ++ outputs
  return {lean, name, sequential := true, ports
          source := moduleText lean name ports
            (registers ++ body ++ assignments outputs (texts.extract state.size texts.size) ++ update)}

end Emit

def moduleName (strip name : Name) : String :=
  identifier ("_".intercalate ((Leanfran.stripName strip name).components.map Leanfran.componentString))

/-- The Verilog module of a definition, or the reason why it has none. -/
def generateModule (strip lean : Name) (sequential : Bool) : CoreM (Except String VerilogModule) := do
  let env ← getEnv
  let some decl := IR.findEnvDecl env lean
    | return .error (if env.contains lean then "it has no compiled code" else "unknown definition")
  let types : MetaM Signature := do
    if sequential then stepTypes lean
    signature lean decl.params.size
  try
    let sig ← types.run'
    let emit := if sequential then Emit.sequential else Emit.combinational
    return emit env lean (moduleName strip lean) sig
  catch error => return .error (← error.toMessageData.toString)

end LeanVerilog
