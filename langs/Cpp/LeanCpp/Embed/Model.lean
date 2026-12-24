import LeanCpp.Embed.Scan
import LeanCpp.Verify.Translate

/-! The functions with `LEANFRAN_MODEL`: their obligations, their hashes and their Lean modules. -/

open Lean System
open Leanfran.Embed (Origin SourceError sha256)

namespace LeanCpp.Embed

structure ModelCheck where
  /-- `refines`, or the label of `ensures`. -/
  label : String
  predicate : String
  deriving Inhabited, BEq, ToJson

/-- The arguments of `LEANFRAN_MODEL`. -/
structure ModelSpec where
  /-- The block of the Lean names. -/
  block : String
  requires : Option String := none
  checks : Array ModelCheck := #[]
  deriving Inhabited, BEq, ToJson

private def validLabel (label : String) : Bool :=
  label.toList.head?.any Char.isLower && label.toList.all fun c => c.isLower || c.isDigit || c == '_'

private def validName (name : String) : Bool :=
  (name.splitOn ".").all fun part => part.toList.head?.any (fun c => c.isAlpha || c == '_' || c.toNat > 127) &&
    part.toList.all fun c => c.isAlphanum || c == '_' || c == '\'' || c == '?' || c == '!' || c.toNat > 127

/-- `blocks` are all blocks, and `own` those of the file of the macro. -/
def readModel (blocks own : Array String) (arguments : Array String) : Except String ModelSpec := do
  let mut spec := none
  let mut requires := none
  let mut checks : Array ModelCheck := #[]
  for argument in arguments do
    let expected := s!"expected LEANFRAN_MODEL(\"key=value\", ...), got '{argument}'"
    let key :: rest := argument.splitOn "=" | throw expected
    let value := "=".intercalate rest
    if value.isEmpty then throw expected
    let name := fun (value : String) => do
      unless validName value do throw s!"invalid Lean name '{value}' in {key}="
      return value
    match key with
    | "spec" =>
      if spec.isSome then throw "duplicate spec= in LEANFRAN_MODEL"
      spec := some value
    | "requires" =>
      if requires.isSome then throw "duplicate requires= in LEANFRAN_MODEL"
      requires := some (← name value)
    | "refines" => checks := checks.push {label := "refines", predicate := ← name value}
    | "ensures" =>
      let [label, predicate] := value.splitOn ":" | throw s!"expected ensures=<label>:<name>, got '{argument}'"
      unless validLabel label do
        throw s!"invalid ensures label '{label}'; expected lowercase letters, digits and underscores after a lowercase letter"
      if label == "refines" then throw "the ensures label 'refines' is reserved"
      checks := checks.push {label, predicate := ← name predicate}
    | _ => throw s!"unknown LEANFRAN_MODEL key '{key}'"
  if checks.isEmpty then throw "LEANFRAN_MODEL requires refines= or ensures="
  for (check, i) in checks.zipIdx do
    if (checks.extract 0 i).any (·.label == check.label) then
      throw s!"duplicate LEANFRAN_MODEL obligation '{check.label}'"
  match spec, own with
  | some block, _ =>
    unless blocks.contains block do throw s!"LEANFRAN_MODEL refers to unknown Lean block '{block}'"
    return {block, requires, checks}
  | none, #[block] => return {block, requires, checks}
  | none, _ => throw "LEANFRAN_MODEL needs spec=<block> unless the file has exactly one Lean block"

private def blocksOf (blocks : Array Block) (file : String) : Array String :=
  (blocks.filter (·.origin.file == file)).map (·.name)

/-- The Lean names that the functions refer to, for each block. The scan of the text alone finds them. -/
def specNames (sources : Sources) : Std.HashMap String (Array String) := Id.run do
  let mut found : Std.HashMap String (Array String) := {}
  for call in sources.models do
    let read := call.arguments >>= readModel (sources.blocks.map (·.name)) (blocksOf sources.blocks call.origin.file)
    let .ok spec := read | continue
    let names := spec.requires.toArray ++ spec.checks.map (·.predicate)
    found := found.insert spec.block (names.foldl (init := found.getD spec.block #[]) fun all name =>
      if all.contains name then all else all.push name)
  return found.map fun _ names => names.qsort (· < ·)

/-- How generated code calls a function that replaces its spec. -/
structure Host where
  /-- The header of the project, from its root. -/
  header : String
  params : Array String
  result : String
  deriving Inhabited, BEq, ToJson, FromJson

structure Model where
  id : String
  origin : Origin
  spec? : Except String ModelSpec
  hash : String := ""
  error? : Option SourceError := none
  function? : Option Verify.Function := none
  marked : Verify.Marked
  /-- The files of the definition and of the first header with a declaration, from the root of the project. -/
  definition : String := ""
  header : String := ""
  host? : Option Host := none
  deriving Inhabited

structure Models where
  /-- The functions with `LEANFRAN_MODEL`, in the order of their names. -/
  models : Array Model := #[]
  /-- The functions with a translation, each after those that it calls. -/
  functions : Array Verify.Function := #[]
  deriving Inhabited

def Model.data (m : Model) : Json := (m.host?.map toJson).getD (Json.mkObj [])

def Model.labels (m : Model) : Array String :=
  match m.spec? with
  | .ok spec => spec.checks.map (·.label)
  | .error _ => #["model"]

/-! ## Runs of the translator -/

/-- At most four compilers run at the same time. -/
private def inParallel (items : Array α) (run : α → IO β) : IO (Array β) := do
  let next ← IO.mkRef 0
  let results ← IO.mkRef (#[] : Array (Nat × Except IO.Error β))
  let rec worker (fuel : Nat) : IO Unit := do
    let fuel + 1 := fuel | return
    let i ← next.modifyGet fun i => (i, i + 1)
    let some item := items[i]? | return
    let result ← (run item).toBaseIO
    results.modify (·.push (i, result))
    worker fuel
  let workers ← (Array.range (min 4 items.size)).mapM fun _ => IO.asTask (worker (items.size + 1)) .dedicated
  for task in workers do IO.ofExcept (← IO.wait task)
  ((← results.get).qsort fun a b => a.1 < b.1).mapM fun (_, result) => IO.ofExcept result

private def distinct [BEq α] (items : Array α) : Array α :=
  items.foldl (init := #[]) fun all item => if all.contains item then all else all.push item

/-- The error of a compiler: its first line with a place in the project, or the text at `origin`. -/
private def sourceError (root : FilePath) (origin : Origin) (text : String) : SourceError := Id.run do
  for line in text.splitOn "\n" do
    let file :: row :: column :: rest := line.splitOn ":" | continue
    let (some row, some column) := (row.toNat?, column.toNat?) | continue
    let message := (":".intercalate rest).trimAscii.toString
    let some kind := ["error: ", "fatal error: "].find? (message.startsWith ·) | continue
    let some file := if (FilePath.mk file).isAbsolute then Leanfran.Embed.relativeTo root file else some file | continue
    let message := (message.drop kind.length).toString
    let hint := if message.startsWith "'leanfran/" && message.endsWith "file not found" then
      "; add the include directory of leanfran-cpp to 'cxxflags' of [embed.cpp]" else ""
    return {file, line := row, column, message := message ++ hint}
  return {file := origin.file, line := origin.line, column := origin.column, message := text.trimAscii.toString}

private def isUndefined (reason : String) : Bool := reason.endsWith Verify.undefinedReason

/-- `functions` with each one after those that it calls. -/
private def ordered (functions : Std.HashMap String Verify.Function) : Array Verify.Function := Id.run do
  let mut pending := functions.toArray.map (·.2) |>.qsort (·.id < ·.id)
  let mut done : Std.HashSet String := {}
  let mut result := #[]
  for _ in [0:pending.size] do
    let ready := pending.filter fun f => f.dependencies.all fun d => done.contains d || !functions.contains d
    if ready.isEmpty then break
    for f in ready do done := done.insert f.id
    result := result ++ ready
    pending := pending.filter (!done.contains ·.id)
  return result ++ pending

private partial def closure (functions : Std.HashMap String Verify.Function) (id : String) (seen : Array String := #[]) :
    Array String :=
  if seen.contains id then seen
  else (functions[id]?.map (·.dependencies)).getD #[] |>.foldl (init := seen.push id) fun seen d => closure functions d seen

private def blockClosure (blocks : Array Block) (name : String) : Array Block := Id.run do
  let mut pending := #[name]
  let mut found : Array Block := #[]
  while let some next := pending.back? do
    pending := pending.pop
    if found.any (·.name == next) then continue
    let some block := blocks.find? (·.name == next) | continue
    found := found.push block
    pending := pending ++ block.uses
  return found.qsort (·.name < ·.name)

/-- The results for one function of all translation units. A header may declare a function that one of them defines. -/
private def merge (root : FilePath) (blocks : Array Block) (outputs : Array Verify.Output) : IO Models := do
  let relative := fun (path : FilePath) => (Leanfran.Embed.relativeTo root path).getD path.toString
  let mut functions : Std.HashMap String Verify.Function := {}
  let mut different : Std.HashSet String := {}
  for f in outputs.flatMap (·.functions) do
    match functions[f.id]? with
    | some known => if known.hash != f.hash then different := different.insert f.id
    | none => functions := functions.insert f.id f
  let problems := outputs.flatMap (·.unextracted)
  let marked := outputs.flatMap (·.marked)
  let ids := distinct (marked.map (·.id))
  let mut models := #[]
  for id in ids.qsort (· < ·) do
    let all := marked.filter (·.id == id)
    let found? := functions[id]?
    let isReal := fun (reason : String) => found?.isNone || !isUndefined reason
    let own := (problems.filter (·.1 == id)).map (·.2)
    -- The other problems of a function say more than the one that a header alone has.
    let problem? := own.find? (!isUndefined ·.reason) <|> own.find? (isReal ·.reason)
    let problem? := problem? <|> do
      let other ← (closure functions id).find? different.contains
      let f ← found?
      let text := if other == id then "the" else s!"calls {other}, whose"
      return {position := f.position, reason := s!"{text} definition differs between the translation units"}
    let signature := (all.find? (·.signature.toOption.isSome)).getD <|
      (all.find? fun m => match m.signature with | .error e => !isUndefined e | _ => false).getD all[0]!
    let position := match problem?, found? with
      | none, some f => f.position
      | some p, _ => p.position
      | none, none => signature.position
    let origin : Origin := {file := relative position.file, line := position.line, column := position.column}
    let read := fun (mark : FilePath × Lex.Call) => do
      readModel (blocks.map (·.name)) (blocksOf blocks (relative mark.1)) (← modelArguments mark.2)
    let calls := all.flatMap (·.marks) |>.foldl (init := (#[] : Array (FilePath × Lex.Call))) fun calls mark =>
      if calls.any fun c => c.1 == mark.1 && c.2.start == mark.2.start then calls else calls.push mark
    let spec? : Except String ModelSpec := do
      let specs ← calls.mapM read
      let some first := specs[0]? | throw "expected LEANFRAN_MODEL"
      unless specs.all (· == first) do throw "the declarations of the function have different LEANFRAN_MODEL arguments"
      return first
    let reason? : Option String := match problem?, spec? with
      | _, .error message => some message
      | some problem, _ =>
        -- The row of a marked function has its own reason.
        let callee? := match problem.reason.splitOn ", which is unextracted" with
          | [head, _] => ids.find? fun other => head == s!"calls {other}"
          | _ => none
        some <| (callee?.map fun c =>
          if functions.contains c then s!"calls {c}, which another source defines"
          else s!"calls {c}, which is unextracted").getD problem.reason
      | none, .ok _ => none
    let error? := reason?.map fun message =>
      ({file := origin.file, line := origin.line, column := origin.column, message} : SourceError)
    let host? : Option Host := do
      guard reason?.isNone
      let spec ← spec?.toOption
      let s ← signature.signature.toOption
      guard (s.separate && s.noexcept && spec.requires.isNone && !s.params.isEmpty)
      guard (spec.checks.any (·.label == "refines"))
      return {header := relative (← s.header?), params := s.params.map (·.2.global), result := s.result.global}
    let specBlocks := match spec? with
      | .ok spec => blockClosure blocks spec.block
      | .error _ => #[]
    let hash := sha256 (Json.compress (.arr #[toJson id,
      match spec? with | .ok spec => toJson spec | .error message => toJson message,
      toJson (specBlocks.map fun b => (b.name, b.uses, b.text)),
      if problem?.isSome then .null
      else toJson (((closure functions id).filterMap fun d => functions[d]?.map fun f => (d, f.hash)).qsort (·.1 < ·.1))]))
    models := models.push {
      id, origin, spec?, hash, error?, marked := signature, host?
      definition := relative signature.position.file
      header := ((signature.signature.toOption.bind (·.header?)).map relative).getD ""
      function? := if problem?.isSome then none else found?}
  return {models, functions := ordered functions}

/-- The blocks that import the models, and those that use them. -/
private def lateBlocks (blocks : Array Block) : Array String := Id.run do
  let mut late := (blocks.filter (·.needsModels)).map (·.name)
  for _ in blocks do
    for b in blocks do
      if !late.contains b.name && b.uses.any late.contains then late := late.push b.name
  return late

/-- Runs `action` with a directory of empty headers of the blocks that need the models and have no generated header yet.
    The source of such a block includes its header, and must be translated first. -/
private def withPlaceholders (root : FilePath) (config : Config) (blocks : Array Block)
    (action : Option FilePath → IO α) : IO α := do
  let missing ← (lateBlocks blocks).filterM fun name =>
    return !(← (root / config.outputDir / s!"{name}.hpp").pathExists)
  if missing.isEmpty then return ← action none
  IO.FS.withTempDir fun dir => do
    for name in missing do IO.FS.writeFile (dir / s!"{name}.hpp") "#pragma once\n"
    action (some dir)

/-- Translates the functions of the project. The directories `generated` have newer headers of the blocks than the
    output directory. An error of a source is a result, and an error of the environment is an exception. -/
def discover (root : FilePath) (config : Config) (sources : Sources) (generated : Array FilePath := #[]) :
    IO (Except SourceError Models) := do
  let some first := sources.model? | return .ok {}
  let root ← Clang.realPath root
  withPlaceholders root config sources.blocks fun placeholders? => do
  let settings : Clang.Settings := {
    clang := config.clang, cxxflags := config.cxxflags
    compileCommands? := if config.compileCommands == "compile_commands.json" then none else some config.compileCommands
    before := generated.flatMap fun path => #["-I", path.toString]
    after := #["-idirafter", (root / config.outputDir).toString] ++
      (placeholders?.toArray.flatMap fun dir => #["-idirafter", dir.toString])}
  unless ← Clang.found settings do
    throw <| IO.userError s!"LEANFRAN_MODEL needs {config.clang}, which does not run; set 'clang' of [embed.cpp]"
  let all ← filesFor root (root / config.outputDir) config.sources
  let marked := all.filter fun path => sources.models.any (·.origin.file == (Leanfran.Embed.relativeTo root path).getD "")
  let translate : IO (Array Verify.Output) := do
    let database? ← Clang.readDatabase root settings
    let run := fun (files : Array FilePath) =>
      inParallel files fun file => Verify.translateFile root file settings database? all
    -- A source can define the functions that a header marks.
    let units := if marked.any Verify.isHeader then all.filter (!Verify.isHeader ·) else marked
    let outputs ← run units
    let covered := outputs.flatMap (·.files)
    return outputs ++ (← run (marked.filter fun path => Verify.isHeader path && !covered.contains path))
  match ← translate.toBaseIO with
  | .ok outputs => return .ok (← merge root sources.blocks outputs)
  | .error error => return .error (sourceError root first (toString error))

/-! ## Lean modules -/

private def leanName (name : String) : String :=
  "_root_." ++ ".".intercalate ((name.splitOn ".").map fun part => s!"«{part}»")

/-- The name without `«»` where Lean needs none. -/
private def plainName (name : String) : String :=
  let parts := ((name.replace "«" "").replace "»" "").splitOn "."
  ".".intercalate (parts.map fun part => (Name.mkSimple part).toString)

private def obligations (spec : ModelSpec) (f : Verify.Function) : String := Id.run do
  let args := String.join (f.params.toList.map (" " ++ ·.lean))
  let binders := String.join (f.params.toList.map fun p => s!" ({p.lean} : {p.boundary})")
  let quantified := if f.params.isEmpty then "" else s!"∀{binders}, "
  let requires := match spec.requires with
    | some name => s!"{leanName name}{args} = true → "
    | none => ""
  let call := s!"_root_.{f.lean}{args}"
  let mut text := ""
  for check in spec.checks do
    let predicate := s!"{leanName check.predicate}{args}"
    let prop :=
      if check.label == "refines" then
        if f.fallible then s!"{call} = _root_.Except.ok ({predicate})" else s!"{call} = {predicate}"
      else if f.fallible then s!"∃ «r#1», {call} = _root_.Except.ok «r#1» ∧ {predicate} «r#1» = true"
      else s!"{predicate} ({call}) = true"
    text := text ++ s!"abbrev {f.lean}.obligation.«{check.label}» : Prop :=\n  {quantified}{requires}{prop}\n"
  return text

/-- The module of the translated functions, which the module of each block imports. No block has this name. -/
private def functionsModule : String := "LeanCppModel.Shared.Functions"

private def modelModule (module text : String) (parts : Array Leanfran.Embed.ModelPart) (tail : String := "") :
    Leanfran.Embed.ModelModule := {
  module, path := module.replace "." "/" ++ ".lean", text, parts, tail
  functions := distinct (parts.flatMap (·.functions))}

/-- `LeanCppModel.<block>` has the obligations of the functions with specs of the block. Lean rejects a part without the
    functions that do not need it. -/
def translation (all : Models) : Leanfran.Embed.Translation := Id.run do
  let functions : Std.HashMap String Verify.Function := .ofList (all.functions.toList.map fun f => (f.id, f))
  let reach : Std.HashMap String (Array String) := .ofList (all.models.toList.map fun m => (m.id, closure functions m.id))
  let accepted := all.models.filter (·.error?.isNone)
  let mut parts := #[]
  for f in all.functions do
    let users := (accepted.filter fun m => reach[m.id]!.contains f.id).map (·.id)
    unless users.isEmpty do parts := parts.push {text := f.source ++ "\n", functions := users}
  let mut modules := #[]
  unless parts.isEmpty do
    let empty := Verify.emitModule #[]
    let tail := "end LeanCppModel\n"
    modules := modules.push (modelModule functionsModule (empty.dropEnd tail.length).toString parts tail)
  let mut blocks : Array (String × Array Leanfran.Embed.ModelPart) := #[]
  for m in accepted do
    let (.ok spec, some f) := (m.spec?, m.function?) | continue
    let part := {text := obligations spec f, functions := #[m.id]}
    match blocks.findIdx? (·.1 == spec.block) with
    | some i => blocks := blocks.modify i fun (name, parts) => (name, parts.push part)
    | none => blocks := blocks.push (spec.block, #[part])
  blocks := blocks.qsort (·.1 < ·.1)
  for (block, own) in blocks do
    modules := modules.push (modelModule s!"LeanCppModel.{block}"
      s!"import {functionsModule}\nimport LeanCppEmbed.{block}\n\n" own)
  let aggregates := if blocks.isEmpty then #[] else
    #[modelModule "LeanCppModels" (String.join (blocks.toList.map fun (block, _) => s!"import LeanCppModel.{block}\n")) #[]]
  let translated := all.models.map fun m => ({
    id := m.id
    model := (m.function?.map (plainName ·.lean)).getD (plainName ("LeanCppModel." ++ m.id.replace "::" "."))
    dependencies := (reach[m.id]!).filter fun d => d != m.id && all.models.any (·.id == d)
    csimp := match m.host?, m.spec? with
      | some _, .ok spec => (spec.checks.filter (·.label == "refines")).map fun check =>
        {label := check.label, spec := check.predicate, extern := s!"cpp:{m.id}"}
      | _, _ => #[]
    error := m.error?, data := m.data} : Leanfran.Embed.TranslatedFunction)
  return {modules, aggregates, functions := translated}

end LeanCpp.Embed
