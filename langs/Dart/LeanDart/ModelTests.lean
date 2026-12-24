import LeanDart.Generate
import Leanfran.Embed.Types

/-! The libraries `leanfran_model_tests.dart`, which compare the marked functions with their Lean definitions for random
inputs. The scan reads the types of the functions from the sources, so no translation is necessary. `Function.apply` calls
both sides, so that one of other types leaves the library valid, and its test fails. -/

open Lean Leanfran Leanfran.Embed

namespace LeanDart.ModelTests

open Emit (joinArgs line quoteDart)

/-- The name of the generated libraries without `.dart`. -/
def stem : String := "leanfran_model_tests"

/-- A public function of a block. -/
private structure Spec where
  block : String
  lean : Name
  facade : String
  /-- The function that runs the Lean definition, unless the definition has effects. -/
  call? : Option String
  params : Array Desc

private def readSpecs (summaries : Summaries) : Except String (Array Spec) := do
  let mut specs := #[]
  for (block, data) in summaries do
    let facade ← data.getObjValAs? String "facade"
    for f in ← data.getObjValAs? (Array Json) "public" do
      specs := specs.push {
        block, facade, lean := (← f.getObjValAs? String "lean").toName
        call? := (f.getObjValAs? String "spec").toOption
        params := (f.getObjValAs? (Array Desc) "params").toOption.getD #[]}
  return specs

/-- The names and the marks of a type. The scan puts spaces between them. -/
private def typeTokens (type : String) : List String := Id.run do
  let mut out := #[]
  let mut word := ""
  for c in type.toList do
    if c.isAlphanum || c == '_' || c == '$' then word := word.push c
    else
      unless word.isEmpty do out := out.push word
      word := ""
      unless c.isWhitespace do out := out.push c.toString
  return (if word.isEmpty then out else out.push word).toList

/-- A type of a parameter, with the prefix `$lf` for `LeanPair` and `LeanUnit`, and its sampler. -/
private structure Sampled where
  type : String
  sampler : String
  nullable : Bool := false

private partial def readType (tokens : List String) : Option (Sampled × List String) := do
  let samplers := "$test.Samplers."
  let (type, rest) ← match tokens with
    | "int" :: rest => some ({type := "$c.int", sampler := samplers ++ "integer"}, rest)
    | "BigInt" :: rest => some ({type := "$c.BigInt", sampler := samplers ++ "bigInt"}, rest)
    | "bool" :: rest => some ({type := "$c.bool", sampler := samplers ++ "boolean"}, rest)
    | "String" :: rest => some ({type := "$c.String", sampler := samplers ++ "string"}, rest)
    | "LeanUnit" :: rest => some ({type := "$lf.LeanUnit", sampler := samplers ++ "unit"}, rest)
    | "List" :: "<" :: rest => do
      let (item, rest) ← readType rest
      let ">" :: rest := rest | none
      some ({type := s!"$c.List<{item.type}>", sampler := s!"{samplers}list<{item.type}>({item.sampler})"}, rest)
    | "LeanPair" :: "<" :: rest => do
      let (a, rest) ← readType rest
      let "," :: rest := rest | none
      let (b, rest) ← readType rest
      let ">" :: rest := rest | none
      let type := s!"$lf.LeanPair<{a.type}, {b.type}>"
      some ({type, sampler := s!"{samplers}pair<{a.type}, {b.type}, {type}>({a.sampler}, {b.sampler}, " ++
        "$lf.LeanPair.new, (p) => (p.fst, p.snd))"}, rest)
    -- The prefix of an import.
    | _ :: "." :: rest => readType rest
    | _ => none
  match rest with
  | "?" :: rest =>
    return ({type := type.type ++ "?", sampler := s!"{samplers}nullable<{type.type}>({type.sampler})", nullable := true}, rest)
  | _ => return (type, rest)

/-- The kind of a parameter that stands for a natural number. -/
private inductive NatKind where
  | none | int | big
  deriving BEq

private structure Input where
  name : String
  sampler : String
  nat : NatKind

private def readInput (json : Json) : Except String Input := do
  let name ← json.getObjValAs? String "name"
  let type ← json.getObjValAs? String "type"
  unless (← json.getObjValAs? String "kind") == "positional" do throw s!"the optional or named parameter {name}"
  if ← json.getObjValAs? Bool "nat" then
    match typeTokens type with
    | ["int"] => return {name, sampler := "$test.Samplers.naturalInteger", nat := .int}
    | ["BigInt"] => return {name, sampler := "$test.Samplers.natural", nat := .big}
    | _ => throw s!"@leanNat {type}"
  if type.isEmpty then throw s!"the parameter {name} without a type"
  let some (sampled, []) := readType (typeTokens type) | throw s!"the type {type}"
  return {name, sampler := sampled.sampler, nat := .none}

/-- The libraries that a file imports, each with its functions or classes. The one at the position `n` has the prefix
    `$m<n>`. -/
private abbrev Libraries := StateM (Array (String × Array String))

private def use (uri name : String) : Libraries String := do
  let i ← match (← get).findIdx? (·.1 == uri) with
    | some i => pure i
    | none => modifyGet fun libraries => (libraries.size, libraries.push (uri, #[]))
  modify (·.modify i fun (uri, names) => (uri, if names.contains name then names else names.push name))
  return s!"$m{i}.{name}"

/-- Whether the library `source` can import `target`. A library in `lib` cannot import one outside of it. -/
private def canImport (source target : String) : Bool := !source.startsWith "lib/" || target.startsWith "lib/"

/-- What a definition takes after the values of the inputs. A `natural` result is a `BigInt` with `@leanNat`. -/
private inductive Result where
  | none | any | natural
  deriving BEq

/-- A function that evaluates a definition on the values of `inputs` and `result`. A definition that takes a natural number
    does not hold for a negative result. -/
private def specCall (scan : Scan) (specs : Array Spec) (path reference : String) (inputs : Array Input)
    (boolean : Bool := false) (result : Result := .none) : Libraries String := do
  let missing := fun (reason : String) => s!"(_) => throw {quoteDart reason}"
  let block := (reference.splitOn ".").headD ""
  let name := (reference.drop (block.length + 1)).toString
  let some spec := specs.find? fun s => s.block == block && s.lean == name.toName
    | return missing s!"{name} is not a public function of the Lean block {block}"
  let output? : Option Embed.Output := (scan.blocks.find? (·.name == block)).map (·.output)
  let some (.file output) := output?
    | return missing s!"no library of the Lean block {block}"
  let some call := spec.call? | return missing s!"{name} has effects"
  let size := inputs.size + if result == .none then 0 else 1
  unless spec.params.size == size do
    return missing s!"{name} takes {spec.params.size} arguments, not {size}"
  unless canImport path output do return missing s!"the Lean block {block} is not in lib"
  let values := (spec.params.zipIdx).map fun (d, i) =>
    -- Lean converts the natural number to the type of the argument.
    if (inputs[i]?.any (·.nat == .int)) && (d == .nat || d == .int) then s!"$c.BigInt.from(a[{i}] as $c.int)"
    else s!"a[{i}]"
  let function := s!"{← use (relativeUri path output) spec.facade}.{call}"
  let call := s!"$c.Function.apply({function}, [{joinArgs values}])"
  if result == .natural && spec.params.back? == some .nat then
    return s!"(a) => !(a[{inputs.size}] as $c.BigInt).isNegative && ({call} as $c.bool)"
  return s!"(a) => {call}{if boolean then " as $c.bool" else ""}"

/-- The arguments of `ModelTester.check`, or the reason for which the tests cannot call the function. -/
private def check (scan : Scan) (specs : Array Spec) (path : String) (f : Embed.Function) :
    Except String (Libraries (Array String)) := do
  if let .ok error := f.data.getObjValAs? String "error" then throw error
  let cannot := fun (reason : String) => s!"the random tests do not support {reason}"
  let name ← f.data.getObjValAs? String "name"
  let file ← f.data.getObjValAs? String "file"
  if name.startsWith "_" then throw (cannot "a private function")
  let inputs ← (← f.data.getObjValAs? (Array Json) "parameters").mapM fun p => (readInput p).mapError cannot
  let contract ← f.data.getObjVal? "contract"
  let result := match f.data.getObjValAs? Bool "result_nat", f.data.getObjValAs? String "result" with
    | .ok true, .ok type => if typeTokens type == ["BigInt"] then Result.natural else .any
    | _, _ => .any
  let ensures ← (← contract.getObjValAs? (Array Json) "ensures").mapM fun e =>
    return (← e.getObjValAs? String "label", ← e.getObjValAs? String "predicate")
  return do
    let host ← use (relativeUri path file) name
    let mut arguments := #[quoteDart f.id,
      s!"[{joinArgs (inputs.map fun i => s!"$test.ModelInput({quoteDart i.name}, {i.sampler})")}]",
      s!"(a) => $c.Function.apply({host}, a)"]
    if let .ok requires := contract.getObjValAs? String "requires" then
      arguments := arguments.push s!"requires: {← specCall scan specs path requires inputs true}"
    if let .ok refines := contract.getObjValAs? String "refines" then
      arguments := arguments.push s!"refines: {← specCall scan specs path refines inputs}"
    let posts ← ensures.mapM fun (label, predicate) => do
      let name := (predicate.drop (((predicate.splitOn ".").headD "").length + 1)).toString
      return s!"$test.ModelEnsure({quoteDart label}, {quoteDart name}, {← specCall scan specs path predicate inputs true result})"
    return if posts.isEmpty then arguments else arguments.push s!"ensures: [{joinArgs posts}]"

private def source (generatorVersion : String) (scan : Scan) (specs : Array Spec) (path : String)
    (functions : Array Embed.Function) : String := Id.run do
  let mut libraries := #[]
  let mut tests := #[]
  for (f, i) in functions.zipIdx do
    let body ← match check scan specs path f with
      | .error reason => pure (line 2 s!"return tester.reject({quoteDart f.id}, {quoteDart reason});")
      | .ok arguments =>
        let (arguments, used) := arguments.run libraries
        libraries := used
        pure (line 2 "return tester.check(" ++ String.join (arguments.toList.map fun a => line 3 (a ++ ",")) ++ line 2 ");")
    tests := tests.push (line 1 s!"static $c.bool _test{i}($test.ModelTester tester) \{" ++ body ++ line 1 "}")
  let run := line 1 "/// Runs the random tests of the functions, and prints the counterexamples." ++
    line 1 "static $c.bool run() {" ++ line 2 "return $test.ModelTester().all([" ++
    String.join ((List.range functions.size).map fun i => line 3 s!"_test{i},") ++ line 2 "]);" ++ line 1 "}"
  let body := "abstract final class LeanfranModelTests {\n" ++ "\n".intercalate (run :: tests.toList) ++ "}\n"
  let hosts := libraries.toList.zipIdx.map fun ((uri, names), i) =>
    s!"import {quoteDart uri} as $m{i} show {joinArgs (names.qsort (· < ·))};\n"
  return Emit.library generatorVersion `LeanDartModel.Project <|
    Emit.imports [("dart:core", "$c")] body ++
      Emit.imports [("package:leanfran/leanfran.dart", "$lf"), ("package:leanfran/testing.dart", "$test")] body ++
      (if hosts.isEmpty then "" else String.join hosts ++ "\n") ++ body

/-- A library for each directory with marked functions. -/
def files (generatorVersion : String) (scan : Scan) (summaries : Summaries) : Except Failure (Array ProjectFile) := do
  if scan.functions.isEmpty then return #[]
  let invalid := fun (e : String) => Failure.environment s!"unexpected scan or summary: {e}"
  let specs ← (readSpecs summaries).mapError invalid
  let mut paths : Array String := #[]
  let mut found : Array (Array Embed.Function) := #[]
  for f in scan.functions do
    let file ← (f.data.getObjValAs? String "file").mapError invalid
    let dir := ((System.FilePath.mk file).parent.getD "").toString
    let path := (if dir.isEmpty then "" else dir ++ "/") ++ s!"_lean/{stem}.dart"
    match paths.findIdx? (· == path) with
    | some i => found := found.modify i (·.push f)
    | none =>
      paths := paths.push path
      found := found.push #[f]
  for path in paths do
    let holds := fun (b : Block) => match b.output with
      | .file output => output == path
      | .dir _ => false
    if let some block := scan.blocks.find? holds then
      throw (.content s!"{path} has the random tests of the functions; rename the Lean block {block.name}")
  return (paths.zip found).map fun (path, functions) => {path, text := source generatorVersion scan specs path functions}

end LeanDart.ModelTests
