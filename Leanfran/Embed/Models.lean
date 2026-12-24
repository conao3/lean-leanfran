import Leanfran.Embed.Workspace

open Lean System

namespace Leanfran.Embed.Models

def imports (text : String) : Array String :=
  (text.splitOn "\n").toArray.filterMap fun line =>
    let line := (line.dropPrefix "public ").toString
    if line.startsWith "import " then some (line.drop "import ".length).trimAscii.toString else none

def lake (ctx : Context) (args : Array String) : IO (UInt32 × String) := do
  if args[0]? == some "build" then Support.seed ctx
  let flags := if ctx.verbose then #["--no-ansi", "--verbose"] else #["--no-ansi"]
  let result ← IO.Process.output {cmd := ctx.lake, cwd := some ctx.workspace, args := flags ++ args}
  return (result.exitCode, result.stdout ++ result.stderr)

def lakeOutput (output : String) : String :=
  "\n".intercalate ((output.splitOn "\n").map fun line => ((Diagnostics.parse line).map (·.render)).getD line)

/-- The output of Lake with the files of the proofs under `lean/`. -/
def proofOutput (backend : Backend) (ctx : Context) (output : String) : String :=
  let relative := backend.verificationDir.toString
  let output := output.replace s!"{ctx.workspace / backend.verificationDir}/Proofs/" "lean/Proofs/"
  let output := if relative == "." then output else output.replace s!"{relative}/Proofs/" "lean/Proofs/"
  lakeOutput ((output.replace "Proofs/" "lean/Proofs/").replace "lean/lean/Proofs/" "lean/Proofs/")

structure Built where
  /-- The modules that Lean accepts, some without the parts of the functions in `rejected`. -/
  modules : Std.HashSet String := {}
  /-- The functions whose definitions or obligations Lean rejects, with the first error. -/
  rejected : Std.HashMap String String := {}
  deriving Inhabited

private def without (m : ModelModule) (rejected : Std.HashMap String String) : ModelModule :=
  {m with parts := m.parts.filter fun p => p.functions.isEmpty || !p.functions.all rejected.contains}

private def withoutPart (m : ModelModule) (part : ModelPart) : ModelModule :=
  {m with parts := m.parts.filter (·.text != part.text)}

private def lineCount (text : String) : Nat := text.foldl (fun n c => if c == '\n' then n + 1 else n) 0

/-- The part of the module at the 1-based line. -/
private def partAt (m : ModelModule) (line : Nat) : Option ModelPart := Id.run do
  let mut start := lineCount m.text + 1
  for p in m.parts do
    let stop := start + lineCount p.text
    if start ≤ line && line < stop then return some p
    start := stop
  return none

private def firstLine (text : String) : String :=
  (((text.splitOn "\n").map (·.trimAscii.toString)).find? (!·.isEmpty)).getD ""

private def errors (backend : Backend) (m : ModelModule) (output : String) : Array Diagnostics.Message :=
  let path := Workspace.modelPath backend m.path
  (output.splitOn "\n").toArray.filterMap fun line => do
    let message ← Diagnostics.parse line
    guard (message.severity == "error" && (message.path == path || message.path.endsWith s!"/{path}"))
    return message

private def reason (backend : Backend) (m : ModelModule) (output : String) : String :=
  match (errors backend m output)[0]? with
  | some message => s!"Lean rejects the translation: {message.text}"
  | none =>
    let line := (output.splitOn "\n").find? fun l => (l.splitOn "Stack overflow").length > 1
    s!"Lean cannot check the translation: {firstLine (line.getD "it stopped without an error")}"

private def unquote (s : String) : String :=
  (s.replace "«" "").replace "»" ""

private def failedTargets (output : String) : Std.HashSet String := Id.run do
  let mut out : Std.HashSet String := {}
  let mut inList := false
  for raw in output.splitOn "\n" do
    let line := raw.trimAscii.toString
    if line == "Some required targets logged failures:" then
      inList := true
    else if inList then
      if line.startsWith "- " then
        let target := ((line.drop 2).trimAscii.toString.splitOn ":").head!
        out := out.insert (unquote target)
      else
        inList := false
  return out

/-- What Lake prints when it builds only `m`, from the output of a build of several modules in which `m` failed.
    `none` if another job has messages, since Lake repeats those of the modules that `m` imports. -/
private def failureOf (m : ModelModule) (output : String) : Option String := Id.run do
  let failures := "Some required targets logged failures:"
  let lines := output.splitOn "\n"
  let some target := lines.find? (unquote · == s!"- {unquote m.module}") | return none
  let mut job := #[]
  let mut own := false
  for line in lines do
    if line == failures then break
    if ["✔ [", "ℹ [", "⚠ [", "✖ ["].any (line.startsWith ·) then
      if line.startsWith "ℹ" || line.startsWith "⚠" then return none
      own := line.startsWith "✖" && ((unquote line).splitOn s!"] Building {unquote m.module} (").length > 1
    if own then job := job.push line
  if job.isEmpty then return none
  return "\n".intercalate (job.toList ++ [failures, target, "error: build failed", ""])

/-- Whether the messages of `output` reject every function of `m`. -/
private def rejectsAll (backend : Backend) (m : ModelModule) (output : String) : Bool :=
  let found := errors backend m output
  let failing := found.filterMap (partAt m ·.row) |>.flatMap (·.functions)
  !found.isEmpty && (m.parts.isEmpty || m.functions.all failing.contains)

/-- Builds the modules of `translation`. A module that Lean rejects is built again without the parts that it
    rejects, and without those of the functions that Lean rejects in another module. -/
def build (backend : Backend) (ctx : Context) (translation : Translation) (modules : Array ModelModule) :
    IO (Except Failure Built) := do
  if let .error failure ← Workspace.writeModels backend ctx translation modules then return .error failure
  if modules.isEmpty then return .ok {}
  let (code, batchOut) ← lake ctx (#["build"] ++ modules.map (s!"+{·.module}"))
  if code == 0 then return .ok {modules := .ofList (modules.toList.map (·.module))}
  let batchFailed := failedTargets batchOut
  let moduleSet : Std.HashSet String := .ofList (modules.toList.map (unquote ·.module))
  let batchHasExternalFailure := batchFailed.toList.any (!moduleSet.contains ·)
  let mut batchOk : Std.HashSet String := {}
  let mut built : Built := {}
  let mut failed : Std.HashMap String String := {}
  let check := fun (m : ModelModule) => do
    discard <| writeChanged (ctx.workspace / m.path) m.source
    lake ctx #["build", s!"+{m.module}"]
  for m in modules do
    let mut m := m
    let mut pending := true
    let mut problem? := (imports m.text).findSome? (fun i => failed[unquote i]?)
    let depBatchFailed := (imports m.text).any fun i =>
      let u := unquote i
      moduleSet.contains u && !batchOk.contains u
    if problem?.isNone && !batchFailed.isEmpty && !batchHasExternalFailure &&
        !batchFailed.contains (unquote m.module) && !depBatchFailed &&
        (without m built.rejected).parts.size == m.parts.size then
      built := {built with modules := built.modules.insert m.module}
      batchOk := batchOk.insert (unquote m.module)
      pending := false
    let mut batch? : Option String := do
      guard (!ctx.verbose && batchFailed.contains (unquote m.module) && !batchHasExternalFailure && !depBatchFailed &&
        (without m built.rejected).parts.size == m.parts.size)
      let output ← failureOf m batchOut
      guard (rejectsAll backend m output)
      return output
    while pending && problem?.isNone do
      m := without m built.rejected
      let (code, output) ← match batch? with
        | some output => pure (1, output)
        | none => check m
      batch? := none
      if code == 0 then
        built := {built with modules := built.modules.insert m.module}
        pending := false
      else
        IO.eprint (proofOutput backend ctx output)
        let tried := m
        let mut progress := false
        for message in errors backend m output do
          let some part := partAt tried message.row | continue
          if part.functions.isEmpty then
            m := withoutPart m part
            progress := true
          for id in part.functions do
            unless built.rejected.contains id do
              built := {built with rejected := built.rejected.insert id s!"Lean rejects the translation: {message.text}"}
              progress := true
        unless progress do
          let mut others := false
          for id in m.parts.flatMap (·.functions) |>.toList.eraseDups do
            if built.rejected.contains id then continue
            let own := {m with parts := m.parts.filter fun p => p.functions.isEmpty || p.functions.contains id}
            let (code, output) ← if own.parts.size == m.parts.size then pure (code, output) else check own
            if code == 0 then others := true
            else
              built := {built with rejected := built.rejected.insert id (reason backend own output)}
              progress := true
          unless others do progress := false
        unless progress do problem? := some (reason backend m output)
    if let some problem := problem? then
      Workspace.removeArtifacts ctx (Workspace.modelPath backend m.path)
      failed := failed.insert (unquote m.module) problem
      for id in m.functions do
        unless built.rejected.contains id do built := {built with rejected := built.rejected.insert id problem}
  return .ok built

end Leanfran.Embed.Models
