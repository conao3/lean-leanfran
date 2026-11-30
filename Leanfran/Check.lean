import Lean.Elab.Term
import Lean.Meta.Instances
import Lean.Replay
import Lean.Util.CollectAxioms
import Leanfran.Cli
import Leanfran.Embed.Types
import Leanfran.Module.Job
import Leanfran.Module.Run
import Leanfran.Module.SearchPath

open Lean Meta System

namespace Leanfran.Check

open Leanfran.Embed (Status LockObligation)

def standardAxioms : Array Name := #[``propext, ``Quot.sound, ``Classical.choice]

def axiomStatus (axioms : Array Name) : Status :=
  if axioms.contains ``sorryAx then .sorry
  else if axioms.all standardAxioms.contains then .proved
  else .axioms

structure Policy where
  library : Array Name
  models : Array Name
  replay : Bool := true
  instances : Bool := true
  deriving Inhabited

structure ObligationRef where
  model : Name
  label : String

namespace ObligationRef

def labelName (o : ObligationRef) : Name := (o.label.splitOn ".").foldl Name.str .anonymous

def statement (o : ObligationRef) : Name := o.model ++ `obligation ++ o.labelName

def proof (o : ObligationRef) : Name := o.model ++ `proof ++ o.labelName

end ObligationRef

instance : FromJson ObligationRef where
  fromJson? j := return {model := (← j.getObjValAs? String "model").toName, label := ← j.getObjValAs? String "label"}

structure Judgement where
  model : Name
  obligation : LockObligation
  column : Nat := 0

instance : ToJson Judgement where
  toJson j :=
    let json := (toJson j.obligation).setObjVal! "model" (toJson j.model.toString)
    if j.obligation.line == 0 then json else json.setObjVal! "column" (toJson j.column)

structure Judge where
  policy : Policy
  toolchain : NameSet
  checked : IO.Ref Kernel.Environment

def Judge.new (policy : Policy) (sysroot : FilePath) (env : Environment) : IO Judge := do
  let lib := s!"{sysroot / "lib" / "lean"}/"
  let toolchain ← env.header.moduleNames.filterM fun m => return (← findOLean m).toString.startsWith lib
  let base ← importModules ((if policy.replay then toolchain else #[]).map fun m => {module := m}) {}
  return {policy, toolchain := toolchain.foldl NameSet.insert {}, checked := ← IO.mkRef base.toKernelEnv}

private def moduleOf (env : Environment) (n : Name) : Option Name :=
  (env.getModuleIdxFor? n).map fun idx => env.header.moduleNames[idx.toNat]!

private def within (prefixes : Array Name) (module : Name) : Bool :=
  prefixes.any (·.isPrefixOf module)

private def moduleFile (module : Name) : String :=
  "/".intercalate (module.components.map toString) ++ ".lean"

def unchecked (env : Environment) (checked : Kernel.Environment) (roots : List Name) :
    Std.HashMap Name ConstantInfo := Id.run do
  let mut todo := roots
  let mut found : Std.HashMap Name ConstantInfo := {}
  while let n :: rest := todo do
    todo := rest
    if found.contains n || (checked.find? n).isSome then continue
    let some ci := env.find? n | continue
    found := found.insert n ci
    todo := ci.getUsedConstantsAsSet.toList ++ todo
    match ci with
    | .inductInfo info => todo := info.all ++ info.ctors ++ todo
    | .ctorInfo info => todo := info.induct :: todo
    | .recInfo info => todo := info.all ++ todo
    | _ => pure ()
  return found

def replayProblem (judge : Judge) (env : Environment) (names : List Name) : IO (Option String) := do
  let checked ← judge.checked.get
  try
    judge.checked.set (← checked.replay (unchecked env checked names))
    return none
  catch e =>
    return some (" ".intercalate ((e.toString.take 1000).toString.splitOn "\n" |>.map (·.trimAscii.toString)))

def rejection (judge : Judge) (env : Environment) (thm : Name) (uses : List Name := []) : IO (Option String) := do
  let problem ← replayProblem judge env (thm :: uses)
  return problem.map (s!"the kernel rejected {thm} or a declaration it uses: {·}")

def orphanInstance (judge : Judge) (stmt : Name) : MetaM (Option (Name × Name)) := do
  let env ← getEnv
  let ours := fun (n : Name) => (moduleOf env n).any fun m =>
    judge.toolchain.contains m || within judge.policy.library m
  let translated := fun (n : Name) => (moduleOf env n).all (within judge.policy.models)
  let mut todo := [stmt]
  let mut seen : NameSet := {}
  while let n :: rest := todo do
    todo := rest
    if seen.contains n then continue
    seen := seen.insert n
    let some ci := env.find? n | continue
    for c in ci.getUsedConstantsAsSet do
      if translated c then todo := c :: todo
      else if !ours c && (← isInstance c) then
        let some info := env.find? c | continue
        let args := info.type.getForallBody.getAppArgs
        unless args.any fun a => a.getUsedConstants.any fun t => !ours t do
          return some (c, (moduleOf env c).getD .anonymous)
  return none

def checkObligation (judge : Judge) (o : ObligationRef) : MetaM Judgement := do
  let env ← getEnv
  let label := o.label
  let stmt := o.statement
  let thm := o.proof
  let position := ((← findDeclarationRanges? thm).map (·.range.pos)).getD ⟨0, 0⟩
  let line := position.line
  let result := fun (obligation : LockObligation) => ({model := o.model, obligation, column := position.column} : Judgement)
  unless env.contains stmt do return result {label, status := .unextracted, detail := s!"{stmt} is not defined"}
  let some ci := env.find? thm | return result {label, status := .missing}
  let file := ((moduleOf env thm).map moduleFile).getD ""
  let expected := mkConst stmt
  let same ← if ci.type == expected then pure true
    else try withTransparency .default (isDefEq ci.type expected) catch _ => pure false
  unless same do
    return result {label, status := .mismatch, detail := s!"{thm} : {← ppExpr ci.type}", file, line}
  if judge.policy.replay then
    if let some detail ← rejection judge env thm [stmt] then
      return result {label, status := .failed, detail, file, line}
  if judge.policy.instances then
    if let some (inst, module) ← orphanInstance judge stmt then
      let detail := s!"the translated definition uses the instance {inst} from {module} on standard types"
      return result {label, status := .unextracted, detail, file, line}
  let axioms ← collectAxioms thm
  return result {label, status := axiomStatus axioms, axioms := (axioms.map toString).qsort (· < ·), file, line}

def judgeAll (policy : Policy) (sysroot : FilePath) (env : Environment) (refs : Array ObligationRef) :
    IO (Array Judgement) := do
  let judge ← Judge.new policy sysroot env
  let ctx : Core.Context := {fileName := "<leanfran>", fileMap := default, maxHeartbeats := 0}
  return (← ((refs.mapM (checkObligation judge)).run').toIO ctx {env}).1

def readRefs (file : String) : IO (Except (UInt32 × String) (Array ObligationRef)) := do
  match ← (IO.FS.readFile file).toBaseIO with
  | .error error => return .error (Cli.Exit.content, Cli.Exit.fileError file error)
  | .ok text =>
    return (Json.parse text >>= fromJson?).mapError fun message => (Cli.Exit.usage, s!"{file}: {message}")

def options : Array Cli.Opt := #[
  {name := "--modules", arity := .many, metavar := "<Name>", required := true
   description := "Modules with the obligations and their proofs."},
  {name := "--obligations", metavar := "<file>", required := true
   description := "JSON array of {\"model\": <Lean name>, \"label\": <label>}."},
  {name := "--search-path", arity := .many, metavar := "<dir>", description := "More .olean search directories."}]

def check (policy : Policy) (obligations : String) (modules : Array Name) (searchPath : Array FilePath)
    (sysroot? : Option FilePath := none) : IO UInt32 := do
  let refs ← match ← readRefs obligations with
    | .ok refs => pure refs
    | .error (code, message) => return ← Cli.Exit.fail code message
  match ← Module.importAll searchPath modules (sysroot? := sysroot?) with
  | .error module => Cli.Exit.fail Cli.Exit.content (Module.missingOlean module)
  | .ok env =>
    IO.println (toJson (← judgeAll policy (← sysroot?.getDM findSysroot) env refs)).compress
    return Cli.Exit.ok

def moduleNames (parsed : Cli.Parsed) : Except String (Array Name) :=
  (parsed.many "--modules").mapM (Module.optionName "--modules")

def run (lang : String) (policy : Policy) (parsed : Cli.Parsed) : IO UInt32 := do
  match moduleNames parsed with
  | .ok modules =>
    check policy (parsed.getD "--obligations" "") modules ((parsed.many "--search-path").map FilePath.mk)
  | .error message => Cli.Exit.usageError s!"leanfran --lang {lang} obligations check" message

def command (lang : String) (policy : Policy) : Cli.Command := {
  name := "obligations check"
  summary := "Check the proofs of the obligations."
  options
  details := "Prints a JSON array of {\"model\", \"label\", \"status\", \"detail\"?, \"axioms\"?, \"file\"?, \"line\"?, \"column\"?}."
  run := run lang policy }

structure Theorem where
  name : Name
  declaration : Name
  position : Position

private def lastPart : Name → String
  | .str _ part => part
  | _ => ""

def theorems (module : Name) : MetaM (Array Theorem) := do
  let env ← getEnv
  let some idx := env.getModuleIdx? module | return #[]
  let some data := env.header.moduleData[idx.toNat]? | return #[]
  let mut found := #[]
  for name in data.constNames do
    let some (.thmInfo _) := env.find? name | continue
    let mut declaration := name
    if (lastPart name).startsWith "_proof_" then
      while (← findDeclarationRanges? declaration).isNone && !declaration.isAnonymous do
        declaration := declaration.getPrefix
    let some ranges ← findDeclarationRanges? declaration | continue
    found := found.push {name, declaration, position := ranges.selectionRange.pos}
  return found.qsort fun a b => a.position.lt b.position

def checkTheorem (judge : Judge) (thm : Theorem) : MetaM (Option String) := do
  if judge.policy.replay then
    if let some detail ← rejection judge (← getEnv) thm.name then return some s!"{Status.failed}: {detail}"
  let axioms ← collectAxioms thm.name
  let others := (axioms.filter (!standardAxioms.contains ·)).map toString |>.qsort (· < ·)
  match axiomStatus axioms with
  | .proved => return none
  | .sorry => return some (toString Status.sorry)
  | status => return some s!"{status}: {", ".intercalate others.toList}"

def unprovedTheorems (judge : Judge) (module : Name) : MetaM (Array String) := do
  let mut lines := #[]
  let mut reported : NameSet := {}
  for thm in ← theorems module do
    if reported.contains thm.declaration then continue
    let some problem ← checkTheorem judge thm | continue
    reported := reported.insert thm.declaration
    let shown := (privateToUserName? thm.declaration).getD thm.declaration |>.replacePrefix module .anonymous
    lines := lines.push s!"{moduleFile module}:{thm.position.line}:{thm.position.column}: error: {shown}: {problem}"
  return lines

def checkTheorems (policy : Policy) (module : Name) (searchPath : Array FilePath)
    (sysroot? : Option FilePath := none) : IO UInt32 := do
  match ← Module.importAll searchPath #[module] (loadExts := false) (sysroot? := sysroot?) with
  | .error module => Cli.Exit.fail Cli.Exit.content (Module.missingOlean module)
  | .ok env =>
    let judge ← Judge.new policy (← sysroot?.getDM findSysroot) env
    let ctx : Core.Context := {fileName := "<leanfran>", fileMap := default, maxHeartbeats := 0}
    let lines := (← ((unprovedTheorems judge module).run').toIO ctx {env}).1
    for line in lines do IO.println line
    return if lines.isEmpty then Cli.Exit.ok else Cli.Exit.unmet

def runTheorems (lang : String) (policy : Policy) (parsed : Cli.Parsed) : IO UInt32 := do
  match Module.optionName "--module-name" (parsed.getD "--module-name" "") with
  | .ok module => checkTheorems policy module ((parsed.many "--search-path").map FilePath.mk)
  | .error message => Cli.Exit.usageError s!"leanfran --lang {lang} theorems check" message

def theoremsCommand (lang : String) (policy : Policy) : Cli.Command := {
  name := "theorems check"
  summary := "Check that the theorems of a Lean module are proved."
  options := #[
    {name := "--module-name", metavar := "<Name>", required := true, description := "Lean module with the theorems."},
    {name := "--search-path", arity := .many, metavar := "<dir>", description := "More .olean search directories."}]
  details := "Prints a line for each declaration with a proof that is not proved: `<file>:<line>:<column>: error: <name>: <status>`."
  run := runTheorems lang policy }

end Leanfran.Check
