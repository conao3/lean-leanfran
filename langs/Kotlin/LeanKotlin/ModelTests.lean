import LeanKotlin.Generate
import Leanfran.Embed.Types

/-! The objects `LeanfranModelTests`, which compare the marked functions with their Lean definitions for random inputs.
The scan reads the types of the functions from the sources, so no translation is necessary. A Lean definition gets its
arguments as values of `Any?`: one of other types leaves the file valid, and its test fails. -/

open Lean Leanfran Leanfran.Embed

namespace LeanKotlin.ModelTests

/-- A public function of a block. -/
private structure Spec where
  lean : Name
  /-- The qualified name of the object of the block. -/
  facade : String
  /-- The function that runs the Lean definition, unless the definition has effects. -/
  call? : Option String
  params : Array Desc

private structure Generated where
  specs : Array Spec := #[]
  /-- The qualified names of the public types. -/
  types : Array String := #[]

private def read (summaries : Summaries) : Except String Generated := do
  let mut found : Generated := {}
  for (_, data) in summaries do
    let facade := s!"{← data.getObjValAs? String "package"}.{← data.getObjValAs? String "facade"}"
    for t in ← data.getObjValAs? (Array Json) "types" do
      found := {found with types := found.types.push (← t.getObjValAs? String "name")}
    for f in ← data.getObjValAs? (Array Json) "public" do
      let spec : Spec := {
        lean := (← f.getObjValAs? String "lean").toName, facade, call? := (f.getObjValAs? String "spec").toOption
        params := (f.getObjValAs? (Array Desc) "params").toOption.getD #[]}
      found := {found with specs := found.specs.push spec}
  return found

private def api : String := "io.github.conao3.leanfran.kotlin."

/-- The type that the scan read from a source. `@Nat Int` holds the numbers of `Fin 2147483648`. -/
private partial def hostType (types : Array String) (json : Json) : Except String Desc := do
  let name ← json.getObjValAs? String "type"
  let args ← ((json.getObjValAs? (Array Json) "args").toOption.getD #[]).mapM (hostType types)
  let nat := (json.getObjVal? "nat").isOk
  let nullable := (json.getObjVal? "nullable").isOk
  if name == api ++ "LeanSome" then
    let #[a] := args | throw s!"the type {name}"
    unless nullable && a.nullable do throw "LeanSome without '?' or of a type that is not nullable"
    return .option a
  let desc ← match name, args with
    | "kotlin.Int", #[] => pure (if nat then .fin (2 ^ 31) else .sint 32)
    | "kotlin.Long", #[] => pure (if nat then .fin (2 ^ 63) else .sint 64)
    | "java.math.BigInteger", #[] => pure (if nat then .nat else .int)
    | "kotlin.Byte", #[] => pure (.sint 8)
    | "kotlin.Short", #[] => pure (.sint 16)
    | "kotlin.UByte", #[] => pure (.uint 8)
    | "kotlin.UShort", #[] => pure (.uint 16)
    | "kotlin.UInt", #[] => pure (.uint 32)
    | "kotlin.ULong", #[] => pure (.uint 64)
    | "kotlin.Boolean", #[] => pure .bool
    | "kotlin.String", #[] => pure .string
    | "kotlin.Double", #[] => pure .float
    | "kotlin.Float", #[] => pure .float32
    | "kotlin.Unit", #[] => pure .unit
    | "kotlin.collections.List", #[a] => pure (.list a)
    | "kotlin.Pair", #[a, b] => pure (.prod a b)
    | name, args =>
      if name == api ++ "LeanChar" && args.isEmpty then pure .char
      else if name == api ++ "LeanBytes" && args.isEmpty then pure .bytes
      else if name == api ++ "LeanExcept" && args.size == 2 then pure (.except args[0]! args[1]!)
      else if types.contains name && args.isEmpty then
        let parts := name.splitOn "."
        pure (.named (".".intercalate parts.dropLast) parts.getLast!)
      else throw s!"the type {name}"
  if nat && !(desc matches .fin _ | .nat) then throw s!"@Nat {name}"
  return if nullable then .option desc else desc

/-- The qualified names that a file imports. The alias of each is `Lf_N<index>`. -/
private abbrev Names := StateM (Array String)

private def use (name : String) : Names String := do
  let i ← match (← get).findIdx? (· == name) with
    | some i => pure i
    | none => modifyGet fun names => (names.size, names.push name)
  return s!"Lf_N{i}"

/-- The aliases of the generated types in a type. -/
private def aliases (d : Desc) : Names (String → String → String) := do
  for t in d.named? do
    if let .named pkg ident := t then discard <| use s!"{pkg}.{ident}"
  let names ← get
  return fun pkg ident => s!"Lf_N{(names.findIdx? (· == s!"{pkg}.{ident}")).getD 0}"

private def typeOf (d : Desc) : Names String := return d.type (← aliases d)

private def array : String := "Lf_Array<Lf_Any?>"

/-- A function that evaluates a definition on the values of `args`, of which the type of a result is unknown. -/
private def specCall (specs : Array Spec) (name : String) (args : Array (Option Desc)) : Names String := do
  let missing := fun (reason : String) => s!"\{ _: {array} -> Lf_ModelTester.missing({quoteKotlin reason}) }"
  let some spec := specs.find? (·.lean == name.toName)
    | return missing s!"{name} is not a public function of a Lean block"
  let some call := spec.call? | return missing s!"{name} has effects"
  unless spec.params.size == args.size do
    return missing s!"{name} takes {spec.params.size} arguments, not {args.size}"
  let values ← (spec.params.zip args).zipIdx.mapM fun ((d, host?), i) => do
    match host?, d with
    -- Lean converts the natural number to the type of the argument.
    | some host@(.fin n), .nat | some host@(.fin n), .int =>
      let value := s!"a[{i}] as {← typeOf host}"
      return s!"Lf_BigInteger.valueOf({if n ≤ 2 ^ 31 then s!"({value}).toLong()" else value})"
    | _, _ => return s!"a[{i}] as {← typeOf d}"
  return s!"\{ {if values.isEmpty then "_" else "a"}: {array} -> {← use spec.facade}.{call}({joinArgs values}) }"

private def reference? (data : Json) (key : String) : Option String :=
  (data.getObjValAs? String key).toOption.filter (!·.isEmpty)

/-- The arguments of `ModelTester.check`, or the reason for which the tests cannot call the function. -/
private def check (found : Generated) (f : Embed.Function) : Except String (Names (Array String)) := do
  if let some error := reference? f.data "error" then throw error
  let host ← f.data.getObjVal? "host"
  let cannot := fun (reason : String) => s!"the random tests do not support {reason}"
  if let some error := reference? host "error" then throw (cannot error)
  let receiver? := (host.getObjVal? "receiver").toOption
  let mut params := #[]
  if let some type := receiver? then params := params.push ("this", ← (hostType found.types type).mapError cannot)
  for param in ← host.getObjValAs? (Array Json) "params" do
    params := params.push (← param.getObjValAs? String "name", ← (hostType found.types (← param.getObjVal? "type")).mapError cannot)
  let ensures ← ((f.data.getObjValAs? (Array Json) "ensures").toOption.getD #[]).mapM fun e =>
    return (← e.getObjValAs? String "label", ← e.getObjValAs? String "pred")
  let types := params.map (some ·.2)
  return do
    let inputs ← params.mapM fun (name, d) =>
      return s!"Lf_ModelInput({quoteKotlin name}, {d.codec (← aliases d)})"
    let values ← params.zipIdx.mapM fun ((_, d), i) => return s!"a[{i}] as {← typeOf d}"
    let target ← use f.id
    let call := if receiver?.isSome then s!"({values[0]!}).{target}({joinArgs (values.extract 1 values.size)})"
      else s!"{target}({joinArgs values})"
    let contract := fun (key : String) => match reference? f.data key with
      | some name => specCall found.specs name types
      | none => return "null"
    let head := #[quoteKotlin f.id, s!"Lf_arrayOf<Lf_ModelInput<*>>({joinArgs inputs})",
      s!"\{ {if values.isEmpty then "_" else "a"}: {array} -> {call} }", ← contract "requires", ← contract "refines"]
    let posts ← ensures.mapM fun (label, pred) =>
      return s!"Lf_ModelEnsure({quoteKotlin label}, {quoteKotlin pred}, {← specCall found.specs pred (types.push none)})"
    return head ++ posts

private def file (generatorVersion pkg : String) (found : Generated) (functions : Array Embed.Function) : String := Id.run do
  let mut names := #[]
  let mut tests := ""
  for (f, i) in functions.zipIdx do
    let head := s!"private fun test{i}(): Lf_Boolean"
    match check found f with
    | .error reason => tests := tests ++ "\n" ++ line 1 s!"{head} = Lf_ModelTester.reject({quoteKotlin f.id}, {quoteKotlin reason})"
    | .ok arguments =>
      let (arguments, used) := arguments.run names
      names := used
      tests := tests ++ "\n" ++ line 1 s!"{head} =" ++ line 2 "Lf_ModelTester.check(" ++
        String.join (arguments.toList.map fun a => line 3 (a ++ ",")) ++ line 2 ")"
  let header : Header := {lang := "kotlin", generator := generatorVersion, module? := some "LeanKotlinModel.Project"}
  let testing := ["ModelEnsure", "ModelInput", "ModelTester"].map fun n => (api ++ "testing." ++ n, n)
  let imports := Emit.imports ++ publicImports ++ testing ++ names.toList.zipIdx.map fun (name, i) => (name, s!"N{i}")
  return fileHead header pkg (suppressed ++ ["DEPRECATION"]) imports ++
    "internal object LeanfranModelTests {\n" ++
    line 1 "/** Runs the random tests of the functions, and prints the counterexamples to the standard error. */" ++
    line 1 "internal fun run(): Lf_Boolean {" ++ line 2 "var passed = true" ++
    String.join ((List.range functions.size).map fun i => line 2 s!"passed = test{i}() && passed") ++
    line 2 "return passed" ++ line 1 "}" ++ tests ++ "}\n"

/-- A file for each package with marked functions. -/
def files (generatorVersion : String) (scan : Scan) (summaries : Summaries) : Except String (Array ProjectFile) := do
  if scan.functions.isEmpty then return #[]
  let found ← read summaries
  let package := fun (f : Embed.Function) =>
    ((f.data.getObjVal? "host").toOption.bind fun host => (host.getObjValAs? String "package").toOption).getD ""
  (objFields (← scan.data.getObjVal? "tests")).mapM fun (pkg, dir) =>
    return {
      path := s!"{← dir.getStr?}/LeanfranModelTests.kt"
      text := file generatorVersion pkg found (scan.functions.filter (package · == pkg))}

end LeanKotlin.ModelTests
