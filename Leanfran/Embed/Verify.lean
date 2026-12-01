import Leanfran.Embed.Sync

open Lean System

namespace Leanfran.Embed.Verify

private def imports (text : String) : Array String :=
  (text.splitOn "\n").toArray.filterMap fun line =>
    let line := (line.dropPrefix "public ").toString
    if line.startsWith "import " then some (line.drop "import ".length).trimAscii.toString else none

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

private def lakeIn (ctx : Context) (dir : FilePath) (args : Array String) : IO (UInt32 × String) := do
  let flags := if ctx.verbose then #["--no-ansi", "--verbose"] else #["--no-ansi"]
  let result ← IO.Process.output {cmd := ctx.lake, cwd := some dir, args := flags ++ args}
  return (result.exitCode, result.stdout ++ result.stderr)

private def lakeOutput (output : String) : String :=
  "\n".intercalate ((output.splitOn "\n").map fun line => ((Diagnostics.parse line).map (·.render)).getD line)

private def proofOutput (dir : FilePath) (relative : String) (output : String) : String :=
  let output := output.replace s!"{dir}/Proofs/" "lean/Proofs/"
  let output := if relative == "." then output else output.replace s!"{relative}/Proofs/" "lean/Proofs/"
  lakeOutput ((output.replace "Proofs/" "lean/Proofs/").replace "lean/lean/Proofs/" "lean/Proofs/")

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

structure Outcome where
  code : UInt32
  section? : Option LockSection
  translation? : Option (Scan × Translation) := none

def obligations (backend : Backend) (ctx : Context) (state : backend.State) (scan : Scan) (synced : Sync.Result)
    (require : Bool) : ExceptT Failure IO Outcome := do
  if scan.functions.isEmpty then
    return {code := 0, section? := none}
  let translation ← Sync.translate backend ctx state scan synced
  let proofs ← Sync.ofIO (proofSources ctx.root)
  let dir := ctx.workspace / backend.verificationDir
  let vd := backend.verificationDir.toString
  let kept : Std.HashSet String := .ofList <| scan.blocks.toList.map (·.path) ++
    (scan.workspace ++ backend.supportFiles).toList.map (·.path) ++
    (if synced.translation?.isSome then translation.modules.toList.map (Workspace.modelPath backend ·.path) else [])
  let tops := (translation.modules ++ translation.aggregates).filterMap fun m =>
    ((Workspace.modelPath backend m.path).splitOn "/").head?
  for top in tops.toList.eraseDups ++ ["Proofs"] do
    removeModules ctx dir top kept
  for (mod, _, text) in proofs do
    discard <| writeChanged (dir / FilePath.mk ("/".intercalate (mod.splitOn ".") ++ ".lean")) text
  Workspace.writeModels backend ctx translation translation.modules
  let mut built : Std.HashSet String := {}
  let mut failed : Std.HashSet String := {}
  if !translation.modules.isEmpty then
    let (code, _) ← lakeIn ctx ctx.workspace (#["build"] ++ translation.modules.map (s!"+{·.module}"))
    if code == 0 then
      built := .ofList (translation.modules.toList.map (·.module))
    else
      for m in translation.modules do
        if (imports m.text).any failed.contains then
          failed := failed.insert m.module
          continue
        let (code, output) ← lakeIn ctx ctx.workspace #["build", s!"+{m.module}"]
        if code == 0 then built := built.insert m.module
        else
          IO.eprint (proofOutput dir vd output)
          failed := failed.insert m.module
  let functions : Std.HashMap String Function := .ofList (scan.functions.toList.map fun f => (f.id, f))
  let translated : Std.HashMap String TranslatedFunction :=
    .ofList (translation.functions.toList.map fun f => (f.id, f))
  let mut errors : Std.HashMap String SourceError := {}
  for f in scan.functions do
    match translated[f.id]? with
    | none => errors := errors.insert f.id {f.origin with message := "not translated"}
    | some t =>
      if let some error := t.error then errors := errors.insert f.id error
  for m in translation.modules do
    unless failed.contains m.module do continue
    for id in m.functions do
      unless errors.contains id do
        if let some f := functions[id]? then
          errors := errors.insert id {f.origin with message := "could not elaborate the translated definition or its obligations"}
  let mut grew := true
  while grew do
    grew := false
    for t in translation.functions do
      if errors.contains t.id then continue
      if t.dependencies.any errors.contains then
        if let some f := functions[t.id]? then
          errors := errors.insert t.id {f.origin with message := "could not elaborate the translated definition or its obligations"}
          grew := true
  let mut verified := #[]
  for a in translation.aggregates do
    let lines := (a.text.splitOn "\n").filter fun line =>
      !line.startsWith "import " || built.contains (line.drop "import ".length).trimAscii.toString
    unless lines.any (·.startsWith "import ") do continue
    discard <| writeChanged (ctx.workspace / a.path) ("\n".intercalate lines)
    let (code, output) ← lakeIn ctx ctx.workspace #["build", s!"+{a.module}"]
    if code != 0 then
      IO.eprint (lakeOutput output)
      throw (.content s!"could not build {a.module}")
    built := built.insert a.module
    verified := verified.push a.module
  let outputs : Std.HashSet String := .ofList ((translation.modules ++ translation.aggregates).toList.map (·.module))
  let proofImports : Std.HashMap String (Array String) := .ofList (proofs.toList.map fun (m, _, t) => (m, imports t))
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
  let mut failedSources := #[]
  for ((mod, _, text), (_, targets, foreign, seen)) in proofs.zip reach do
    if ofOthersOnly mod seen || (partialScope && foreign) then continue
    if !targets.isEmpty && !targets.any built.contains then
      failedSources := failedSources.push text
      continue
    let (code, output) ← lakeIn ctx ctx.workspace #["build", s!"+{mod}"]
    if code != 0 then
      IO.eprint (proofOutput dir vd output)
      failedSources := failedSources.push text
    else verified := verified.push mod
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
    let args := #["env", ctx.app.toString, "--lang", ctx.lang, "obligations", "check", "--modules"] ++ verified ++
      #["--obligations", request.toString]
    let output ← IO.Process.output {cmd := ctx.lake, cwd := some ctx.workspace, args}
    unless output.exitCode == 0 do
      throw (.environment s!"leanfran --lang {ctx.lang} obligations check exited with {output.exitCode}" output.stderr)
    let checked ← match Json.parse output.stdout >>= (·.getArr?) with
      | .ok checked => pure checked
      | .error _ => throw (.environment s!"invalid obligations check response: {output.stdout}")
    unless checked.size == refs.size do throw (.environment s!"invalid obligations check response: {output.stdout}")
    for ((id, model, _), j) in refs.zip checked do
      let o : LockObligation ← Sync.ofExcept ((fromJson? j).mapError fun message =>
        .environment s!"invalid obligations check response: {message}")
      let specs := (j.getObjValAs? (Array Json) "specs").toOption.getD #[]
      replaced := replaced.insert (id, o.label) <| (csimp id o.label).filterMap fun c => specs.findSome? fun s =>
        match s.getObjValAs? String "spec", s.getObjValAs? String "module" with
        | .ok spec, .ok module => if spec.toName == c.spec.toName then some {c with module} else none
        | _, _ => none
      if (o.status.unmet || o.status == .mismatch) && !o.detail.isEmpty then
        let column := (j.getObjValAs? Nat "column").toOption.getD 0
        IO.eprintln (← judgementLine backend ctx scan functions[id]? o column)
      let o := if o.file.startsWith "Proofs/" then {o with file := "lean/" ++ o.file} else o
      let fn := (model.splitOn ".").getLast!
      let proof := s!"{fn}.proof.{o.label}"
      let isFailed := o.status == .missing &&
        failedSources.any fun s => ((s.replace "«" "").replace "»" "").contains proof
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
  for row in rows do IO.println row.text
  if code != 0 then Cli.Exit.message "obligations did not pass check"
  return {
    code, section? := some {inputs := ← inputs backend scan proofs, functions := entries}
    translation? := some (scan, translation)}

end Leanfran.Embed.Verify
