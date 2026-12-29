import LeanElixir.Marshal.Inspect

/-! The modules of the public types and functions. The description of a type for `Leanfran.RT.Codec` names other
    types by their modules, without struct literals, so that generated files compile in any order. -/

open Lean Lean.IR Leanfran.Marshal

namespace LeanElixir

private def docAttribute (attr : String) (doc? : Option String) (description : String) : String :=
  match doc? with
  | none => "  @" ++ attr ++ " \"" ++ description ++ "\"\n"
  | some doc =>
    let lines := doc.trimAscii.toString.splitOn "\n"
    "  @" ++ attr ++ " \"\"\"\n" ++ String.join (lines.map fun s => "  " ++ escape s ++ "\n") ++ "  \"\"\"\n"

private def list (xs : Array String) := "[" ++ joinArgs xs ++ "]"

private def tuple (xs : Array String) := "{" ++ joinArgs xs ++ "}"

private def optional (x? : Option Nat) : String := (x?.map toString).getD "nil"

private def limits (bounds : Array (String × Int)) : String :=
  list (bounds.map fun (key, limit) => tuple #[quoteElixir key, toString limit])

/-- The type in a specification. -/
private partial def Desc.spec : Desc → String
  | .nat => "non_neg_integer()"
  | .int => "integer()"
  | .fin 0 => "none()"
  | .fin n => s!"0..{n - 1}"
  | .uint w => s!"0..{2 ^ w - 1}"
  | .usize => (Desc.uint 64).spec
  | .sint w => s!"-{2 ^ (w - 1)}..{2 ^ (w - 1) - 1}"
  | .isize => (Desc.sint 64).spec
  | .bool => "boolean()"
  | .string | .char => "String.t()"
  | .float | .float32 => "float() | :infinity | :neg_infinity | :nan"
  | .unit => ":unit"
  | .bytes => "Leanfran.Bytes.t()"
  | .list a | .array a => s!"[{a.spec}]"
  | .option a => "{:some, " ++ a.spec ++ "} | :none"
  | .prod a b => tuple #[a.spec, b.spec]
  | .except e a => "{:ok, " ++ a.spec ++ "} | {:error, " ++ e.spec ++ "}"
  | .named pkg ident => s!"{pkg}.{ident}.t()"
  | .refined a .. => a.spec

private structure Context where
  pkg : String
  state : MarshalState
  ir : Emit.Output
  /-- The prefix of the modules of types: `Elixir.` where an alias could change them. -/
  root : String := ""

private def Context.function (c : Context) (n : Name) : String := s!"{c.pkg}.Internal.{c.ir.method n}"

private def Context.proof (c : Context) (i : Nat) (field? : Option String) : String :=
  let d := c.state.proofBodies[i]!
  let live := (d.params.zipIdx.filter (liveParam ·.1)).map fun (_, j) => toString j
  tuple #[(field?.map quoteElixir).getD "nil", quoteElixir d.invariant.prop,
    s!"&{c.function d.invariant.decider}/{live.size}", list live]

private partial def Context.desc (c : Context) : Desc → String
  | .nat => ":nat" | .int => ":int" | .bool => ":bool" | .string => ":string" | .char => ":char"
  | .float => ":float" | .float32 => ":float32" | .unit => ":unit" | .bytes => ":bytes"
  | .uint w => tuple #[":uint", toString w]
  | .sint w => tuple #[":sint", toString w]
  | .usize => tuple #[":uint", "64"]
  | .isize => tuple #[":sint", "64"]
  | .fin n => tuple #[":fin", toString n]
  | .list a => tuple #[":list", c.desc a]
  | .array a => tuple #[":array", c.desc a]
  | .option a => tuple #[":option", c.desc a]
  | .prod a b => tuple #[":prod", c.desc a, c.desc b]
  | .except e a => tuple #[":except", c.desc e, c.desc a]
  | .named pkg ident => tuple #[":named", s!"{c.root}{pkg}.{ident}"]
  | .refined a i bounds => tuple #[":refined", c.desc a, c.proof i none, limits bounds]

private def Context.variant (c : Context) (host : String) (v : Variant) : String :=
  let fields := v.fields.map fun f =>
    tuple #[s!":{f.ident}", quoteElixir f.path, c.desc f.desc, optional f.pos?, limits f.bounds]
  let proofs := v.proofs.filterMap fun p => p.id?.map (c.proof · (some p.invariant.field))
  tuple #[quoteElixir v.name, toString v.tag, host, toString v.size, optional v.trivial?, list fields, list proofs]

private def quoted (n : Name) : String := escape s!"`{n}`"

private def defModule (name doc body : String) (doc? : Option String := none) : String :=
  s!"defmodule {name} do\n" ++ docAttribute "moduledoc" doc? doc ++ body ++ "end\n\n"

private def structure_ (v : Variant) : String :=
  let keys := list (v.fields.map (s!":{·.ident}"))
  let types := joinArgs (v.fields.map fun f => s!"{f.ident}: {f.desc.spec}")
  s!"  @enforce_keys {keys}\n  defstruct {keys}\n\n  @type t :: %__MODULE__" ++ "{" ++ types ++ "}\n\n"

private def codec := "Leanfran.RT.Codec"

private def newFunction (type : String) (subtype : Bool) : String :=
  let (param, spec, fields) := if subtype then ("value", "term()", "%{value: value}") else ("fields", "keyword() | map()", "fields")
  "  @doc \"Builds a value. Raises `Leanfran.ValidationError` when Lean rejects it.\"\n" ++
  s!"  @spec new({spec}) :: t()\n  def new({param}), do: {codec}.new({type}, __MODULE__, {fields})\n\n"

/-- `module` is the module of a constructor, or `nil` for every value of the type. -/
private def valueFunctions (type module : String) : String :=
  "  @doc \"Checks a value against its Lean type.\"\n" ++
  "  @spec validate(term()) :: {:ok, t()} | {:error, Leanfran.ValidationError.t()}\n" ++
  s!"  def validate(value), do: {codec}.validate({type}, {module}, value)\n\n" ++
  "  @doc \"The JSON text of a value. Raises `Leanfran.ValidationError` for an invalid value.\"\n" ++
  "  @spec to_json(t()) :: String.t()\n" ++
  s!"  def to_json(value), do: {codec}.to_json({type}, {module}, value)\n"

private def readFunctions (type : String) : String :=
  "\n  @doc \"Reads JSON text.\"\n" ++
  "  @spec from_json(String.t()) :: {:ok, t()} | {:error, Leanfran.ValidationError.t()}\n" ++
  s!"  def from_json(text), do: {codec}.from_json({type}, text)\n\n" ++
  "  @doc \"Reads JSON text. Raises `Leanfran.ValidationError` for invalid text.\"\n" ++
  "  @spec from_json!(String.t()) :: t()\n" ++
  s!"  def from_json!(text), do: {codec}.from_json!({type}, text)\n\n" ++
  "  @doc \"The JSON Schema for `draft-2020-12`, `draft-07` or `openapi-3.0`.\"\n" ++
  "  @spec json_schema(String.t()) :: String.t()\n" ++
  s!"  def json_schema(target \\\\ \"draft-2020-12\"), do: Leanfran.JsonSchema.render({type}, target)\n\n"

private def Context.typeSource (c : Context) (t : TypeDef) : String :=
  let type := s!"{t.pkg}.{t.ident}"
  let host (v : Variant) := if v.fields.isEmpty then tuple #[":atom", s!":{v.ident}"]
    else tuple #[":struct", s!"{type}.{v.ident}"]
  let describe (kind : String) (variants : Array String) :=
    "  @doc false\n  def __leanfran__ do\n    {" ++ kind ++ ",\n     [\n" ++
      ",\n".intercalate (variants.toList.map ("       " ++ ·)) ++ "\n     ]}\n  end\n"
  let doc := s!"The Lean type {quoted t.lean}."
  match t.kind with
  | .record v => defModule type doc (doc? := t.doc?) <| structure_ v ++ newFunction type t.subtype ++ valueFunctions type "nil" ++
      readFunctions type ++ describe ":record" #[c.variant (tuple #[":struct", type]) v]
  | .enumeration vs | .sum vs =>
    let kind := if t.kind matches .enumeration _ then ":enum" else ":sum"
    let types := vs.toList.map fun v => if v.fields.isEmpty then s!":{v.ident}" else s!"{type}.{v.ident}.t()"
    let base := defModule type doc (doc? := t.doc?) <| s!"  @type t :: {" | ".intercalate types}\n\n" ++ valueFunctions type "nil" ++
      readFunctions type ++ describe kind (vs.map fun v => c.variant (host v) v)
    let modules := (vs.filter (!·.fields.isEmpty)).map fun v =>
      defModule s!"{type}.{v.ident}" s!"The constructor `{escape v.name}` of the Lean type {quoted t.lean}." <|
        structure_ v ++ newFunction type false ++ valueFunctions type "__MODULE__"
    base ++ String.join modules.toList

private def Context.functionSource (c : Context) (f : PublicFn) : String := Id.run do
  let mut params := #[]
  let mut specs := #[]
  let mut args := #[]
  let mut checks := ""
  for (arg, p) in f.sig.params.zip f.target.params do
    match arg with
    | .value name d =>
      params := params.push name
      specs := specs.push d.spec
      let value := s!"{codec}.encode({c.desc d}, {name}, [\"$.{name}\"])"
      -- An argument that the IR drops still has to be valid.
      if liveParam p then args := args.push value else checks := checks ++ s!"      _ = {value}\n"
    | .world => if liveParam p then args := args.push "0"
  let call := s!"{c.function f.target.name}({Emit.packedArgs args})"
  let value := if f.sig.io then s!"{codec}.unwrap({call}, &{c.function ``IO.Error.toString}/1)"
    -- A definition of the module can have the name of a function of `Kernel`.
    else if f.sig.est then s!":erlang.element(2, {call})" else call
  return docAttribute "doc" f.doc? s!"The Lean definition {quoted f.source}." ++
    s!"  @spec {f.ident}({joinArgs specs}) :: {f.sig.result.spec}\n  def {f.ident}({joinArgs params}) do\n" ++
    s!"    Leanfran.RT.scope(fn ->\n{checks}      {codec}.decode({c.desc f.sig.result}, {value})\n    end)\n  end\n"

/-- The parameters of values, with whether the function of the IR takes them. -/
private def PublicFn.values (f : PublicFn) : Array (Desc × Bool) :=
  (f.sig.params.zip f.target.params).filterMap fun (arg, p) =>
    match arg with
    | .value _ d => some (d, liveParam p)
    | .world => none

/-- `__leanfran_specs__/0`: the definitions for `Leanfran.Testing`, without replacements, which take and return
    the values of generated code. -/
def specsSource (pkg : String) (m : PublicModule) (ir : Emit.Output) : String :=
  let c : Context := {pkg, state := m.state, ir}
  let entries := (m.functions.filter (!·.sig.effectful)).toList.map fun f =>
    let values := f.values
    let function := s!"{pkg}.Internal.{ir.original f.target.name}"
    let function := if values.all (·.2) then s!"&{function}/{values.size}" else
      let params := values.mapIdx fun i (_, live) => if live then s!"x{i}" else "_"
      s!"fn {joinArgs params} -> {function}({joinArgs (params.filter (· != "_"))}) end"
    s!"      {quoteElixir (f.source.toString (escape := false))} =>\n        " ++
      tuple #[function, list (values.map (c.desc ·.1)), c.desc f.sig.result]
  "\n  @doc false\n  def __leanfran_specs__ do\n    %{\n" ++ ",\n".intercalate entries ++ "\n    }\n  end\n"

/-- The functions of the module `Internal` that call the functions of Elixir. -/
def bridgesSource (pkg : String) (m : PublicModule) (ir : Emit.Output) (bridges : Array (Emit.Bridge × PublicFn)) : String :=
  let c : Context := {pkg, state := m.state, ir, root := "Elixir."}
  String.join <| bridges.toList.map fun (b, f) =>
    let values := f.values
    let args := (values.mapIdx fun i (_, live) => if live then some s!"x{i}" else none)
    let live := args.filterMap id
    Emit.define (ir.method b.spec) live <|
      Emit.line 3 "RT.Bridge.call(" ++
      Emit.line 4 s!"Elixir.{b.module}," ++ Emit.line 4 s!":{b.function}," ++
      Emit.line 4 s!"{list (values.map (c.desc ·.1))}," ++ Emit.line 4 s!"{c.desc f.sig.result}," ++
      Emit.line 4 s!"{list (args.map (·.getD "0"))}," ++
      Emit.line 4 s!"fn -> {ir.original b.spec}({joinArgs live}) end" ++ Emit.line 3 ")"

/-- The modules of the types and the module with the public functions, which ends with `extra`. -/
def publicSource (pkg : String) (mod : Name) (m : PublicModule) (ir : Emit.Output) (extra : String) : String :=
  let c : Context := {pkg, state := m.state, ir}
  let types := (m.state.types.filter (!·.external)).map c.typeSource
  let functions := "\n".intercalate (m.functions.map c.functionSource).toList
  String.join types.toList ++ (defModule pkg s!"The Lean module {quoted mod}." (functions ++ extra)).trimAsciiEnd.toString ++ "\n"

end LeanElixir
