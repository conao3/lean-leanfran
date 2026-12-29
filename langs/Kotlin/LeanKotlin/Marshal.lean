import LeanKotlin.Marshal.Inspect

/-! The Kotlin source of the public types and functions. The codecs of the runtime convert and check the values. -/

open Lean Lean.IR Leanfran.Marshal

namespace LeanKotlin

/-- Whether null is a value of the Kotlin type. -/
def Desc.nullable : Desc → Bool
  | .option _ => true
  | .refined a .. => a.nullable
  | _ => false

partial def Desc.named? : Desc → Array Desc
  | d@(.named ..) => #[d]
  | .list a | .array a | .option a | .refined a .. => a.named?
  | .prod a b | .except a b => a.named? ++ b.named?
  | _ => #[]

private def TypeDef.cases (t : TypeDef) : Array Variant :=
  match t.kind with
  | .record v => #[v]
  | .enumeration vs | .sum vs => vs

/-- The Kotlin type with the aliases of the generated files. `alias` names a generated type, and `mark` adds an
    annotation to a type. -/
partial def Desc.type (alias : String → String → String) (mark : String → String → String := fun _ type => type)
    (d : Desc) : String :=
  let ty (d : Desc) := d.type alias mark
  match d with
  | .nat => mark "Nat" "Lf_BigInteger"
  | .int => "Lf_BigInteger"
  | .bool => "Lf_Boolean"
  | .string => "Lf_String"
  | .char => "Lf_LeanChar"
  | .float => "Lf_Double"
  | .float32 => "Lf_Float"
  | .unit => "Lf_Unit"
  | .bytes => "Lf_LeanBytes"
  | .uint 8 => "Lf_UByte" | .uint 16 => "Lf_UShort" | .uint 32 => "Lf_UInt" | .uint _ => "Lf_ULong"
  | .sint 8 => "Lf_Byte" | .sint 16 => "Lf_Short" | .sint 32 => "Lf_Int" | .sint _ => "Lf_Long"
  | .usize => mark "USize" "Lf_ULong"
  | .isize => mark "ISize" "Lf_Long"
  | .fin n => mark s!"Fin(\"{n}\")" (if n ≤ 2 ^ 31 then "Lf_Int" else if n ≤ 2 ^ 63 then "Lf_Long" else "Lf_BigInteger")
  | .list a | .array a => s!"Lf_List<{ty a}>"
  | .option a => if a.nullable then s!"Lf_LeanSome<{ty a}>?" else s!"{ty a}?"
  | .prod a b => s!"Lf_Pair<{ty a}, {ty b}>"
  | .except e a => s!"Lf_LeanExcept<{ty e}, {ty a}>"
  | .named pkg ident => alias pkg ident
  | .refined a .. => ty a

/-- The expression for the codec. `refine` adds the check of a subtype without a name to the codec of its values. -/
partial def Desc.codec (alias : String → String → String)
    (refine : String → Nat → Array (String × Int) → String := fun codec _ _ => codec) : Desc → String
  | .named pkg ident => alias pkg ident ++ ".codec"
  | d =>
    let codec (d : Desc) := d.codec alias refine
    "Lf_LeanCodec." ++ match d with
    | .nat => "nat" | .int => "int" | .string => "string" | .bool => "bool" | .char => "char"
    | .float => "float" | .float32 => "float32" | .unit => "unit" | .bytes => "bytes"
    | .uint w => s!"uint{w}" | .sint w => s!"int{w}" | .usize => "uint64" | .isize => "int64"
    | .fin n => s!"fin{if n ≤ 2 ^ 31 then "Int" else if n ≤ 2 ^ 63 then "Long" else "Big"}(\"{n}\")"
    | .list a => s!"list({codec a})"
    | .array a => s!"array({codec a})"
    | .option a => s!"{if a.nullable then "nested" else "option"}({codec a})"
    | .prod a b => s!"pair({codec a}, {codec b})"
    | .except e a => s!"except({codec e}, {codec a})"
    | .refined a i limits => refine (codec a) i limits
    | .named .. => ""

/-- The annotation `LeanBlock` with the Lean source of a module. -/
structure BlockSource where
  /-- The binary name of the annotated class. -/
  owner : String
  /-- The qualified name of the block. -/
  id : String
  hash : String
  deriving Inhabited

/-- The argument `name` of the annotation. -/
def BlockSource.name (b : BlockSource) : String := (b.id.splitOn ".").getLast!

private structure Context where
  /-- The qualified name of the object. -/
  owner : String
  state : MarshalState
  ir : Emit.Output
  /-- Codecs of the functions that the file creates once. -/
  codecs : Array Desc
  /-- The declaration of `IO.Error.toString`. -/
  errorText : Decl
  block? : Option BlockSource

/-- The check on entry to the generated code. It must not run while a class is initialized, where an exception would
    leave the class unusable. -/
private def Context.entry (r : Context) : String :=
  match r.block? with
  | none => "Lf_Lean.checkJavaVersion()"
  | some b => s!"Lf_Lean.ensureFresh(Lf_Facade::class.Lf_java, {joinArgs (#[b.owner, b.name, b.id, b.hash].map quoteKotlin)})"

/-- The alias of a type. A declaration of the package or of the object can hide every other name. -/
private def Context.alias (r : Context) (pkg ident : String) : String :=
  let i := (r.state.types.findIdx? fun t => t.pkg == pkg && t.ident == ident).getD 0
  s!"Lf_T{i}_{ident}"

private def Context.type (r : Context) (d : Desc) (annotated := true) : String :=
  d.type r.alias fun annotation type => if annotated then s!"@Lf_{annotation} {type}" else type

/-- `method?` runs the declaration instead of its own function. -/
private def Context.invoke (r : Context) (target : Name) (params : Array Param) (boxed : Array String)
    (method? : Option String := none) : String :=
  let live := (params.zip boxed).filter (liveParam ·.1)
  let method := method?.getD (r.ir.method target)
  if r.ir.packed target then s!"{method}(Lf_arrayOf<Lf_Any?>({joinArgs (live.map (·.2))}))"
  else s!"{method}({joinArgs (live.map fun (p, x) => Emit.unbox p.ty x)})"

private def bounds (xs : Array (String × Int)) : String :=
  String.join (xs.toList.map fun (key, value) => s!", \"{key}\", \"{value}\"")

private def Context.proof (r : Context) (i : Nat) (field? : Option String := none) : String :=
  let d := r.state.proofBodies[i]!
  let owned := (d.params.zipIdx.filter fun (p, _) => liveParam p && !p.borrow && p.ty.isPossibleRef).map (toString ·.2)
  let call := r.invoke d.invariant.decider d.params (d.params.mapIdx fun j _ => s!"a[{j}]")
  s!"Lf_LeanProof({quoteKotlin (field?.getD d.invariant.field)}, {quoteKotlin d.invariant.prop}, " ++
    s!"Lf_intArrayOf({joinArgs owned})) \{ a: Lf_Array<Lf_Any?> -> {call} != 0 }"

private def Context.createCodec (r : Context) (d : Desc) : String :=
  d.codec r.alias fun codec i limits => s!"refined({codec}, {r.proof i (some "")}{bounds limits})"

/-- Whether the codec is an object that exists once. -/
private def Desc.simple : Desc → Bool
  | .fin _ | .list _ | .array _ | .option _ | .prod .. | .except .. | .refined .. => false
  | _ => true

private def Context.codec (r : Context) (d : Desc) : String :=
  match r.codecs.findIdx? (· == d) with
  | some i => s!"Codecs{i / 200}.c{i}"
  | none => r.createCodec d

private def block (level : Nat) (head : String) (body : String) : String :=
  line level (head ++ " {") ++ body ++ line level "}"

/-- Bytes of a scalar field, 0 for an object and -1 for a field without a runtime value. -/
private def Field.size (f : Field) : String := match f.slot with
  | "obj" => "0" | "none" => "-1" | "u8" => "1" | "u16" => "2" | "u32" | "f32" => "4" | _ => "8"

/-- The constructor and the members of a class whose codec is `<owner>.codec`. -/
private def Context.members (r : Context) (level : Nat) (self owner : String) (v : Variant) (index : Nat) (sum : Bool) :
    String := Id.run do
  let names := v.fields.map (·.ident)
  let mut out := ""
  for f in v.fields do out := out ++ line level s!"public val {f.ident}: {r.type f.desc}"
  if r.block?.isSome || !(v.fields.isEmpty && v.proofs.isEmpty) then
    let construct := s!"{owner}.codec.construct({joinArgs (#[toString index] ++ names)})"
    out := out ++ "\n" ++ block level "init" (line (level + 1) r.entry ++
      (if v.fields.isEmpty then (if v.proofs.isEmpty then "" else line (level + 1) construct) else
        line (level + 1) s!"val Lf_v: Lf_Array<Lf_Any?> = {construct}" ++
        String.join (v.fields.toList.zipIdx.map fun (f, i) =>
          line (level + 1) s!"this.{f.ident} = Lf_v[{i}] as {r.type f.desc false}"))) ++ "\n"
  unless v.fields.isEmpty do
    let params := v.fields.map fun f => s!"{f.ident}: {r.type f.desc} = this.{f.ident}"
    out := out ++ line level s!"public fun copy({joinArgs params}): {self} = {self}({joinArgs names})"
  return out ++ line level s!"{if sum then "override" else "public"} fun toJson(): Lf_String = {owner}.codec.toJson(this)" ++
    line level s!"override fun equals(other: Lf_Any?): Lf_Boolean = {owner}.codec.same(this, other)" ++
    line level s!"override fun hashCode(): Lf_Int = {owner}.codec.hash(this)" ++
    line level s!"override fun toString(): Lf_String = {owner}.codec.text(this)"

private def Context.classHead (r : Context) (name : String) (v : Variant) (parent := "") : String :=
  s!"public class {name} public constructor({joinArgs (v.fields.map fun f => s!"{f.ident}: {r.type f.desc}")}){parent}"

/-- A function that creates the `LeanVariant` of a constructor. -/
private def Context.variant (r : Context) (level : Nat) (type : String) (v : Variant) : String :=
  let fields := v.fields.map fun f =>
    s!"Lf_LeanField({quoteKotlin f.path}, {r.createCodec f.desc}, {f.pos}, {f.size}{bounds f.bounds})"
  let proofs := v.proofs.filterMap fun p => p.id?.map (r.proof ·)
  let array (type : String) (items : Array String) :=
    if items.isEmpty then line (level + 2) s!"Lf_arrayOf<{type}>()," else
      line (level + 2) s!"Lf_arrayOf<{type}>(" ++ String.join (items.toList.map fun x => line (level + 3) (x ++ ",")) ++
        line (level + 2) "),"
  let (value, arguments) := if v.fields.isEmpty then ("_", "_") else ("x", "a")
  let values := joinArgs (v.fields.map fun f => s!"x.{f.ident}")
  let cast := joinArgs (v.fields.mapIdx fun i f => s!"a[{i}] as {r.type f.desc false}")
  line level "{" ++ line (level + 1) "Lf_LeanVariant(" ++
    line (level + 2) (s!"{quoteKotlin v.json}, {v.objCount}, {v.scalarSize}, {(v.trivial?.map toString).getD "-1"}, " ++
      s!"{type}::class.Lf_java,") ++
    array "Lf_LeanField<*>" fields ++ array "Lf_LeanProof" proofs ++
    line (level + 2) s!"\{ {value}: {type} -> Lf_arrayOf<Lf_Any?>({values}) }," ++
    line (level + 2) s!"\{ {arguments}: Lf_Array<Lf_Any?> -> {type}({cast}) }," ++
    line (level + 1) ")" ++ line level "},"

private def Context.companion (r : Context) (level : Nat) (t : TypeDef) (type : String) : String :=
  let name := s!"\"{t.pkg}.{t.ident}\""
  let codec := match t.kind with
    | .enumeration vs =>
      line (level + 1) s!"public val codec: Lf_LeanCodec<{type}> = Lf_LeanCodec.enumeration(" ++
        line (level + 2) s!"{name}, {type}.entries," ++
        String.join (vs.toList.map fun v => line (level + 2) s!"{quoteKotlin v.json},") ++ line (level + 1) ")"
    | kind =>
      let variants := t.cases.map fun v =>
        r.variant (level + 2) (if kind matches .record _ then type else s!"{type}_{v.ident}") v
      line (level + 1) s!"public val codec: Lf_LeanType<{type}> = Lf_LeanType(" ++
        line (level + 2) s!"{name}, {if kind matches .record _ then "false" else "true"}," ++ String.join variants.toList ++
        line (level + 1) ")"
  "\n" ++ block level "public companion object" (codec ++ "\n" ++
    block (level + 1) s!"public fun fromJson(text: Lf_String): {type}"
      (line (level + 2) r.entry ++ line (level + 2) "return codec.fromJson(text)") ++ "\n" ++
    line (level + 1) "public fun jsonSchema(target: Lf_String = \"draft-2020-12\"): Lf_String = codec.jsonSchema(target)")

private def docComment (doc? : Option String) : String :=
  match doc? with
  | none => ""
  | some doc =>
    let text := doc.trimAscii.toString.crlfToLf.replace "\r" "\n"
    let safe := (text.replace "*/" "*&#47;").replace "/*" "/&#42;"
    line 1 "/**" ++ String.join ((safe.splitOn "\n").map fun s => line 1 (" * " ++ s)) ++ line 1 " */"

private def Context.typeSource (r : Context) (t : TypeDef) : String :=
  let type := r.alias t.pkg t.ident
  let companion := r.companion 2 t type
  match t.kind with
  | .record v => block 1 (r.classHead t.ident v) (r.members 2 type type v 0 false ++ companion)
  | .enumeration vs => block 1 s!"public enum class {t.ident}" (
      String.join (vs.toList.map fun v => line 2 (v.ident ++ ",")) ++ line 2 ";" ++ "\n" ++
        line 2 s!"public fun toJson(): Lf_String = {type}.codec.toJson(this)" ++ companion)
  | .sum vs => block 1 s!"public sealed interface {t.ident}" (
      line 2 "public fun toJson(): Lf_String" ++
        String.join (vs.toList.zipIdx.map fun (v, i) => "\n" ++ block 2 (r.classHead v.ident v s!" : {type}")
          (r.members 3 s!"{type}_{v.ident}" type v i true)) ++ companion)

/-- The name of the function that runs the Lean definition when the function `ident` reaches a replacement. -/
def specIdent (ident : String) : String := "_spec_" ++ ident

/-- `original?` is the IR function without replacements, for the function that the random tests call. -/
private def Context.function (r : Context) (f : PublicFn) (original? : Option String := none) : String := Id.run do
  let mut params := #[]
  let mut boxed := #[]
  let mut prepare := line 2 r.entry
  let mut release := ""
  for ((arg, p), i) in (f.sig.params.zip f.target.params).zipIdx do
    match arg with
    | .world => boxed := boxed.push "Lf_Rt.box(0L)"
    | .value name d =>
      params := params.push s!"{name}: {r.type d}"
      -- An argument that the IR drops still has to be valid.
      let value := s!"{r.codec d}.box({name}, \"$.{name}\")".replace "$" "\\$"
      prepare := prepare ++ line 2 (if liveParam p then s!"val Lf_a{i}: Lf_Any? = {value}" else value)
      boxed := boxed.push s!"Lf_a{i}"
      if liveParam p && p.borrow && p.ty.isPossibleRef then release := release ++ line 3 s!"Lf_Rt.dec(Lf_a{i})"
  let result := Emit.box f.target.resultType (r.invoke f.target.name f.target.params boxed original?)
  let codec := r.codec f.sig.result
  let value := if f.sig.io then
      s!"{codec}.takeIo({result}, {r.errorText.params[0]!.borrow}) \{ e: Lf_Any? -> {r.ir.method r.errorText.name}(e) }"
    else if f.sig.est then s!"{codec}.takeInfallible({result})" else s!"{codec}.take({result})"
  let body := if release.isEmpty then line 2 s!"return {value}"
    else line 2 "try {" ++ line 3 s!"return {value}" ++ line 2 "} finally {" ++ release ++ line 2 "}"
  return (if f.sig.io then line 1 "@Lf_Throws(Lf_LeanIOException::class)" else "") ++
    let head := if original?.isSome then s!"internal fun {specIdent f.ident}" else s!"public fun {f.ident}"
    block 1 s!"{head}({joinArgs params}): {r.type f.sig.result}" (prepare ++ body)

/-- The types of the bridges have no declaration in the generated file and no invariant. -/
private partial def Desc.plain : Desc → Bool
  | .named .. | .refined .. | .except .. => false
  | .list a | .array a | .option a => a.plain
  | .prod a b => a.plain && b.plain
  | _ => true

/-- Whether generated code can call a Kotlin function in place of `f`. -/
def PublicFn.replaceable (f : PublicFn) : Bool :=
  !f.sig.effectful && !f.sig.params.isEmpty && f.target.params.all liveParam && f.sig.result.plain &&
    f.sig.params.all fun | .value _ d => d.plain | .world => false

/-- The function `bridge.ident`, which calls the Kotlin function with the alias `Lf_m<index>` in place of `f`. The Lean
    definition computes the result for a number that a type of `narrow` does not hold, and then owns the arguments. -/
private def Context.bridge (r : Context) (bridge : Emit.Bridge) (index : Nat) (f : PublicFn) (narrow : Array String) :
    Except String String := do
  let some original := r.ir.original bridge.spec | throw s!"no copy of {bridge.spec}"
  unless f.replaceable && f.sig.params.size == f.target.params.size do
    throw s!"{f.source} is not a pure function that {bridge.host} can replace"
  let mut params := #[]
  let mut args := #[]
  let mut ranges := ""
  let mut body := #[]
  let mut release := ""
  for ((arg, p), i) in (f.sig.params.zip f.target.params).zipIdx do
    let .value _ d := arg | throw s!"{f.source} has effects"
    params := params.push s!"x{i}: {Emit.kotlinType p.ty}"
    let value := s!"val v{i}: {r.type d false} = {r.codec d}.peek({Emit.box p.ty s!"x{i}"})"
    let bits := fun (type : String) => narrow.contains s!"{bridge.host}:{i}:{type}"
    if let some (width, convert) := if bits "Int" then some (31, "toInt") else if bits "Long" then some (63, "toLong") else none then
      unless d == .nat do throw s!"{bridge.host} takes a natural number in place of an argument of {f.source}"
      let raw := f.target.params.mapIdx fun j p => Emit.box p.ty s!"x{j}"
      ranges := ranges ++ line 2 value ++
        line 2 s!"if (v{i}.bitLength() > {width}) return {r.invoke bridge.spec f.target.params raw original}"
      args := args.push s!"v{i}.{convert}()"
    else
      body := body.push value
      args := args.push s!"v{i}"
    if !p.borrow && p.ty.isPossibleRef then release := release ++ line 3 s!"Lf_Rt.dec(x{i})"
  let result := s!"{r.codec f.sig.result}.box(Lf_m{index}({joinArgs args}), \"\\$\")"
  body := body.push s!"return {Emit.unbox f.target.resultType result}"
  let lines := fun (level : Nat) => String.join (body.toList.map (line level))
  let source := if release.isEmpty then lines 2 else
    line 2 "try {" ++ lines 3 ++ line 2 "} finally {" ++ release ++ line 2 "}"
  return block 1 s!"private fun {bridge.ident}({joinArgs params}): {Emit.kotlinType f.target.resultType}" (ranges ++ source)

/-- The names that the public source uses, as in `Emit.imports`. -/
def publicImports : List (String × String) :=
  let host := "io.github.conao3.leanfran.kotlin."
  (("Fin ISize Lean LeanBytes LeanChar LeanExcept LeanIOException LeanSome Nat USize rt.LeanCodec rt.LeanField " ++
    "rt.LeanProof rt.LeanType rt.LeanVariant").splitOn " ").map (fun n => (host ++ n, (n.splitOn ".").getLast!)) ++
  (("Byte Pair Short String Suppress Throws UByte UInt ULong UShort Unit collections.List intArrayOf jvm.java").splitOn " ").map
    (fun n => ("kotlin." ++ n, (n.splitOn ".").getLast!)) ++
  [("java.math.BigInteger", "BigInteger")]

structure PublicSource where
  imports : Array (String × String)
  /-- The members of the object. -/
  code : String

/-- The public types and functions of the object `owner`. `errorText` is the declaration of `IO.Error.toString`.
    `replaced` has the definitions of the bridges, and `narrow` the parameters of their functions that hold fewer
    numbers than `Nat`, as `<function>:<index>:<type>`. -/
def publicSource (owner : String) (m : PublicModule) (ir : Emit.Output) (errorText : Decl)
    (block? : Option BlockSource := none) (replaced : Array PublicFn := #[]) (narrow : Array String := #[]) :
    Except String PublicSource := do
  let own := m.state.types.filter (!·.external)
  let api := (m.functions ++ replaced).flatMap fun f => (f.sig.params.filterMap fun | .value _ d => some d | .world => none).push f.sig.result
  let codecs := (api.filter (!·.simple)).toList.eraseDups.toArray
  let r : Context := {owner, state := m.state, ir, codecs, errorText, block?}
  let fields := own.flatMap fun t => t.cases.flatMap fun v => v.fields.map (·.desc)
  let used := ((api ++ fields ++ own.map fun t => Desc.named t.pkg t.ident).flatMap Desc.named?).toList.eraseDups
  let mut imports := publicImports.toArray
  if block?.isSome then imports := imports.push (owner, "Facade")
  for d in used do
    if let .named pkg ident := d then imports := imports.push (s!"{pkg}.{ident}", (r.alias pkg ident |>.drop 3).toString)
  for t in own do
    if let .sum vs := t.kind then
      for v in vs do
        imports := imports.push (s!"{t.pkg}.{t.ident}.{v.ident}", s!"{(r.alias t.pkg t.ident).drop 3}_{v.ident}")
  for (bridge, i) in ir.bridges.zipIdx do imports := imports.push (bridge.host, s!"m{i}")
  let bridges ← (ir.bridges.zip replaced).zipIdx.mapM fun ((bridge, f), i) => r.bridge bridge i f narrow
  let specs := m.functions.filterMap fun f => (ir.original f.target.name).map (r.function f ·)
  let mut holders := ""
  for (d, i) in codecs.zipIdx do
    if i % 200 == 0 then holders := holders ++ "\n" ++ line 1 s!"private object Codecs{i / 200} \{"
    holders := holders ++ line 2 s!"@Lf_JvmField val c{i}: Lf_LeanCodec<{r.type d false}> = {r.createCodec d}"
    if i % 200 == 199 || i + 1 == codecs.size then holders := holders ++ line 1 "}"
  let members := own.map (fun t => docComment t.doc? ++ r.typeSource t) ++
    m.functions.map (fun f => docComment f.doc? ++ r.function f) ++ specs ++ bridges
  return {imports, code := "\n".intercalate members.toList ++ holders}

end LeanKotlin
