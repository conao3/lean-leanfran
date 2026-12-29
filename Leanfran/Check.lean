import Lean.Compiler.CSimpAttr
import Lean.Compiler.ImplementedByAttr
import Lean.Compiler.Old
import Lean.Elab.Term
import Lean.Meta.Instances
import Lean.Replay
import Lean.Util.CollectAxioms
import Leanfran.Check.Rejected
import Leanfran.Check.Syntax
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
  lang : String := ""
  library : Array Name
  models : Array Name
  replay : Bool := true
  instances : Bool := true
  /-- The constructors that an obligation applies to the value of a spec, for a model that may fail. -/
  ok : Array Name := #[``Except.ok]
  /-- Whether generated code may replace the constant by the function of the language, besides what
      `replaceable` and `sameValues` ask of it. -/
  replaces : (spec : Name) → MetaM Bool := fun _ => pure true
  deriving Inhabited

structure ObligationRef where
  model : Name
  label : String
  /-- The constants that generated code replaces when the obligation is proved. -/
  specs : Array Name := #[]

namespace ObligationRef

def labelName (o : ObligationRef) : Name := (o.label.splitOn ".").foldl Name.str .anonymous

def statement (o : ObligationRef) : Name := o.model ++ `obligation ++ o.labelName

def proof (o : ObligationRef) : Name := o.model ++ `proof ++ o.labelName

end ObligationRef

instance : FromJson ObligationRef where
  fromJson? j := do
    let specs ← match j.getObjVal? "specs" with
      | .ok specs => fromJson? (α := Array String) specs
      | .error _ => pure #[]
    return {
      model := (← j.getObjValAs? String "model").toName, label := ← j.getObjValAs? String "label"
      specs := specs.map (·.toName)}

structure Judgement where
  model : Name
  obligation : LockObligation
  column : Nat := 0
  /-- The constants of `ObligationRef.specs` that generated code may replace, with their modules. -/
  specs : Array (Name × Name) := #[]

/-- `"specs"` of a judgement. -/
def specsJson (specs : Array (Name × Name)) : Json :=
  toJson <| specs.map fun (spec, module) =>
    Json.mkObj [("spec", toJson spec.toString), ("module", toJson module.toString)]

instance : ToJson Judgement where
  toJson j :=
    let json := (toJson j.obligation).setObjVal! "model" (toJson j.model.toString)
    let json := if j.specs.isEmpty then json else json.setObjVal! "specs" (specsJson j.specs)
    if j.obligation.line == 0 then json else json.setObjVal! "column" (toJson j.column)

structure Judge where
  policy : Policy
  toolchain : NameSet
  /-- The modules with files that Lean rejects. -/
  rejected : NameSet := {}
  checked : IO.Ref Kernel.Environment
  tokens : IO.Ref (Option Tokens)
  /-- The modules of obligations with what changes how Lean reads them. -/
  changes : IO.Ref (NameMap (Option String))

def Judge.new (policy : Policy) (sysroot : FilePath) (env : Environment) (rejected : NameSet := {}) : IO Judge := do
  let lib := s!"{sysroot / "lib" / "lean"}/"
  let toolchain ← env.header.moduleNames.filterM fun m => return (← findOLean m).toString.startsWith lib
  let base ← importModules ((if policy.replay then toolchain else #[]).map fun m => {module := m}) {}
  return {
    policy, rejected
    toolchain := toolchain.foldl NameSet.insert {}
    checked := ← IO.mkRef base.toKernelEnv
    tokens := ← IO.mkRef none
    changes := ← IO.mkRef {}}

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

private def packageModule (module : Name) : IO Bool := do
  let components := (← findOLean module).components
  return (components.zip (components.drop 1)).any fun (a, b) => a.startsWith ".lake" && b == "packages"

/-- What changes how Lean reads the translated definition of `stmt`. -/
def changedSyntax (judge : Judge) (stmt : Name) : MetaM (Option String) := do
  let env ← getEnv
  let some module := moduleOf env stmt | return none
  if let some found := (← judge.changes.get).find? module then return found
  let ours := fun m => judge.toolchain.contains m || within judge.policy.library m
  let mut blocks : NameSet := {}
  for m in env.header.moduleNames do
    unless ours m || within judge.policy.models m || (← packageModule m) do blocks := blocks.insert m
  let reading : Reading := {ours, blocks := blocks.contains}
  let tokens ← match ← judge.tokens.get with
    | some tokens => pure tokens
    | none =>
      let tokens ← reading.tokens env
      judge.tokens.set (some tokens)
      pure tokens
  let found ← reading.change tokens module
  judge.changes.modify (·.insert module found)
  return found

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
    if let some detail ← changedSyntax judge stmt then
      return result {label, status := .unextracted, detail, file, line}
  if hasError env judge.rejected thm then
    return result {label, status := .failed, detail := s!"Lean rejects the proof {thm}", file, line}
  let axioms ← collectAxioms thm
  return result {label, status := axiomStatus axioms, axioms := (axioms.map toString).qsort (· < ·), file, line}

private def csimpTargets (env : Environment) (c : Name) : List Name := Id.run do
  let mut targets : List Name := match (Compiler.CSimp.ext.getState env).map.find? c with
    | some e => [e.toDeclName]
    | none => []
  for idx in [0:env.header.moduleNames.size] do
    for entry in Compiler.CSimp.ext.ext.getModuleEntries env idx do
      let e := match entry with | .global e | .scoped _ e => e
      if e.fromDeclName == c && !targets.contains e.toDeclName then
        targets := e.toDeclName :: targets
  return targets

/-- The constants that the code of `c` may run. The proofs in it do not run. -/
private def runs (env : Environment) (c : Name) : List Name :=
  let used := match env.find? c with
    | none | some (.thmInfo _) => []
    | some info => info.type.getUsedConstants.toList ++
        ((info.value? (allowOpaque := true)).map fun v => v.getUsedConstants.toList).getD []
  let implementations := (Compiler.getImplementedBy? env c).toList ++ [Compiler.mkUnsafeRecName c] ++
    csimpTargets env c
  used ++ implementations.filter env.contains

/-- `true` when the code of `model` may run a constant of `specs`. Only a constant of a module of
    `modules`, which import the specs, can name one of them. -/
private def runsSpec (env : Environment) (modules specs : NameSet) (model : Name) : Bool := Id.run do
  let mut todo := [model]
  let mut seen : NameSet := {}
  while let c :: rest := todo do
    todo := rest
    if specs.contains c then return true
    if seen.contains c then continue
    seen := seen.insert c
    if (moduleOf env c).any modules.contains then todo := runs env c ++ todo
  return false

/-- For each of `refs`, the constants of its `specs` that generated code may replace by the function that
    its model translates, with their modules: the code that a replaced spec runs must not run a replaced spec. -/
def replaceable (env : Environment) (refs : Array ObligationRef) : Array (Array (Name × Name)) := Id.run do
  let specs : NameSet := refs.foldl (fun s r => r.specs.foldl NameSet.insert s) {}
  let mut modules : NameSet := specs.foldl (fun s spec => ((moduleOf env spec).map s.insert).getD s) {}
  for (module, data) in env.header.moduleNames.zip env.header.moduleData do
    if data.imports.any fun i => modules.contains i.module then modules := modules.insert module
  return refs.map fun r =>
    if r.specs.isEmpty || !env.contains r.model || runsSpec env modules specs r.model then #[]
    else r.specs.filterMap fun spec => (moduleOf env spec).map (spec, ·)

private def sameType (a b : Expr) : MetaM Bool := withReducible (isDefEq a b)

/-- The parameter types of `fn` at `args`. -/
private def domains (fn : Expr) (args : Array Expr) : MetaM (Array Expr) := do
  let mut type ← inferType fn
  let mut found := #[]
  for arg in args do
    let .forallE _ domain body _ ← whnf type | throwError "not a function"
    found := found.push domain
    type := body.instantiate1 arg
  return found

/-- The number that the cast of a natural number to an integer casts. -/
private def natOfInt? (e : Expr) : Option Expr :=
  match e.getAppFnArgs with
  | (``Nat.cast, #[.const ``Int [], _, n]) | (``Int.ofNat, #[n]) => some n
  | _ => none

/-- Whether the obligation `statement`, `∀ xs, model xs = spec xs`, is about every argument of `spec`, with
    the types of `spec` up to reducible definitions. The elaborator also states it with a coercion of an
    argument or of the result, with the default value of a parameter, and at an instance of a polymorphic
    spec, and the proof then says nothing about the other values of `spec`. The `Int` that a model returns may be the
    cast of the `Nat` of `spec`, which are the same number. `spec` may be an instance of the spec of `statement`. -/
def sameValues (ok : Array Name) (statement model spec : Name) : MetaM Bool := do
  let some info := (← getEnv).find? statement | return false
  let some value := info.value? | return false
  let levels ← info.levelParams.mapM fun _ => mkFreshLevelMVar
  let spec ← mkConstWithFreshMVarLevels spec
  forallTelescope (← inferType spec) fun ys result => do
    let (_, _, body) ← forallMetaTelescope (value.instantiateLevelParams info.levelParams levels)
    let some (_, lhs, rhs) := body.consumeMData.eq? | return false
    let rhs := rhs.consumeMData
    let wrapped := rhs.getAppFn.constName?.any ok.contains
    let rhs := if wrapped then rhs.appArg!.consumeMData else rhs
    let applied := mkAppN spec ys
    let cast := natOfInt? rhs
    unless ← withReducible (isDefEq ((cast.getD rhs).consumeMData) applied) do return false
    let lhs ← instantiateMVars lhs.consumeMData
    unless lhs.getAppFn.isConstOf model do return false
    let args := lhs.getAppArgs
    unless args.filter ys.contains == ys do return false
    for (arg, type) in args.zip (← domains lhs.getAppFn args) do
      if ys.contains arg then
        unless ← sameType type (← inferType arg) do return false
    let returned ← inferType lhs
    let returned ← if wrapped then (·.appArg!) <$> whnfR returned else pure returned
    if cast.isSome then return (← sameType returned (mkConst ``Int)) && (← sameType result (mkConst ``Nat))
    sameType returned result

def judgeAll (policy : Policy) (sysroot : FilePath) (env : Environment) (refs : Array ObligationRef)
    (rejected : NameSet := {}) : IO (Array Judgement) := do
  let judge ← Judge.new policy sysroot env rejected
  let ctx : Core.Context := {fileName := "<leanfran>", fileMap := default, maxHeartbeats := 0}
  let judged : MetaM (Array Judgement) := do
    (refs.zip (replaceable env refs)).mapM fun (r, specs) => do
      let specs ← specs.filterM fun (spec, _) =>
        try sameValues policy.ok r.statement r.model spec <&&> policy.replaces spec catch _ => pure false
      return {← checkObligation judge r with specs}
  return (← judged.run'.toIO ctx {env}).1

def readRefs (file : String) : IO (Except (UInt32 × String) (Array ObligationRef)) := do
  match ← (IO.FS.readFile file).toBaseIO with
  | .error error => return .error (Cli.Exit.content, Cli.Exit.fileError file error)
  | .ok text =>
    return (Json.parse text >>= fromJson?).mapError fun message => (Cli.Exit.usage, s!"{file}: {message}")

def options : Array Cli.Opt := #[
  {name := "--modules", arity := .many, metavar := "<Name>", required := true
   description := "Modules with the obligations and their proofs."},
  {name := "--obligations", metavar := "<file>", required := true
   description := "JSON array of {\"model\": <Lean name>, \"label\": <label>, \"specs\"?: [<Lean name>]}."},
  {name := "--rejected", arity := .many, metavar := "<Name>=<file>"
   description := "Modules with proofs, and their files, that Lean rejects: those of their proofs without errors count."},
  {name := "--search-path", arity := .many, metavar := "<dir>", description := "More .olean search directories."}]

def check (policy : Policy) (obligations : String) (modules : Array Name) (searchPath : Array FilePath)
    (sysroot? : Option FilePath := none) (rejected : Array RejectedModule := #[]) : IO UInt32 := do
  let refs ← match ← readRefs obligations with
    | .ok refs => pure refs
    | .error (code, message) => return ← Cli.Exit.fail code message
  let sysroot ← sysroot?.getDM findSysroot
  initSearchPath sysroot searchPath.toList
  let rejected := (← rejected.filterM (·.elaborate)).map (·.name)
  match ← Module.importAll searchPath (modules ++ rejected) (sysroot? := sysroot) with
  | .error module => Cli.Exit.fail Cli.Exit.content (Module.missingOlean module)
  | .ok env =>
    IO.println (toJson (← judgeAll policy sysroot env refs (rejected.foldl NameSet.insert {}))).compress
    return Cli.Exit.ok

def moduleNames (parsed : Cli.Parsed) : Except String (Array Name) :=
  (parsed.many "--modules").mapM (Module.optionName "--modules")

def rejectedModules (parsed : Cli.Parsed) : Except String (Array RejectedModule) :=
  (parsed.many "--rejected").mapM fun text => do
    let name :: file := text.splitOn "=" | throw s!"expected '--rejected <Name>=<file>', got '--rejected {text}'"
    if file.isEmpty then throw s!"expected '--rejected <Name>=<file>', got '--rejected {text}'"
    return {name := ← Module.optionName "--rejected" name, file := "=".intercalate file}

def run (lang : String) (policy : Policy) (parsed : Cli.Parsed) : IO UInt32 := do
  match (do return (← moduleNames parsed, ← rejectedModules parsed) : Except String _) with
  | .ok (modules, rejected) =>
    check policy (parsed.getD "--obligations" "") modules ((parsed.many "--search-path").map FilePath.mk)
      (rejected := rejected)
  | .error message => Cli.Exit.usageError s!"leanfran --lang {lang} obligations check" message

def command (lang : String) (policy : Policy) : Cli.Command := {
  name := "obligations check"
  summary := "Check the proofs of the obligations."
  options
  details := "Prints a JSON array of {\"model\", \"label\", \"status\", \"detail\"?, \"axioms\"?, \"file\"?, \"line\"?, \"column\"?, \"specs\"?}.\n" ++
    "\"specs\" has the {\"spec\", \"module\"} of the specs that the generated code may replace when the obligation is proved."
  run := run lang policy }

/-- A declaration of a module. `theorems` has its theorems and the axioms that it declares. -/
structure Declaration where
  name : Name
  position : Position
  theorems : Array Name := #[]
  values : Array Name := #[]

private def lastPart : Name → String
  | .str _ part => part
  | _ => ""

/-- The declarations of `module` with theorems or values, and with `axioms` those that are axioms. -/
def declarations (module : Name) (axioms : Bool := true) : MetaM (Array Declaration) := do
  let env ← getEnv
  let some idx := env.getModuleIdx? module | return #[]
  let some data := env.header.moduleData[idx.toNat]? | return #[]
  let mut found : Std.HashMap Name Declaration := {}
  for constant in data.constNames do
    let some info := env.find? constant | continue
    let isTheorem := info matches .thmInfo _ || (axioms && info matches .axiomInfo _)
    unless isTheorem || info matches .defnInfo _ | .opaqueInfo _ do continue
    let mut name := constant
    if !isTheorem || (lastPart constant).startsWith "_proof_" then
      while (← findDeclarationRanges? name).isNone && !name.isAnonymous do name := name.getPrefix
    let some ranges ← findDeclarationRanges? name | continue
    let declaration := found.getD name {name, position := ranges.selectionRange.pos}
    found := found.insert name <| if isTheorem then {declaration with theorems := declaration.theorems.push constant}
      else {declaration with values := declaration.values.push constant}
  return found.valuesArray.qsort fun a b =>
    a.position.lt b.position || (!b.position.lt a.position && a.name.lt b.name)

private def proofAxioms (constant : Name) : MetaM (Array Name) := do
  let env ← getEnv
  let some info := env.find? constant | return #[]
  let value := (info.value? (allowOpaque := true)).map (·.getUsedConstants) |>.getD #[]
  let axioms ← (info.type.getUsedConstants ++ value).foldlM (init := #[]) fun axioms used => do
    match env.find? used with
    | some (.axiomInfo _) => return axioms.push used
    | some (.thmInfo _) => return axioms ++ (← collectAxioms used)
    | _ => return axioms
  return if info.isUnsafe then axioms.filter (· == ``sorryAx) else axioms

structure TheoremJudgement where
  module : Name
  name : Name
  status : Status
  detail : String := ""
  axioms : Array String := #[]
  position : Position
  deriving Inhabited

instance : ToJson TheoremJudgement where
  toJson j := Json.mkObj <| [("module", toJson j.module.toString), ("name", toJson j.name.toString),
    ("status", toJson j.status), ("line", toJson j.position.line), ("column", toJson j.position.column)] ++
    (if j.detail.isEmpty then [] else [("detail", toJson j.detail)]) ++
    (if j.axioms.isEmpty then [] else [("axioms", toJson j.axioms)])

def TheoremJudgement.text (j : TheoremJudgement) : String :=
  let reason := match j.status with
    | .failed => s!": {j.detail}"
    | .axioms => ": " ++ ", ".intercalate (j.axioms.filter fun a => !standardAxioms.any (·.toString == a)).toList
    | _ => ""
  s!"{moduleFile j.module}:{j.position.line}:{j.position.column}: error: {j.name}: {j.status}{reason}"

private def hasDeclRange (env : Environment) (name : Name) : Bool :=
  (declRangeExt.find? (level := .exported) env name).isSome ||
    (declRangeExt.find? (level := .server) env name).isSome

private def replaced (env : Environment) (lang : String) (name : Name) : Bool := Id.run do
  unless hasDeclRange env name && !name.isInternalDetail do return false
  if (Compiler.getImplementedBy? env name).isSome then return true
  let twin := Compiler.mkUnsafeRecName name
  if env.contains twin && hasDeclRange env twin then return true
  let some data := getExternAttrData? env name | return false
  let [.standard `all symbol] := data.entries | return true
  let schemes := match lang with
    | "python" => [lang, "py"]
    | "rust" => [lang, "rs"]
    | "typescript" => [lang, "ts"]
    | "clojure" => [lang, "clj", "clj&"]
    | _ => [lang]
  return lang.isEmpty || !schemes.any fun scheme =>
    (symbol.dropPrefix? (scheme ++ ":")).any fun target => !target.isEmpty

def checkDeclaration (judge : Judge) (module : Name) (d : Declaration) : MetaM (Option TheoremJudgement) := do
  let name := (privateToUserName? d.name).getD d.name |>.replacePrefix module .anonymous
  if !judge.toolchain.contains module && d.values.any (replaced (← getEnv) judge.policy.lang) then
    return some {module, name, status := .replaced, position := d.position}
  if judge.policy.replay then
    for thm in d.theorems do
      if let some detail ← rejection judge (← getEnv) thm then
        return some {module, name, status := .failed, detail, position := d.position}
  let axioms := (← d.theorems.flatMapM collectAxioms) ++ (← d.values.flatMapM proofAxioms)
  let status := axiomStatus axioms
  if status == .proved then return none
  let axioms := (axioms.map toString).toList.eraseDups.toArray.qsort (· < ·)
  return some {module, name, status, axioms, position := d.position}

def unprovedTheorems (judge : Judge) (module : Name) : MetaM (Array TheoremJudgement) := do
  (← declarations module (axioms := !judge.toolchain.contains module)).filterMapM (checkDeclaration judge module)

private def judgeModules (policy : Policy) (sysroot : FilePath) (env : Environment) (modules : Array Name) :
    IO (Array TheoremJudgement) := do
  let judge ← Judge.new policy sysroot env
  let ctx : Core.Context := {fileName := "<leanfran>", fileMap := default, maxHeartbeats := 0}
  return (← ((modules.flatMapM (unprovedTheorems judge)).run').toIO ctx {env}).1

def judgeTheorems (policy : Policy) (modules : Array Name) (searchPath : Array FilePath)
    (sysroot? : Option FilePath := none) : IO (Except Name (Array TheoremJudgement)) := do
  let sysroot ← sysroot?.getDM findSysroot
  let judge := fun (modules : Array Name) => do
    match ← Module.importAll searchPath modules (loadExts := false) (sysroot? := sysroot?) with
    | .error module => return .error module
    | .ok env => return .ok (← judgeModules policy sysroot env modules)
  let modules := Module.distinct modules
  if modules.size < 2 then return ← judge modules
  try judge modules
  catch _ =>
    let mut found := #[]
    for module in modules do
      match ← judge #[module] with
      | .error module => return .error module
      | .ok judged => found := found ++ judged
    return .ok found

def runTheorems (lang : String) (policy : Policy) (parsed : Cli.Parsed) : IO UInt32 := do
  let modules ← match moduleNames parsed with
    | .ok modules => pure modules
    | .error message => return ← Cli.Exit.usageError s!"leanfran --lang {lang} theorems check" message
  match ← judgeTheorems {policy with lang} modules ((parsed.many "--search-path").map FilePath.mk) with
  | .error module => Cli.Exit.fail Cli.Exit.content (Module.missingOlean module)
  | .ok judged =>
    if parsed.get? "--output" == some "json" then IO.println (toJson judged).compress
    else for j in judged do IO.println j.text
    return if judged.isEmpty then Cli.Exit.ok else Cli.Exit.unmet

def theoremsCommand (lang : String) (policy : Policy) : Cli.Command := {
  name := "theorems check"
  summary := "Check that the theorems of Lean modules, and the proofs inside their definitions, are proved and that the modules declare no axiom."
  options := #[
    {name := "--modules", arity := .many, metavar := "<Name>", required := true, description := "Lean modules with the theorems."},
    {name := "--output", choices := #["json", "text"], default? := some "text", description := "The form of the output."},
    {name := "--search-path", arity := .many, metavar := "<dir>", description := "More .olean search directories."}]
  details := "Prints each declaration that is not proved, as a line `<file>:<line>:<column>: error: <name>: <status>` or as an\n" ++
    "element {\"module\", \"name\", \"status\", \"line\", \"column\", \"detail\"?, \"axioms\"?} of a JSON array."
  run := runTheorems lang policy }

end Leanfran.Check
