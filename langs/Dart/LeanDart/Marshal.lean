import LeanDart.Marshal.Inspect
import Leanfran.Module.Declarations

/-! The Dart source of the public types and functions. The codecs of the runtime convert and check the values. -/

open Lean Lean.IR
open Leanfran.Marshal Leanfran.Module

namespace LeanDart

open Emit (joinArgs line quoteDart)

private def docComment (level : Nat) (doc? : Option String) : String :=
  match doc? with
  | none => ""
  | some doc =>
    let text := doc.trimAscii.toString.crlfToLf.replace "\r" "\n"
    String.join ((text.splitOn "\n").map fun s => line level ("/// " ++ s))

deriving instance ToJson, FromJson for Desc

/-- The components of a path without `.` and the empty ones. -/
private def parts (path : System.FilePath) : List String :=
  path.components.filter fun p => !p.isEmpty && p != "."

/-- The relative URI of the library `target` in the library `source`. -/
def relativeUri (source target : System.FilePath) : String := Id.run do
  let mut directory := (parts source).dropLast
  let mut path := parts target
  while !directory.isEmpty && path.length > 1 && directory.head? == path.head? do
    directory := directory.tail
    path := path.tail
  return "/".intercalate (directory.map (fun _ => "..") ++ path.map System.Uri.escapeUri)

/-- The declared types and the definitions of a module that have IR, or only the functions that the job names. -/
def declarations (env : Environment) (mod : Name) (roots : Array Name) : Array Name × Array Name := Id.run do
  unless roots.isEmpty do return (#[], roots.qsort Name.lt)
  let some idx := env.getModuleIdx? mod | return (#[], #[])
  let instances := instanceNames env #[idx.toNat]
  let functions := (sourceDefinitions env mod).filter fun n =>
    !instances.contains n && !instances.contains n.getPrefix && !isAuxRecursor env n &&
      (IR.findEnvDecl env (leanTarget env n)).isSome
  return ((declaredTypes env idx).qsort Name.lt, functions.qsort Name.lt)

/-- Whether `null` is a value of the Dart type. -/
def Desc.nullable : Desc → Bool
  | .option _ => true
  | .refined a .. => a.nullable
  | _ => false

/-- The URIs of the libraries that declare the types in `d`. -/
partial def Desc.uris : Desc → Array String
  | .named uri _ => if uri.isEmpty then #[] else #[uri]
  | .list a | .array a | .option a | .refined a .. => a.uris
  | .prod a b | .except a b => a.uris ++ b.uris
  | _ => #[]

/-- A Lean block of a Dart library: what the generated code compares at runtime. -/
structure BlockSource where
  name : String
  hash : String
  /-- The public constant with the block. -/
  constant : String
  /-- The Dart library with the constant, relative to the root of the project. -/
  source : String
  deriving Inhabited, BEq

/-- Where `sync` puts the generated library of the block. -/
def BlockSource.output (b : BlockSource) : System.FilePath :=
  (System.FilePath.mk b.source).parent.getD "." / "_lean" / s!"{b.name}.dart"

private structure Context where
  /-- The module in the names of schemas. -/
  schema : String
  /-- The libraries of other types. The one at the position `n` has the prefix `$t<n>`. -/
  uris : Array String
  state : MarshalState
  ir : Emit.Output
  /-- The codecs of the functions that the library creates once. -/
  codecs : Array Desc
  /-- The declaration of `IO.Error.toString`. -/
  errorText : Decl
  /-- The statement at each entry of the library. -/
  guard : String
  /-- The public class if the library belongs to a block, whose source can change. -/
  fresh? : Option String

private def Context.alias (r : Context) (uri ident : String) : String :=
  match r.uris.findIdx? (· == uri) with
  | some i => s!"$t{i}.{ident}"
  | none => ident

private partial def Context.type (r : Context) : Desc → String
  | .nat | .int | .fin _ | .uint 64 | .usize => "$c.BigInt"
  | .uint _ | .sint _ | .isize => "$c.int"
  | .bool => "$c.bool"
  | .string => "$c.String"
  | .char => "$lf.LeanChar"
  | .float | .float32 => "$c.double"
  | .unit => "$lf.LeanUnit"
  | .bytes => "$lf.LeanBytes"
  | .list a | .array a => s!"$c.List<{r.type a}>"
  | .option a => if a.nullable then s!"$lf.LeanSome<{r.type a}>?" else s!"{r.type a}?"
  | .prod a b => s!"$lf.LeanPair<{r.type a}, {r.type b}>"
  | .except e a => s!"$lf.LeanExcept<{r.type e}, {r.type a}>"
  | .named uri ident => r.alias uri ident
  | .refined a .. => r.type a

/-- The arguments of a method that takes the values of the parameters in the list `a`. -/
private def unboxed (params : Array Param) (value : Nat → String) : Array String :=
  (params.zipIdx.filter (liveParam ·.1)).map fun (p, i) => Emit.unbox p.ty (value i)

private def bounds (xs : Array (String × Int)) : String :=
  s!"[{joinArgs (xs.map fun (key, value) => s!"({quoteDart key}, '{value}')")}]"

private def Context.proof (r : Context) (i : Nat) (field? : Option String := none) : String :=
  let d := r.state.deciders[i]!
  let owned := (d.params.zipIdx.filter fun (p, _) => liveParam p && !p.borrow && p.ty.isPossibleRef).map (toString ·.2)
  s!"$rt.LeanProof({quoteDart (field?.getD d.invariant.field)}, {quoteDart d.invariant.prop}, " ++
    s!"[{joinArgs owned}], _Proofs.p{i})"

private partial def Context.createCodec (r : Context) : Desc → String
  | .named uri ident => r.alias uri ident ++ ".$codec"
  | d => "$rt.LeanCodec." ++ match d with
    | .nat => "nat" | .int => "int_" | .string => "string" | .bool => "bool_" | .char => "char"
    | .float => "float" | .float32 => "float32" | .unit => "unit" | .bytes => "bytes"
    | .uint w => s!"uint{w}" | .sint w => s!"int{w}" | .usize => "uint64" | .isize => "int64"
    | .fin n => s!"fin('{n}')"
    | .list a => s!"list<{r.type a}>({r.createCodec a})"
    | .array a => s!"array<{r.type a}>({r.createCodec a})"
    | .option a => s!"{if a.nullable then "nested" else "option"}<{r.type a}>({r.createCodec a})"
    | .prod a b => s!"pair<{r.type a}, {r.type b}>({r.createCodec a}, {r.createCodec b})"
    | .except e a => s!"except<{r.type e}, {r.type a}>({r.createCodec e}, {r.createCodec a})"
    | .refined a i limits => s!"refined<{r.type a}>({r.createCodec a}, {r.proof i (some "")}, {bounds limits})"
    | .named .. => ""

/-- Whether the codec is an object that exists once. -/
private def Desc.simple : Desc → Bool
  | .fin _ | .list _ | .array _ | .option _ | .prod .. | .except .. | .refined .. => false
  | _ => true

private def Context.codec (r : Context) (d : Desc) : String :=
  match r.codecs.findIdx? (· == d) with
  | some i => s!"_Codecs.c{i}"
  | none => r.createCodec d

private def block (level : Nat) (head body : String) : String :=
  line level (head ++ " {") ++ body ++ line level "}"

/-- Bytes of a scalar field, 0 for an object and -1 for a field without a runtime value. -/
private def Field.size (f : Field) : String := match f.slot with
  | "obj" => "0" | "none" => "-1" | "u8" => "1" | "u16" => "2" | "u32" | "f32" => "4" | _ => "8"

/-- The parameters of the public constructor. Those of a structure have names, and an option may be left out. -/
private def Context.parameters (r : Context) (named : Bool) (v : Variant) : String :=
  if v.fields.isEmpty then "" else
  let xs := v.fields.map fun f =>
    s!"{if named && !f.desc.nullable then "required " else ""}{r.type f.desc} {f.ident}"
  if named then s!"\{{joinArgs xs}}" else joinArgs xs

/-- The check at the public entries of a type. The codec checks the VM itself. -/
private def Context.entry (r : Context) : String :=
  if r.fresh?.isSome then line 2 r.guard else ""

/-- The argument with which the codec of a type makes the same check, since a caller can use the codec itself. -/
private def Context.onUse (r : Context) : String :=
  (r.fresh?.map (s!", onUse: () => {·}._fresh")).getD ""

/-- The fields, the constructors and the content of the class `name` for the constructor with the position `index`.
    `owner` has the codec. -/
private def Context.members (r : Context) (name owner parent : String) (named : Bool) (v : Variant) (index : Nat) :
    String :=
  let names := v.fields.map (·.ident)
  let casts := v.fields.mapIdx fun i f => s!"v[{i}] as {r.type f.desc}"
  line 1 s!"{name}._({joinArgs (names.map ("this." ++ ·))}){parent};" ++ "\n" ++
  block 1 s!"factory {name}({r.parameters named v})"
    (r.entry ++ line 2 s!"return _make({owner}$codec.construct({index}, [{joinArgs names}]));") ++ "\n" ++
  String.join (v.fields.toList.map fun f => line 1 s!"final {r.type f.desc} {f.ident};") ++
  (if v.fields.isEmpty then "" else "\n") ++
  block 1 s!"static {name} _make($c.List<$c.Object?> v)" (line 2 s!"return {name}._({joinArgs casts});") ++ "\n" ++
  line 1 "@$c.override" ++ block 1 "$c.Type get $shape" (line 2 s!"return {name};") ++ "\n" ++
  line 1 "@$c.override" ++ block 1 "$c.List<$c.Object?> get $fields" (line 2 s!"return [{joinArgs names}];")

/-- `copyWith` calls the public constructor, which checks the invariants again. The argument of an option is in a
    `LeanSome`, so that a missing one differs from `none`. -/
private def Context.copyWith (r : Context) (name : String) (v : Variant) : String :=
  if v.fields.isEmpty then "" else
  let params := v.fields.map fun f =>
    (if f.desc.nullable then s!"$lf.LeanSome<{r.type f.desc}>?" else s!"{r.type f.desc}?") ++ s!" {f.ident}"
  let args := v.fields.map fun f =>
    let x := f.ident
    s!"{x}: " ++ if f.desc.nullable then s!"{x} == null ? this.{x} : {x}.value" else s!"{x} ?? this.{x}"
  "\n" ++ block 1 s!"{name} copyWith(\{{joinArgs params}})" (line 2 s!"return {name}({joinArgs args});")

private def Context.variant (r : Context) (owner name : String) (v : Variant) : String :=
  let fields := v.fields.map fun f =>
    s!"$rt.LeanField<{r.type f.desc}>({quoteDart f.path}, {r.createCodec f.desc}, {f.pos}, {f.size}, {bounds f.bounds})"
  let proofs := v.proofs.filterMap fun p => p.id?.map (r.proof ·)
  let array (items : Array String) := if items.isEmpty then line 4 "[]," else
    line 4 "[" ++ String.join (items.toList.map fun x => line 5 (x ++ ",")) ++ line 4 "],"
  line 3 s!"$rt.LeanVariant<{owner}>(" ++
    line 4 (s!"{name}, {quoteDart v.json}, {v.objCount}, {v.scalarSize}, " ++
      s!"{(v.trivial?.map toString).getD "-1"},") ++
    array fields ++ array proofs ++ line 4 s!"{name}._make," ++ line 3 "),"

/-- The members that read and write JSON. -/
private def Context.json (r : Context) (name : String) : String :=
  block 1 s!"static {name} fromJson($c.String json)" (r.entry ++ line 2 "return $codec.fromJson(json);") ++ "\n" ++
  block 1 "static $c.String jsonSchema([$c.String target = 'draft-2020-12'])"
    (line 2 "return $codec.jsonSchema(target);") ++ "\n" ++
  block 1 "$c.String toJson()" (line 2 "return $codec.toJson(this);")

/-- The static members of a type and the members that all its values share. -/
private def Context.shared (r : Context) (t : TypeDef) (variants : Array Variant) (sum : Bool) : String :=
  let name := t.ident
  let id := quoteDart s!"{r.schema}.{name}"
  let describe := block 1 s!"static $c.List<$rt.LeanVariant<{name}>> _variants()"
    (line 2 "return [" ++ String.join (variants.toList.map fun v => r.variant name v.ident v) ++ line 2 "];")
  line 1 s!"static final $rt.LeanType<{name}> $codec = $rt.LeanType<{name}>({id}, _variants, sum: {sum}{r.onUse});" ++ "\n" ++
  describe ++ "\n" ++ r.json name ++ "\n" ++
  line 1 "@$c.override" ++ block 1 "$c.bool operator ==($c.Object other)"
    (line 2 "return $lf.Lean.deepEquals(this, other);") ++ "\n" ++
  line 1 "@$c.override" ++ block 1 "$c.int get hashCode" (line 2 "return $lf.Lean.deepHash(this);")

private def text (name : String) : String :=
  "\n" ++ line 1 "@$c.override" ++ block 1 "$c.String toString()"
    (line 2 s!"return $codec.text({quoteDart name}, this);")

private def Context.typeSource (r : Context) (t : TypeDef) : String :=
  let name := t.ident
  let single (v : Variant) (named : Bool) :=
    block 0 s!"final class {name} implements $rt.LeanData" (r.members name "" "" named v 0 ++
      (if named then r.copyWith name v else "") ++ "\n" ++ r.shared t #[v] false ++ text name)
  match t.kind with
  | .record v => single v true
  | .wrapper v => single v false
  | .enumeration vs =>
    let id := quoteDart s!"{r.schema}.{name}"
    block 0 s!"enum {name}" (
      String.join (vs.toList.zipIdx.map fun (v, i) => line 1 (v.ident ++ if i + 1 == vs.size then ";" else ",")) ++ "\n" ++
      line 1 (s!"static final $rt.LeanEnum<{name}> $codec = $rt.LeanEnum<{name}>({id}, values, " ++
        s!"[{joinArgs (vs.map (quoteDart ·.json))}]{r.onUse});") ++ "\n" ++ r.json name)
  | .sum vs =>
    block 0 s!"sealed class {name} implements $rt.LeanData"
      (line 1 s!"{name}._();" ++ "\n" ++ r.shared t vs true) ++
    String.join (vs.toList.zipIdx.map fun (v, i) => "\n" ++
      block 0 s!"final class {v.ident} extends {name}" (r.members v.ident s!"{name}." " : super._()" false v i ++ "\n" ++
        line 1 "@$c.override" ++ block 1 "$c.String toString()"
          (line 2 s!"return {name}.$codec.text({quoteDart v.ident}, this);")))

/-- The name of the function that runs the Lean definition when the function `ident` reaches a replacement. The random
    tests are in another library, so that it cannot be private. -/
def specIdent (ident : String) : String := "$spec_" ++ ident

/-- With `spec`, the function never calls one of the project. -/
private def Context.function (r : Context) (f : PublicFn) (spec := false) : String := Id.run do
  let mut params := #[]
  let mut args := #[]
  let mut prepare := #[]
  let mut release := #[]
  for ((arg, p), i) in (f.sig.params.zip f.target.params).zipIdx do
    match arg with
    | .world => args := args.push "0"
    | .value name d =>
      params := params.push s!"{r.type d} {name}"
      -- An argument that the IR drops still has to be valid.
      let value := s!"{r.codec d}.box({name}, {quoteDart s!"$.{name}"});"
      prepare := prepare.push (if liveParam p then s!"final $c.Object? $a{i} = {value}" else value)
      args := args.push s!"$a{i}"
      if liveParam p && p.borrow && p.ty.isPossibleRef then release := release.push s!"$rt.dec($a{i});"
  let result := (if spec then r.ir.callSpec else r.ir.call) f.target.name (unboxed f.target.params (args[·]!))
  let codec := r.codec f.sig.result
  let value := if f.sig.io then
      s!"{codec}.takeIo({result}, _Ir.{r.ir.plan.member r.errorText.name}, borrows: {r.errorText.params[0]!.borrow})"
    else if f.sig.est then s!"{codec}.takeInfallible({result})" else s!"{codec}.take({result})"
  let lines (level : Nat) (xs : Array String) := String.join (xs.toList.map (line level))
  let body (level : Nat) := lines level prepare ++
    if release.isEmpty then line level s!"return {value};" else
      line level "try {" ++ line (level + 1) s!"return {value};" ++ line level "} finally {" ++
        lines (level + 1) release ++ line level "}"
  let guard := line 2 r.guard
  let ident := if spec then specIdent f.ident else f.ident
  return block 1 s!"static {r.type f.sig.result} {ident}({joinArgs params})" <| guard ++
    if f.sig.effectful then line 2 "return $rt.ioScope(() {" ++ body 3 ++ line 2 "});" else body 2

/-- Whether a function of the project can take and return the values of the type: those of the types of a model. -/
private partial def Desc.plain : Desc → Bool
  | .bool | .string | .unit | .nat | .int | .uint _ | .sint _ | .usize | .isize => true
  | .list a | .array a => a.plain
  | .option a => !a.nullable && a.plain
  | .prod a b => a.plain && b.plain
  | _ => false

/-- Whether generated code can call a function of the project in place of `f`. -/
def PublicFn.replaceable (f : PublicFn) : Bool :=
  !f.sig.effectful && !f.sig.params.isEmpty && f.target.params.all liveParam && f.sig.result.plain &&
    f.sig.params.all fun | .value _ d => d.plain | .world => false

/-- A function of the project and the prefix of its library. -/
structure Host where
  /-- The URI of the library in the generated one. -/
  uri : String
  alias : String
  name : String
  /-- The parameters of type `int` that stand for a natural number. -/
  narrow : Array Nat

/-- The member that calls `host` in place of `f`. The Lean definition computes the result for a natural number that `int`
    does not hold, and then owns the arguments. The codec checks the result, and an exception reaches the caller. -/
private def Context.bridge (r : Context) (bridge : Emit.Bridge) (host : Host) (f : PublicFn) : Except String String := do
  unless f.replaceable && f.sig.params.size == f.target.params.size do
    throw s!"{bridge.host} cannot replace {f.source}, which is not a pure function of simple types"
  let mut params := #[]
  let mut args := #[]
  let mut ranges := #[]
  let mut takes := #[]
  let original := r.ir.callSpec bridge.spec (f.target.params.mapIdx fun i _ => s!"x{i}")
  for ((arg, p), i) in (f.sig.params.zip f.target.params).zipIdx do
    let .value _ d := arg | throw s!"{f.source} has effects"
    params := params.push s!"{Emit.typeName (dartType p.ty)} x{i}"
    if host.narrow.contains i then
      unless d == .nat do throw s!"{bridge.host} takes a natural number in place of an argument of {f.source}"
      -- A number in the range of `int` is always one, and the test promotes the variable.
      ranges := ranges.push s!"if (x{i} is! $c.int) return {original};"
      args := args.push s!"x{i}"
    else
      if p.borrow && p.ty.isPossibleRef then takes := takes.push s!"$rt.inc(x{i});"
      takes := takes.push s!"final v{i} = {r.codec d}.take(x{i});"
      args := args.push s!"v{i}"
  let result := s!"{r.codec f.sig.result}.box({host.alias}.{host.name}({joinArgs args}), {quoteDart "$result"})"
  let body := ranges ++ takes |>.push s!"return {Emit.unbox f.target.resultType result};"
  return block 1 s!"static {Emit.typeName (dartType f.target.resultType)} {bridge.ident}({joinArgs params})"
    (String.join (body.toList.map (line 2)))

/-- A character of the name of an OpenAPI component. -/
private def schemaChar (c : Char) : Char := if c.isAlphanum || c == '.' || c == '-' then c else '_'

/-- The check of the block of the library and of the blocks that it reaches. A static field whose initializer throws
    stays uninitialized, so that each later call throws again. The constants come from the libraries of the project,
    which import the generated one in turn. -/
private def freshness (own : BlockSource) (blocks : Array BlockSource) : String × String := Id.run do
  let sources : Array String := (blocks.map (·.source)).toList.eraseDups.toArray
  let imports := sources.mapIdx fun i (source : String) =>
    let constants := ((blocks.filter (·.source == source)).map (·.constant)).qsort (· < ·)
    s!"import {quoteDart (relativeUri own.output source)} as $src{i} show {joinArgs constants};\n"
  let checks := blocks.map fun b =>
    let i := (sources.findIdx? (· == b.source)).getD 0
    line 2 s!"$rt.LeanEmbed.ensureFresh({quoteDart b.name}, $src{i}.{b.constant}, {quoteDart b.hash});"
  let members := line 1 "static final $c.bool _fresh = _checkFresh();" ++ "\n" ++
    block 1 "static $c.bool _checkFresh()"
      (line 2 "$rt.vm64Ready;" ++ String.join checks.toList ++ line 2 "return true;")
  return (String.join imports.toList ++ "\n", members)

/-- The library after its header: the imports, the public class `facade`, the types and the private classes.
    `errorText` is the declaration of `IO.Error.toString`. `blocks` has the Lean block of the module and those that it
    reaches, or nothing for a module of a Lake project. `hosts` has the function and the replaced definition of each
    bridge. -/
def librarySource (module : Name) (facade : String) (m : PublicModule) (ir : Emit.Output) (errorText : Decl)
    (blocks : Array BlockSource := #[]) (hosts : Array (Host × PublicFn) := #[]) : Except String String := do
  let own := m.state.types.filter (!·.external)
  let api := (m.functions ++ hosts.map (·.2)).flatMap fun f =>
    (f.sig.params.filterMap fun | .value _ d => some d | .world => none).push f.sig.result
  let fields := own.flatMap fun t => match t.kind with
    | .record v | .wrapper v => v.fields.map (·.desc)
    | .enumeration _ => #[]
    | .sum vs => vs.flatMap fun v => v.fields.map (·.desc)
  let codecs := (api.filter (!·.simple)).toList.eraseDups.toArray
  let uris := ((api ++ fields).flatMap (·.uris)).toList.eraseDups.toArray.qsort (· < ·)
  let schema := String.ofList ((module.toString (escape := false)).toList.map schemaChar)
  let guard := if blocks.isEmpty then "$rt.vm64Ready;" else s!"{facade}._fresh;"
  let fresh? := if blocks.isEmpty then none else some facade
  let r : Context := {schema, uris, state := m.state, ir, codecs, errorText, guard, fresh?}
  let (sources, check) := match blocks[0]? with
    | some own => let (sources, check) := freshness own blocks; (sources, #[check])
    | none => ("", #[])
  let functions := block 0 s!"abstract final class {facade}"
    ("\n".intercalate (check ++ m.functions.map (fun f => docComment 1 f.doc? ++ r.function f) ++
      (m.functions.filter (ir.reached.contains ·.target.name)).map (r.function · (spec := true))).toList)
  let bridges ← (ir.bridges.zip hosts).mapM fun (bridge, host, f) => return (bridge.ident, ← r.bridge bridge host f)
  let public_ := "\n".intercalate (functions :: (own.map fun t => docComment 0 t.doc? ++ r.typeSource t).toList)
  let holders := codecs.mapIdx fun i d => line 1 s!"static final $rt.LeanCodec<{r.type d}> c{i} = {r.createCodec d};"
  let public_ := if holders.isEmpty then public_ else public_ ++ "\n" ++ block 0 "abstract final class _Codecs" (String.join holders.toList)
  -- The deciders of the types of other libraries stay out.
  let proofs := m.state.deciders.mapIdx fun i d => (s!"p{i}", block 1 s!"static $c.int p{i}($c.List<$c.Object?> a)"
    (line 2 s!"return {ir.call d.invariant.decider (unboxed d.params fun j => s!"a[{j}]")};"))
  let body := public_ ++ Emit.privateClass "_Proofs" proofs public_
  let body := body ++ Emit.privateClass "_Ir" (ir.members ++ bridges) body
  let types := uris.toList.zipIdx.map fun (uri, i) => (uri, s!"$t{i}")
  let hosts := (hosts.map fun (host, _) => (host.uri, host.alias)).toList.eraseDups
  return Emit.imports ([("dart:core", "$c")]) body ++
    Emit.imports [("package:leanfran/leanfran.dart", "$lf"), ("package:leanfran/rt.dart", "$rt")] body ++
    Emit.imports types body ++ Emit.imports hosts body ++ sources ++ body

end LeanDart
