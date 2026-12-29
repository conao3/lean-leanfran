import LeanRuby.Marshal.Inspect

open Lean Lean.IR

namespace LeanRuby

private def array (items : Array String) := "[" ++ joinArgs items ++ "]"

private def limits (bounds : Array (String × Int)) : String :=
  array (bounds.map fun (key, value) => s!"[{quoteRuby key}, {value}]")

private def mode (p : Param) : String :=
  if !liveParam p then ":erased" else if p.borrow && p.ty.isPossibleRef then ":borrow" else ":own"

private partial def descriptor : Desc → String
  | .nat => "[:nat]" | .int => "[:int]" | .bool => "[:bool]"
  | .string => "[:string]" | .char => "[:char]" | .float => "[:float]"
  | .float32 => "[:float32]" | .unit => "[:unit]" | .bytes => "[:bytes]"
  | .uint w => s!"[:uint, {w}]" | .sint w => s!"[:sint, {w}]"
  | .usize => "[:uint, 64]" | .isize => "[:sint, 64]"
  | .fin n => s!"[:fin, {n}]"
  | .list a => s!"[:list, {descriptor a}]"
  | .array a => s!"[:array, {descriptor a}]"
  | .option a => s!"[:option, {descriptor a}]"
  | .prod a b => s!"[:prod, {descriptor a}, {descriptor b}]"
  | .except e a => s!"[:except, {descriptor e}, {descriptor a}]"
  | .named pkg ident => "[:named, -> { ::" ++ pkg ++ "::" ++ ident ++ " }]"
  | .refined base id bounds => s!"[:refined, {descriptor base}, Internal::P{id}, {limits bounds}]"

private def variant (v : Variant) : String :=
  let fields := array (v.fields.map fun f =>
    s!"RT::Field.new(:{f.ident}, {quoteRuby f.path}, {descriptor f.desc}, :{f.slot}, {f.pos}, {limits f.bounds})")
  let proofs := array (v.proofs.filterMap fun p => p.id?.map fun i => s!"Internal::P{i}")
  let trivial := (v.trivial?.map toString).getD "nil"
  s!"RT::Variant.new({quoteRuby v.ident}, {v.tag}, {v.objCount}, {v.scalarSize}, {trivial}, {fields}, {proofs})"

private def docComment (env : Environment) (name : Name) : CoreM String := do
  let some doc ← Lean.findDocString? env name | return ""
  return String.join ((doc.trimAscii.toString.splitOn "\n").map fun line =>
    if line.isEmpty then "#\n" else "# " ++ line ++ "\n")

def publicSource (env : Environment) (m : PublicModule) (ir : Emit.Output) (hosts : Array PublicFn) : CoreM String := do
  let mut out := "RT = ::Leanfran::RT\n" ++ ir.source
  for ((spec, i, sym), f) in ir.bridges.zip hosts do
    let params := array ((f.sig.params.zip f.target.params).filterMap fun (arg, p) =>
      match arg with
      | .value _ d => if liveParam p then some s!"[{descriptor d}, {mode p}]" else none
      | .world => none)
    out := out ++ s!"  def self.bridge{i}(*raw)\n" ++
      s!"    RT.bridge({quoteRuby sym}, method(:{ir.original spec}), {params}, {descriptor f.sig.result}, raw)\n  end\n"
  out := out ++ ir.init
  for (d, i) in m.state.proofBodies.zipIdx do
    let inv := d.invariant
    let args := array (d.params.map mode)
    out := out ++ s!"Internal::P{i} = RT::Proof.new(Internal.method(:{ir.method inv.decider}), {args}, {quoteRuby inv.field}, {quoteRuby inv.prop})\n"
  for t in m.state.types do
    if t.external then continue
    let (kind, vs) := match t.kind with
      | .record v => ("record", #[v])
      | .enumeration vs => ("enum", vs)
      | .sum vs => ("sum", vs)
    out := out ++ (← docComment env t.lean) ++ s!"RT.define_type(self, :{t.ident}, :{kind}, {array (vs.map variant)})\n"
  for f in m.functions do
    let params := array ((f.sig.params.zip f.target.params).map fun (arg, p) =>
      match arg with
      | .world => s!"[nil, nil, {mode p}]"
      | .value name d => s!"[{quoteRuby name}, {descriptor d}, {mode p}]")
    let error := if f.sig.io then
        let borrow := (IR.findEnvDecl env ``IO.Error.toString).any fun d => d.params[0]!.borrow
        s!"[Internal.method(:{ir.method ``IO.Error.toString}), {borrow}]"
      else "nil"
    out := out ++ s!"RT.define_spec(self, {quoteRuby f.source.toString}, Internal.method(:{ir.original f.target.name}), {params}, {descriptor f.sig.result})\n"
    out := out ++ (← docComment env f.source) ++ s!"RT.define_function(self, :{f.ident}, Internal.method(:{ir.method f.target.name}), {params}, {descriptor f.sig.result}, {f.sig.est}, {error})\n"
  return out

end LeanRuby
