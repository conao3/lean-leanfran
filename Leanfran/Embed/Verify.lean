import Leanfran.Embed.Sync
import Leanfran.Embed.Models

open Lean System

namespace Leanfran.Embed.Verify

open Models (imports lake lakeOutput proofOutput)

private def removeTree (path : FilePath) : IO Unit := do
  if ← path.isDir then IO.FS.removeDirAll path
  else if ← path.pathExists then IO.FS.removeFile path

private def removeModules (ctx : Context) (dir : FilePath) (top : String) (kept : Std.HashSet String) : IO Unit := do
  let source := dir / top
  let files ← if ← source.isDir then source.walkDir else pure #[source]
  let isKept := fun (path : FilePath) => (relativeTo dir path).any kept.contains
  unless files.any isKept do
    let build := ctx.workspace / ".lake" / "build"
    for path in [source, build / "lib" / "lean" / top, build / "ir" / top] do removeTree path
    return
  for path in files do
    unless path.extension == some "lean" && !isKept path do continue
    IO.FS.removeFile path
    if let some relative := relativeTo dir path then Workspace.removeArtifacts ctx relative

private def mergeFunctions (saved : Option LockSection) (scan : Scan) (current : Option LockSection) : Option LockSection :=
  let kept := ((saved.map (·.functions)).getD #[]).filter (!inScope scan.scope ·.source)
  match current with
  | some c =>
    let kept := if saved.any (·.inputs == c.inputs) then
        kept.filter fun k => !c.functions.any (·.id == k.id)
      else #[]
    some {c with functions := (kept ++ c.functions).qsort (·.id < ·.id)}
  | none => if kept.isEmpty then none else saved.map ({· with functions := kept})

def merge (saved : Option LockSection) (scan : Scan) (current : Option LockSection) (inputs : LockInputs)
    (blocks : Array LockBlock) (theorems : Array LockTheorem) : Option LockSection :=
  let functions := mergeFunctions saved scan current
  let keptBlocks := ((saved.bind (·.blocks?)).getD #[]).filter fun b =>
    !inScope scan.scope b.source && !scan.blocks.any (·.name == b.name)
  let blocks := (keptBlocks ++ blocks).qsort (·.name < ·.name)
  if functions.isNone && blocks.isEmpty then none
  else
    let keptTheorems := ((saved.map (·.theorems)).getD #[]).filter fun t => keptBlocks.any (·.name == t.block)
    some {functions.getD {inputs} with
      blocks? := some blocks
      theorems := (keptTheorems ++ theorems).qsort LockTheorem.before}

private def judgementLine (backend : Backend) (ctx : Context) (scan : Scan) (function? : Option Function)
    (o : LockObligation) (column : Nat) : IO String := do
  if o.file.isEmpty || o.line == 0 then
    let some f := function? | return s!"error: {o.detail}"
    return s!"{← display ctx.root f.origin.file}:{f.origin.line}:{f.origin.column}: error: {o.detail}"
  if o.file.startsWith "Proofs/" then return s!"lean/{o.file}:{o.line}:{column}: error: {o.detail}"
  Diagnostics.remapLine ctx.root ctx.workspace backend.columnUnit scan.blocks scan.workspace
    s!"{o.file}:{o.line}:{column}: error: {o.detail}"

private def proofPath (mod : String) : FilePath := "/".intercalate (mod.splitOn ".") ++ ".lean"

/-- `modules` with each module after those that it imports. -/
private def inOrder (imports : Std.HashMap String (Array String)) (modules : Array String) : Array String := Id.run do
  let mut ordered : Array String := #[]
  for _ in modules do
    for mod in modules do
      let ready := (imports[mod]?.getD #[]).all fun i => i == mod || !modules.contains i || ordered.contains i
      if ready && !ordered.contains mod then ordered := ordered.push mod
  return ordered

/-- Whether the Lean text has the name, not as a part of a longer name. -/
private def mentions (text name : String) : Bool :=
  let isPart := fun (c : Char) => c.isAlphanum || c == '_' || c == '\'' || c == '!' || c == '?'
  let parts := ((text.replace "«" "").replace "»" "").splitOn name
  (parts.zip (parts.drop 1)).any fun (before, after) =>
    !before.toList.getLast?.any isPart && !after.toList.head?.any isPart

/-- Writes the aggregates with the imports of `built`, and returns the modules of those that import any. -/
private def writeAggregates (backend : Backend) (ctx : Context) (translation : Translation) (built : Std.HashSet String) :
    ExceptT Failure IO (Array String) := do
  let mut modules : Array String := #[]
  for a in translation.aggregates do
    Sync.ofIO (Project.checkFile ctx.workspace a.path)
    let lines := (a.text.splitOn "\n").filter fun line =>
      !line.startsWith "import " || built.contains (line.drop "import ".length).trimAscii.toString
    unless lines.any (·.startsWith "import ") do
      if ← (ctx.workspace / a.path).pathExists then IO.FS.removeFile (ctx.workspace / a.path)
      Workspace.removeArtifacts ctx (Workspace.modelPath backend a.path)
      continue
    discard <| writeChanged (ctx.workspace / a.path) ("\n".intercalate lines)
    modules := modules.push a.module
  return modules

/-- The trace that Lake writes when it builds the module at `relative`. -/
private def traceOf (ctx : Context) (relative : FilePath) : IO (Option String) := do
  let path := ctx.workspace / ".lake" / "build" / "lib" / "lean" / relative.withExtension "trace"
  return (← (IO.FS.readFile path).toBaseIO).toOption

/-- Builds the models, the aggregates and the proofs that `candidates` selects from the built modules in one run of
    Lake. `none` if Lean rejects any of them. The aggregates and `proofs` then have the artifacts from before, so that
    a build in stages prints the same messages as without this one. -/
private def buildAtOnce (backend : Backend) (ctx : Context) (translation : Translation) (proofs : Array String)
    (candidates : Std.HashSet String → Array String) :
    ExceptT Failure IO (Option (Std.HashSet String × Array String)) := do
  Sync.ofIO (Workspace.writeModels backend ctx translation translation.modules)
  let models := translation.modules.map (·.module)
  let aggregates ← writeAggregates backend ctx translation (.ofList models.toList)
  let built : Std.HashSet String := .ofList (models ++ aggregates).toList
  let candidates := candidates built
  if ([models, aggregates, candidates].filter (!·.isEmpty)).length < 2 then return none
  let paths := translation.aggregates.map (FilePath.mk <| Workspace.modelPath backend ·.path) ++ proofs.map proofPath
  let before ← paths.mapM fun path => return (path, ← traceOf ctx path)
  let (code, _) ← lake ctx (#["build"] ++ (models ++ aggregates ++ candidates).map (s!"+{·}"))
  if code == 0 then return some (built, aggregates ++ candidates)
  for (path, trace) in before do
    unless (← traceOf ctx path) == trace do Workspace.removeArtifacts ctx path
  return none

structure Outcome where
  code : UInt32
  section? : Option LockSection
  translation? : Option (Scan × Translation) := none

def obligations (backend : Backend) (ctx : Context) (state : backend.State) (scan : Scan) (synced : Sync.Result)
    (require json : Bool) : ExceptT Failure IO Outcome := do
  if scan.functions.isEmpty then
    return {code := 0, section? := none}
  let translation ← Sync.translate backend ctx state scan synced
  let proofs ← Sync.ofIO (proofSources ctx.root)
  let dir := ctx.workspace / backend.verificationDir
  let kept : Std.HashSet String := .ofList <| scan.blocks.toList.map (·.path) ++
    (scan.workspace ++ backend.supportFiles).toList.map (·.path) ++
    (translation.modules ++ translation.aggregates).toList.map (Workspace.modelPath backend ·.path) ++
    proofs.toList.map fun (mod, _, _) => (proofPath mod).toString
  let tops := (translation.modules ++ translation.aggregates).filterMap fun m =>
    ((Workspace.modelPath backend m.path).splitOn "/").head?
  for top in tops.toList.eraseDups ++ ["Proofs"] do
    removeModules ctx dir top kept
  for (mod, _, text) in proofs do
    let rel := match relativeTo ctx.workspace (dir / proofPath mod) with
      | some rel => rel
      | none => (backend.verificationDir / proofPath mod).toString
    Sync.ofIO (Project.checkFile ctx.workspace rel)
    discard <| writeChanged (dir / proofPath mod) text
  let functions : Std.HashMap String Function := .ofList (scan.functions.toList.map fun f => (f.id, f))
  let translated : Std.HashMap String TranslatedFunction :=
    .ofList (translation.functions.toList.map fun f => (f.id, f))
  let mut errors : Std.HashMap String SourceError := {}
  for f in scan.functions do
    match translated[f.id]? with
    | none => errors := errors.insert f.id {f.origin with message := "not translated"}
    | some t =>
      if let some error := t.error then errors := errors.insert f.id error
  let outputs : Std.HashSet String := .ofList ((translation.modules ++ translation.aggregates).toList.map (·.module))
  let proofImports : Std.HashMap String (Array String) :=
    .ofList (← proofs.toList.mapM fun (m, _, t) => return (m, ← imports t))
  let modelRoots : Std.HashSet String := .ofList (outputs.toList.filterMap (·.splitOn "." |>.head?))
  let otherLanguages : Std.HashSet String := .ofList
    (backend.languages.filter (·.name != backend.lang) |>.flatMap (·.modules)).toList
  let ownRoots : Std.HashSet String := .ofList (modelRoots.toList ++ backend.modules.toList ++
    scan.blocks.toList.filterMap (·.module.splitOn "." |>.head?))
  let toolchainRoots := ["Init", "Std", "Lean", "Lake"]
  let lock ← Sync.ofIO (readLock ctx.root ctx.lang)
  let mixed := lock.languages.any (·.1 != ctx.lang)
  let partialScope := !scan.scope.contains "."
  let reaches := fun (mod : String) => Id.run do
    let mut pending := #[mod]
    let mut seen : Std.HashSet String := {}
    let mut found := #[]
    let mut foreign := false
    while let some next := pending.back? do
      pending := pending.pop
      if seen.contains next then continue
      seen := seen.insert next
      if outputs.contains next then found := found.push next
      else if ((next.splitOn ".").head?.any modelRoots.contains) then foreign := true
      pending := pending ++ (proofImports[next]?.getD #[])
    return (found, foreign, seen)
  let reach := proofs.map fun (mod, _, _) => (mod, reaches mod)
  let hasRoot := fun (seen : Std.HashSet String) (roots : Std.HashSet String) =>
    seen.toList.any fun m => (m.splitOn ".").head?.any roots.contains
  let ofOthers := reach.filter fun (_, _, _, seen) => hasRoot seen otherLanguages
  let ofOthersOnly := fun (mod : String) (seen : Std.HashSet String) =>
    if hasRoot seen otherLanguages then true
    else if hasRoot seen ownRoots then false
    else if reach.any (fun (_, _, _, s) => s.contains mod && hasRoot s ownRoots && !hasRoot s otherLanguages) then false
    else ofOthers.any (fun (_, _, _, s) => s.contains mod) || (mixed && scan.require.isEmpty && seen.toList.any fun m =>
      !proofImports.contains m && !(m.splitOn ".").head?.any toolchainRoots.contains)
  -- The texts of the proofs that import models but none of `built`, and the proofs to build.
  let selectProofs := fun (built : Std.HashSet String) => Id.run do
    let mut failed : Array String := #[]
    let mut candidates : Array (String × String) := #[]
    for ((mod, _, text), (_, targets, foreign, seen)) in proofs.zip reach do
      if ofOthersOnly mod seen || (partialScope && foreign) then continue
      if !targets.isEmpty && !targets.any built.contains then
        failed := failed.push text
        continue
      candidates := candidates.push (mod, text)
    return (failed, candidates)
  -- A proof that failed in the last check often fails again, and then one more build only takes time.
  let last := (lock.section? ctx.lang).toOption.join
  let failing := last.any (·.functions.any (·.obligations.any (·.status.unmet)))
  let atOnce? ← if errors.isEmpty && !failing then
      buildAtOnce backend ctx translation (proofs.map (·.1)) fun built => (selectProofs built).2.map (·.1)
    else pure none
  let mut verified := #[]
  let mut failedSources := #[]
  let mut rejected : Array String := #[]
  if let some (built, modules) := atOnce? then
    verified := modules
    failedSources := (selectProofs built).1
  else
    let models ← Sync.ofIO (Models.build backend ctx translation translation.modules)
    let mut built := models.modules
    let mut grew := true
    while grew do
      grew := false
      for t in translation.functions do
        if errors.contains t.id then continue
        let some f := functions[t.id]? | continue
        let called := t.dependencies.find? fun d => d != t.id && (errors.contains d || models.rejected.contains d) &&
          !(translated[d]?.any (·.dependencies.contains t.id))
        let message? := match called with
          | some d => some s!"calls {d}, which is unextracted"
          | none => models.rejected[t.id]?
        if let some message := message? then
          errors := errors.insert t.id {f.origin with message}
          grew := true
    let aggModules ← writeAggregates backend ctx translation built
    if !aggModules.isEmpty then
      let (code, output) ← lake ctx (#["build"] ++ aggModules.map (s!"+{·}"))
      if code == 0 then
        for mod in aggModules do
          built := built.insert mod
          verified := verified.push mod
      else if aggModules.size == 1 then
        IO.eprint (lakeOutput output)
        throw (.content s!"could not build {aggModules[0]!}")
      else
        for mod in aggModules do
          let (code, output) ← lake ctx #["build", s!"+{mod}"]
          if code != 0 then
            IO.eprint (lakeOutput output)
            throw (.content s!"could not build {mod}")
          built := built.insert mod
          verified := verified.push mod
    let (failed, candidateProofs) := selectProofs built
    failedSources := failed
    if !candidateProofs.isEmpty then
      let (code, output) ← lake ctx (#["build"] ++ candidateProofs.map (fun (mod, _) => s!"+{mod}"))
      if code == 0 then
        for (mod, _) in candidateProofs do
          verified := verified.push mod
      else if candidateProofs.size == 1 then
        let (mod, text) := candidateProofs[0]!
        IO.eprint (proofOutput backend ctx output)
        failedSources := failedSources.push text
        rejected := rejected.push mod
      else
        for (mod, text) in candidateProofs do
          let (code, output) ← lake ctx #["build", s!"+{mod}"]
          if code != 0 then
            IO.eprint (proofOutput backend ctx output)
            failedSources := failedSources.push text
            rejected := rejected.push mod
          else verified := verified.push mod
    rejected := inOrder proofImports rejected
  let mut results : Std.HashMap (String × String) LockObligation := {}
  let mut replaced : Std.HashMap (String × String) (Array Csimp) := {}
  let refs := scan.functions.filter (!errors.contains ·.id) |>.flatMap fun f =>
    let model := (translated[f.id]?.map (·.model)).getD ""
    f.labels.map fun label => (f.id, model, label)
  let csimp := fun (id label : String) =>
    ((translated[id]?.map (·.csimp)).getD #[]).filter (·.label == label)
  if !refs.isEmpty then
    let request := ctx.workspace / "obligations.json"
    IO.FS.writeFile request (Json.compress (Json.arr (refs.map fun (id, model, label) =>
      let specs := (csimp id label).map (·.spec)
      Json.mkObj <| [("model", toJson model), ("label", toJson label)] ++
        (if specs.isEmpty then [] else [("specs", toJson specs)]))))
    let files := rejected.map fun mod => s!"{mod}={dir / proofPath mod}"
    let args := #["env", ctx.app.toString, "--lang", ctx.lang, "obligations", "check", "--modules"] ++ verified ++
      #["--obligations", request.toString] ++ (if files.isEmpty then #[] else #["--rejected"] ++ files)
    for mod in rejected do Workspace.removeArtifacts ctx (proofPath mod)
    let output ← IO.Process.output {cmd := ctx.lake, cwd := some ctx.workspace, args}
    for mod in rejected do Workspace.removeArtifacts ctx (proofPath mod)
    unless output.exitCode == 0 do
      throw (.environment s!"leanfran --lang {ctx.lang} obligations check exited with {output.exitCode}" output.stderr)
    let checked ← match Json.parse output.stdout >>= (·.getArr?) with
      | .ok checked => pure checked
      | .error _ => throw (.environment s!"invalid obligations check response: {output.stdout}")
    unless checked.size == refs.size do throw (.environment s!"invalid obligations check response: {output.stdout}")
    let mut pending : Std.HashMap (String × String) String := {}
    for (id, model, label) in refs do
      if pending.contains (model, label) then throw (.environment s!"duplicate obligation {model} [{label}]")
      pending := pending.insert (model, label) id
    for j in checked do
      let .ok model := j.getObjValAs? String "model" | throw (.environment "missing obligation model")
      let o : LockObligation ← Sync.ofExcept ((fromJson? j).mapError fun message =>
        .environment s!"invalid obligations check response: {message}")
      let some id := pending[(model, o.label)]?
        | throw (.environment s!"unexpected obligation {model} [{o.label}]")
      pending := pending.erase (model, o.label)
      let specs := (j.getObjValAs? (Array Json) "specs").toOption.getD #[]
      replaced := replaced.insert (id, o.label) <| (csimp id o.label).filterMap fun c => specs.findSome? fun s =>
        match s.getObjValAs? String "spec", s.getObjValAs? String "module" with
        | .ok spec, .ok module => if spec.toName == c.spec.toName then some {c with spec, module} else none
        | _, _ => none
      if (o.status.unmet || o.status == .mismatch) && !o.detail.isEmpty then
        let column := (j.getObjValAs? Nat "column").toOption.getD 0
        IO.eprintln (← judgementLine backend ctx scan functions[id]? o column)
      let o := if o.file.startsWith "Proofs/" then {o with file := "lean/" ++ o.file} else o
      let fn := (model.splitOn ".").getLast!
      let proof := s!"{fn}.proof.{o.label}"
      let isFailed := o.status == .missing && failedSources.any (mentions · proof)
      results := results.insert (id, o.label) (if isFailed then {o with status := .failed} else o)
  let mut entries := #[]
  let mut code : UInt32 := 0
  let mut rows := #[]
  for f in scan.functions.qsort (·.id < ·.id) do
    let t := translated[f.id]?
    let error := errors[f.id]?
    if let some e := error then
      IO.eprintln (← Diagnostics.unextracted ctx.root f.id e)
    let mut obligations := #[]
    for label in f.labels.qsort (· < ·) do
      let o : LockObligation := match error with
        | some e => {label, status := .unextracted, detail := s!"{e.file}:{e.line}:{e.column}: {e.message}"}
        | none => (results[(f.id, label)]?).getD {label, status := .missing}
      if o.status.unmet || (require && o.status != .proved) then code := 1
      rows := rows.push ({id := f.id, label? := label, status := o.status} : Row)
      obligations := obligations.push o
    entries := entries.push ({
      id := f.id, source := f.origin.file, hash := f.hash, model := (t.map (·.model)).getD ""
      dependencies := (t.map (·.dependencies)).getD #[], obligations
      csimp := f.labels.qsort (· < ·) |>.flatMap fun label => replaced.getD (f.id, label) #[]
      data := (t.map (·.data)).getD (Json.mkObj [])} : LockFunction)
  unless json do
    for row in rows do IO.println row.text
  if code != 0 then Cli.Exit.message "obligations did not pass check"
  return {
    code, section? := some {inputs := ← inputs backend scan proofs, functions := entries}
    translation? := some (scan, translation)}

end Leanfran.Embed.Verify
