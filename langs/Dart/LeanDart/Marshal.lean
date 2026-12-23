import LeanDart.Marshal.Inspect
import Leanfran.Module.Declarations

/-! The Dart source of the public types and functions. The codecs of the runtime convert and check the values. -/

open Lean Lean.IR
open Leanfran.Marshal Leanfran.Module

namespace LeanDart

open Emit (joinArgs line quoteDart)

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

/-- The fields, the constructors and the content of the class `name` for the constructor with the position `index`.
    `owner` has the codec. -/
private def Context.members (r : Context) (name owner parent : String) (named : Bool) (v : Variant) (index : Nat) :
    String :=
  let names := v.fields.map (·.ident)
  let casts := v.fields.mapIdx fun i f => s!"v[{i}] as {r.type f.desc}"
  line 1 s!"{name}._({joinArgs (names.map ("this." ++ ·))}){parent};" ++ "\n" ++
  block 1 s!"factory {name}({r.parameters named v})"
    (line 2 s!"return _make({owner}$codec.construct({index}, [{joinArgs names}]));") ++ "\n" ++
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

/-- The static members of a type and the members that all its values share. -/
private def Context.shared (r : Context) (t : TypeDef) (variants : Array Variant) (sum : Bool) : String :=
  let name := t.ident
  let id := quoteDart s!"{r.schema}.{name}"
  let describe := block 1 s!"static $c.List<$rt.LeanVariant<{name}>> _variants()"
    (line 2 "return [" ++ String.join (variants.toList.map fun v => r.variant name v.ident v) ++ line 2 "];")
  line 1 s!"static final $rt.LeanType<{name}> $codec = $rt.LeanType<{name}>({id}, _variants, sum: {sum});" ++ "\n" ++
  describe ++ "\n" ++ json name ++ "\n" ++
  line 1 "@$c.override" ++ block 1 "$c.bool operator ==($c.Object other)"
    (line 2 "return $lf.Lean.deepEquals(this, other);") ++ "\n" ++
  line 1 "@$c.override" ++ block 1 "$c.int get hashCode" (line 2 "return $lf.Lean.deepHash(this);")
where
  json (name : String) : String :=
    block 1 s!"static {name} fromJson($c.String json)" (line 2 "return $codec.fromJson(json);") ++ "\n" ++
    block 1 "static $c.String jsonSchema([$c.String target = 'draft-2020-12'])"
      (line 2 "return $codec.jsonSchema(target);") ++ "\n" ++
    block 1 "$c.String toJson()" (line 2 "return $codec.toJson(this);")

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
        s!"[{joinArgs (vs.map (quoteDart ·.json))}]);") ++ "\n" ++ shared.json name)
  | .sum vs =>
    block 0 s!"sealed class {name} implements $rt.LeanData"
      (line 1 s!"{name}._();" ++ "\n" ++ r.shared t vs true) ++
    String.join (vs.toList.zipIdx.map fun (v, i) => "\n" ++
      block 0 s!"final class {v.ident} extends {name}" (r.members v.ident s!"{name}." " : super._()" false v i ++ "\n" ++
        line 1 "@$c.override" ++ block 1 "$c.String toString()"
          (line 2 s!"return {name}.$codec.text({quoteDart v.ident}, this);")))

private def Context.function (r : Context) (f : PublicFn) : String := Id.run do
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
  let result := r.ir.plan.call f.target.name (unboxed f.target.params (args[·]!))
  let codec := r.codec f.sig.result
  let value := if f.sig.io then
      s!"{codec}.takeIo({result}, _Ir.{r.ir.plan.member r.errorText.name}, borrows: {r.errorText.params[0]!.borrow})"
    else if f.sig.est then s!"{codec}.takeInfallible({result})" else s!"{codec}.take({result})"
  let lines (level : Nat) (xs : Array String) := String.join (xs.toList.map (line level))
  let body (level : Nat) := lines level prepare ++
    if release.isEmpty then line level s!"return {value};" else
      line level "try {" ++ line (level + 1) s!"return {value};" ++ line level "} finally {" ++
        lines (level + 1) release ++ line level "}"
  let guard := line 2 "$rt.vm64Ready;"
  return block 1 s!"static {r.type f.sig.result} {f.ident}({joinArgs params})" <| guard ++
    if f.sig.effectful then line 2 "return $rt.ioScope(() {" ++ body 3 ++ line 2 "});" else body 2

/-- A character of the name of an OpenAPI component. -/
private def schemaChar (c : Char) : Char := if c.isAlphanum || c == '.' || c == '-' then c else '_'

/-- The library after its header: the imports, the public class `facade`, the types and the private classes.
    `errorText` is the declaration of `IO.Error.toString`. -/
def librarySource (module : Name) (facade : String) (m : PublicModule) (ir : Emit.Output) (errorText : Decl) : String :=
  let own := m.state.types.filter (!·.external)
  let api := m.functions.flatMap fun f =>
    (f.sig.params.filterMap fun | .value _ d => some d | .world => none).push f.sig.result
  let fields := own.flatMap fun t => match t.kind with
    | .record v | .wrapper v => v.fields.map (·.desc)
    | .enumeration _ => #[]
    | .sum vs => vs.flatMap fun v => v.fields.map (·.desc)
  let codecs := (api.filter (!·.simple)).toList.eraseDups.toArray
  let uris := ((api ++ fields).flatMap (·.uris)).toList.eraseDups.toArray.qsort (· < ·)
  let schema := String.ofList ((module.toString (escape := false)).toList.map schemaChar)
  let r : Context := {schema, uris, state := m.state, ir, codecs, errorText}
  let functions := block 0 s!"abstract final class {facade}" ("\n".intercalate (m.functions.map r.function).toList)
  let public_ := "\n".intercalate (functions :: (own.map r.typeSource).toList)
  let holders := codecs.mapIdx fun i d => line 1 s!"static final $rt.LeanCodec<{r.type d}> c{i} = {r.createCodec d};"
  let public_ := if holders.isEmpty then public_ else public_ ++ "\n" ++ block 0 "abstract final class _Codecs" (String.join holders.toList)
  -- The deciders of the types of other libraries stay out.
  let proofs := m.state.deciders.mapIdx fun i d => (s!"p{i}", block 1 s!"static $c.int p{i}($c.List<$c.Object?> a)"
    (line 2 s!"return {ir.plan.call d.invariant.decider (unboxed d.params fun j => s!"a[{j}]")};"))
  let body := public_ ++ Emit.privateClass "_Proofs" proofs public_
  let body := body ++ Emit.privateClass "_Ir" ir.members body
  let types := uris.toList.zipIdx.map fun (uri, i) => (uri, s!"$t{i}")
  Emit.imports ([("dart:core", "$c")]) body ++
    Emit.imports [("package:leanfran/leanfran.dart", "$lf"), ("package:leanfran/rt.dart", "$rt")] body ++
    Emit.imports types body ++ body

end LeanDart
