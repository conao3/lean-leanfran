import LeanCSharp.Marshal.Inspect

open Lean Lean.IR Leanfran.Marshal

namespace LeanCSharp

private def docComment (doc? : Option String) : String :=
  match doc? with
  | none => ""
  | some doc =>
    let text := doc.trimAscii.toString.crlfToLf.replace "\r" "\n"
    let xml := ((text.replace "&" "&amp;").replace "<" "&lt;").replace ">" "&gt;"
    "/// <summary>" ++ xml.replace "\n" "\n/// " ++ "</summary>\n"

private def rt (name : String) := "global::Leanfran." ++ name

private def array (xs : Array String) := "[" ++ joinArgs xs ++ "]"

private def limits (xs : Array (String × Int)) :=
  String.join (xs.toList.map fun (k, v) => s!", ({quoteCSharp k}, \"{v}\")")

partial def Desc.csharp : Desc → String
  | .nat | .fin _ => rt "LeanNat"
  | .int => rt "LeanInt"
  | .string => "string"
  | .char => "global::System.Text.Rune"
  | .bool => "bool"
  | .float => "double"
  | .float32 => "float"
  | .unit => rt "LeanUnit"
  | .bytes => rt "LeanBytes"
  | .uint 8 => "byte" | .uint 16 => "ushort" | .uint 32 => "uint" | .uint _ => "ulong"
  | .sint 8 => "sbyte" | .sint 16 => "short" | .sint 32 => "int" | .sint _ => "long"
  | .usize => "nuint"
  | .isize => "nint"
  | .list a | .array a => s!"global::System.Collections.Generic.IReadOnlyList<{a.csharp}>"
  | .option a => s!"{rt "LeanOption"}<{a.csharp}>"
  | .prod a b => s!"{rt "LeanPair"}<{a.csharp}, {b.csharp}>"
  | .except e a => s!"{rt "LeanExcept"}<{e.csharp}, {a.csharp}>"
  | .named pkg ident => s!"global::{pkg}.{ident}"
  | .refined a .. => a.csharp

private partial def Desc.hasList : Desc → Bool
  | .list _ | .array _ => true
  | .option a | .refined a .. => a.hasList
  | .prod a b | .except a b => a.hasList || b.hasList
  | _ => false

/-- The caller can change the lists that it passed to a constructor. -/
private partial def Desc.copy (d : Desc) (x : String) (depth := 0) : String :=
  let item (a : Desc) := s!"static y{depth} => {a.copy s!"y{depth}" (depth + 1)}"
  let call (args : Array String) := rt s!"RT.Copy({joinArgs (#[x] ++ args)})"
  if !d.hasList then x else match d with
    | .list a | .array a => call (if a.hasList then #[item a] else #[])
    | .option a => call #[item a]
    | .prod a b | .except a b => call #[item a, item b]
    | .refined a .. => a.copy x depth
    | _ => x

private structure Context where
  /-- The full name of the generated class. -/
  owner : String
  state : MarshalState
  ir : Emit.Output

private def Context.method (r : Context) (n : Name) := s!"global::{r.owner}.{r.ir.method n}"

private def Context.proof (r : Context) (i : Nat) (field? : Option String := none) : String := Id.run do
  let d := r.state.proofBodies[i]!
  let inv := d.invariant
  let mut args := #[]
  let mut owned := #[]
  for (p, j) in d.params.zipIdx do
    if liveParam p then
      args := args.push s!"a[{j}]"
      if !p.borrow && p.ty.isPossibleRef then owned := owned.push (toString j)
  let decide := s!"static a => {r.method inv.decider}({array args})"
  return s!"new {rt "LeanProof"}({quoteCSharp (field?.getD inv.field)}, {quoteCSharp inv.prop}, {decide}, {array owned})"

private partial def Context.codec (r : Context) : Desc → String
  -- The initializer of a recursive type refers to itself, which the compiler sees as null at that point.
  | .named pkg ident => s!"global::{pkg}.{ident}.Codec!"
  | d => rt "LeanCodec." ++ match d with
    | .nat => "Nat" | .int => "Int" | .string => "String" | .bool => "Bool" | .char => "Char"
    | .float => "Float" | .float32 => "Float32" | .unit => "Unit" | .bytes => "Bytes"
    | .uint w => s!"UInt{w}" | .sint w => s!"Int{w}" | .usize => "USize" | .isize => "ISize"
    | .fin n => s!"Fin(\"{n}\")"
    | .list a => s!"List({r.codec a})"
    | .array a => s!"Array({r.codec a})"
    | .option a => s!"Option({r.codec a})"
    | .prod a b => s!"Pair({r.codec a}, {r.codec b})"
    | .except e a => s!"Except({r.codec e}, {r.codec a})"
    | .refined a i bounds => s!"Refined({r.codec a}, {r.proof i (some "")}{limits bounds})"
    | .named .. => ""

private def block (head body : String) : String :=
  let lines := (body.splitOn "\n").filter (!·.isEmpty)
  if lines.isEmpty then head ++ " { }\n" else
    head ++ " {\n" ++ String.join (lines.map ("    " ++ · ++ "\n")) ++ "}\n"

private def Field.property (f : Field) : String := f.ident.capitalize

private def Field.param (f : Field) : String := if keywords.contains f.ident then "@" ++ f.ident else f.ident

/-- Bytes of a scalar field, 0 for an object and -1 for a field without a runtime value. -/
private def Field.size (f : Field) : String := match f.slot with
  | "obj" => "0" | "none" => "-1" | "u8" => "1" | "u16" => "2" | "u32" | "f32" => "4" | _ => "8"

/-- Properties without setters keep `with` expressions and object initializers from changing a checked value. -/
private def members (ident codec : String) (v : Variant) : String := Id.run do
  let mut out := ""
  for f in v.fields do out := out ++ s!"public {f.desc.csharp} {f.property} \{ get; }\n"
  let assign := v.fields.map fun f => s!"{f.property} = {f.desc.copy f.param};\n"
  let check := if v.fields.isEmpty && v.proofs.isEmpty then "" else s!"{codec}.Validate(this);\n"
  let params := v.fields.map fun f => s!"{f.desc.csharp} {f.param}"
  return out ++ block s!"public {ident}({joinArgs params})" (String.join assign.toList ++ check)

/-- The local variables with the codecs of the fields, and the `LeanVariant` that uses them. -/
private def Context.variant (r : Context) (type : String) (v : Variant) : String × String :=
  let codec (i : Nat) := s!"c{v.tag}_{i}"
  let locals := v.fields.mapIdx fun i f => s!"var {codec i} = {r.codec f.desc};\n"
  let fields := v.fields.mapIdx fun i f =>
    s!"new({quoteCSharp f.path}, {codec i}.Shape, {f.pos}, {f.size}{limits f.bounds})"
  let proofs := v.proofs.filterMap fun p => p.id?.map (r.proof ·)
  let box := if v.fields.isEmpty then "(_, _) => []" else
    let values := v.fields.mapIdx fun i f => s!"path.Field({quoteCSharp f.path}, {codec i}, x.{f.property})"
    s!"(value, path) => \{ var x = ({type})value; return {array values}; }"
  let read := s!"x => new {type}({joinArgs (v.fields.mapIdx fun i _ => s!"{codec i}.Read(x[{i}])")})"
  let trivial := (v.trivial?.map toString).getD "-1"
  let name := quoteCSharp (Leanfran.capitalizeIdent (Leanfran.componentString v.ctor))
  (String.join locals.toList,
    s!"new({name}, {v.tag}, {v.objCount}, {v.scalarSize}, {trivial}, {array fields}, {array proofs}, typeof({type}), {box}, {read})")

private def Context.typeSource (r : Context) (t : TypeDef) : String :=
  let full := (Desc.named t.pkg t.ident).csharp
  let codec := full ++ ".Codec"
  let (kind, vs) := match t.kind with
    | .record v => ("Record", #[v])
    | .enumeration vs => ("Enumeration", vs)
    | .sum vs => ("Sum", vs)
  let record := kind == "Record"
  let variants := vs.map fun v => r.variant (if record then full else s!"{full}.{v.ident}") v
  let cases := String.join (variants.map (·.1)).toList ++
    "return [\n" ++ String.join (variants.map ("    " ++ ·.2 ++ ",\n")).toList ++ "];\n"
  let declare := s!"public static {rt "LeanCodec"}<{full}> Codec \{ get; } = {rt "LeanCodec"}.Named<{full}>(" ++
    s!"{quoteCSharp s!"{t.pkg}.{t.ident}"}, {rt "LeanKind"}.{kind}, static () =>"
  let shared := (block declare cases).trimAsciiEnd.toString ++ ");\n" ++
    "public string ToJson() => Codec.ToJson(this);\n" ++
    s!"public static {full} FromJson(string json) => Codec.FromJson(json);\n" ++
    "public static string JsonSchema(string target = \"draft-2020-12\") => Codec.JsonSchema(target);\n"
  if record then block s!"public sealed record {t.ident}" (members t.ident codec vs[0]! ++ shared)
  else
    let classes := vs.map fun v => block s!"public sealed record {v.ident} : {full}" (members v.ident codec v)
    -- Only the nested records can call the private constructor. The codec rejects a record derived through a copy.
    block s!"public abstract record {t.ident}" (s!"private {t.ident}() \{ }\n" ++ String.join classes.toList ++ shared)

private def Context.function (r : Context) (embedded : Bool) (f : PublicFn) : String := Id.run do
  let mut params := #[]
  let mut args := #[]
  for (arg, p) in f.sig.params.zip f.target.params do
    match arg with
    | .value name d =>
      let ident := if keywords.contains name then "@" ++ name else name
      params := params.push s!"{d.csharp} {ident}"
      let boxed := s!"{r.codec d}.Box({ident}, {quoteCSharp ("$." ++ name)})"
      -- An argument that the IR drops still has to be valid.
      args := args.push (if liveParam p then boxed else "_ = " ++ boxed)
    | .world => if liveParam p then args := args.push "default"
  let live := args.filter (!·.startsWith "_ = ")
  let checks := (args.filter (·.startsWith "_ = ")).map (· ++ ";\n")
  let method := r.method f.target.name
  let call := if f.sig.effectful then s!"{rt "RT.Effect"}({method}, {array live})" else s!"{method}({array live})"
  let value := if f.sig.io then s!"{rt "RT.Unwrap"}({call}, {r.method ``IO.Error.toString})"
    else if f.sig.est then call ++ ".Ctor.Fields[0]" else call
  return block s!"public static {f.sig.result.csharp} {f.ident}({joinArgs params})"
    ((if embedded then "_ = fresh.Value;\n" else "") ++ String.join checks.toList ++ s!"return {r.codec f.sig.result}.Read({value});")

private def indented (source : String) : String :=
  String.join ((source.splitOn "\n").filter (!·.isEmpty) |>.map ("    " ++ · ++ "\n"))

/-- A C# type of a method that replaces a definition. -/
structure HostType where
  type : String
  item? : Option HostType := none
  deriving Inhabited

structure HostSignature where
  parameters : Array HostType
  result : HostType

partial def HostType.ofDesc (d : Desc) : HostType :=
  {type := d.csharp, item? := match d with | .list a | .array a | .option a => some (ofDesc a) | _ => none}

private def isNumber : Desc → Bool
  | .nat | .int | .fin _ => true
  | _ => false

private def hostWords : List String := ["sbyte", "short", "int", "long", "byte", "ushort", "uint", "ulong"]

private def big := "global::System.Numerics.BigInteger"

/-- Converts a value of generated code, and throws `OverflowException` for a number outside of the type. -/
private partial def HostType.fromLean (h : HostType) (d : Desc) (x : String) (depth := 0) : Except String String := do
  if d.csharp == h.type then return x
  if isNumber d then
    if h.type == big || h.type == rt "LeanInt" then return s!"({h.type})({big})({x})"
    if hostWords.contains h.type then return s!"checked(({h.type})({big})({x}))"
  if let some item := h.item? then
    let y := s!"y{depth}"
    let lambda (a : Desc) := return s!"static {y} => ({item.type})({← item.fromLean a y (depth + 1)})"
    match d with
    | .list a | .array a => return rt s!"RT.HostArray({x}, {← lambda a})"
    | .option a => return rt s!"RT.HostOption({x}, {← lambda a})"
    | _ => pure ()
  throw s!"no conversion from {d.csharp} to {h.type}"

/-- Converts a result. A negative number is not a `Nat`, and the constructor of `LeanNat` throws. -/
private partial def HostType.toLean (h : HostType) (d : Desc) (x : String) (depth := 0) : Except String String := do
  if d.csharp == h.type then return x
  if isNumber d && (h.type == big || h.type == rt "LeanInt" || h.type == rt "LeanNat" || hostWords.contains h.type) then
    return s!"new {d.csharp}(({big})({x}))"
  if let some item := h.item? then
    let y := s!"y{depth}"
    match d with
    | .list a | .array a =>
      if item.type == a.csharp then return x
      return rt s!"RT.HostArray({x}, static {y} => ({a.csharp})({← item.toLean a y (depth + 1)}))"
    | .option a => return rt s!"RT.HostOption({x}, static {y} => ({a.csharp})({← item.toLean a y (depth + 1)}))"
    | _ => pure ()
  throw s!"no conversion from {h.type} to {d.csharp}"

/-- The method `bridge<index>`, which calls `target` in place of `spec`. The Lean definition computes the result when
    an argument is outside of the types of `target`, and in a build with other settings than those of the proof.
    An exception of `target` is not caught. The type of the delegate selects the overload that was proved. -/
def bridgeSource (owner : String) (state : MarshalState) (ir : Emit.Output) (spec : Name) (index : Nat) (target : String)
    (f : PublicFn) (host? : Option HostSignature) : Except String String := do
  let r : Context := {owner, state, ir}
  let descs := f.sig.params.filterMap fun | .value _ d => some d | .world => none
  if f.sig.effectful || descs.size != f.sig.params.size || descs.isEmpty then throw s!"{spec} is not a pure function that {target} can replace"
  let host := host?.getD {parameters := descs.map .ofDesc, result := .ofDesc f.sig.result}
  unless host.parameters.size == descs.size do throw s!"{target} has another number of parameters than {spec}"
  let mut body := ""
  let mut names := #[]
  -- The IR drops an argument that the definition does not use, and the method cannot get it.
  unless f.target.params.all liveParam do throw s!"{spec} has an argument without a runtime value"
  for ((d, h), i) in (descs.zip host.parameters).zipIdx do
    body := body ++ s!"x{i} = {← h.fromLean d s!"{r.codec d}.Read(a[{i}])"};\n"
    names := names.push s!"x{i}"
  let locals := String.join ((host.parameters.zip names).toList.map fun (h, x) => s!"{h.type} {x};\n")
  let original := s!"return {ir.original spec}(a);"
  let delegate := s!"global::System.Func<{joinArgs (host.parameters.push host.result |>.map (·.type))}>"
  let result ← host.result.toLean f.sig.result s!"method({joinArgs names})"
  return indented <| block s!"private static global::Leanfran.LeanVal bridge{index}(global::Leanfran.LeanVal[] a)" <|
    s!"if (!hosts) {original}\n" ++ locals ++ (block "try" body).trimAsciiEnd.toString ++ "\n" ++
    s!"catch (global::System.OverflowException) \{ {original} }\n" ++
    s!"{delegate} method = global::{target};\n" ++
    s!"return {r.codec f.sig.result}.Box({result}, \"$\");"

/-- The method that the random tests call for `spec`. It runs the Lean definitions, also after replacements. -/
def specSource (owner : String) (state : MarshalState) (ir : Emit.Output) (spec : Name) (method : String) (f? : Option PublicFn) : String :=
  let head := s!"internal static object {method}(object?[] values)"
  let r : Context := {owner, state, ir}
  let missing := s!"    {head} =>\n        throw new global::System.MissingMethodException({quoteCSharp s!"{spec} has no public function"});\n"
  match f? with
  | none => missing
  | some f => Id.run do
    if f.sig.effectful || !ir.names.contains f.target.name then return missing
    let mut args := #[]
    let mut checks := ""
    for ((arg, p), i) in (f.sig.params.zip f.target.params).zipIdx do
      let .value name d := arg | return missing
      let value := s!"{r.codec d}.Argument(values[{i}], {quoteCSharp ("$." ++ name)})"
      if liveParam p then args := args.push value else checks := checks ++ s!"_ = {value};\n"
    return indented <| block head <|
      s!"if (values.Length != {f.sig.params.size}) throw new global::System.ArgumentException(\"wrong number of arguments\");\n" ++
      checks ++ s!"return {r.codec f.sig.result}.Read({ir.original f.target.name}({array args}));"

/-- The public types and functions, for the body of the generated class. The functions of a Lean block check it first. -/
def publicSource (owner : String) (m : PublicModule) (ir : Emit.Output) (embedded := false) : String :=
  let r : Context := { owner, state := m.state, ir }
  let types := (m.state.types.filter fun t => !t.external).map fun t => docComment t.doc? ++ r.typeSource t
  let api := String.join (types ++ m.functions.map (fun f => docComment f.doc? ++ r.function embedded f)).toList
  indented api

end LeanCSharp
