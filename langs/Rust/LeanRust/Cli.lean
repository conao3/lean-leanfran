import Leanfran.Header
import LeanRust
import LeanRust.Embed
import Leanfran.Check
import Leanfran.Module
import Leanfran.Version

open Lean LeanRust Leanfran
open Leanfran.Cli (Parsed)
open Leanfran.Module (Job Language Summary)

namespace LeanRust.Cli

/-- Version of the generated code. Raise it when the emitted code changes; the build script of
    leanfran-build and `cargo leanfran scan` check it and put it into the cache keys. -/
def generatorVersion : String := "7"

structure Options where
  runtimePath : String
  facadePath : String
  internalOnly : Bool

structure Data where
  modelNs? : Option Name

/-- The definitions of `mod` exported by default: public, written in the source (with a declaration
    range), not instances or their auxiliary definitions, with IR. -/
def defaultRoots (env : Environment) (mod : Name) : Array Name := Id.run do
  let some idx := env.getModuleIdx? mod | return #[]
  let mut out := #[]
  for c in env.header.moduleData[idx.toNat]!.constNames do
    if isPrivateName c || c.isInternalDetail || isAuxRecursor env c then continue
    if Meta.isInstanceCore env c || Meta.isInstanceCore env c.getPrefix then continue
    if (declRangeExt.find? (level := .exported) env c).isNone then continue
    if (IR.findEnvDecl env c).isSome then out := out.push c
  return out

/-- The first line of the generated files. -/
def firstLine (module? : Option String) : String :=
  s!"// {({lang := "rust", generator := generatorVersion, module?} : Leanfran.Header).text}\n"

def header (mod : Name) (runtimePath : String) : String :=
  firstLine mod.toString ++
  s!"#[allow(unused_imports)]\nuse {runtimePath} as rt;\n#[allow(unused_imports)]\nuse rt::Obj;\n\n"

def emit (o : Options) (groups : IO.Ref (Std.HashMap String SharedTypes)) (job : Job Data) : CoreM Summary := do
  let env ← getEnv
  let failed (message : String) : Summary := .failure job.module Leanfran.Cli.Exit.content message
  let some idx := env.getModuleIdx? job.module | return failed s!"module not imported: {job.module}"
  let roots := if job.roots.isEmpty then defaultRoots env job.module else job.roots
  let declaredTypes := if job.path?.isNone then #[] else env.header.moduleData[idx.toNat]!.constNames.filter fun c =>
    !isPrivateName c && !c.isInternalDetail && match env.find? c with
      | some (.inductInfo i) => i.numParams == 0
      | _ => false
  let shared ← match job.typeGroup? with
    | some group => pure ((← groups.get).getD group {})
    | none => pure {}
  let typePaths := job.typeModules.map fun t => (t.ns, t.target)
  let result ← try
      (generate roots (job.namespace?.getD job.module) typePaths o.facadePath o.internalOnly job.data.modelNs?
        declaredTypes job.path? shared).run'
    catch e => pure (.error (← e.toMessageData.toString))
  match result with
  | .error e => return failed e
  | .ok out =>
    let missing := out.externs.filter (!runtimeExterns.contains ·)
    unless missing.isEmpty do
      return failed s!"externs not in the runtime: {", ".intercalate missing.toList}"
    let files ← job.write (header job.module o.runtimePath ++ out.items)
    if let some group := job.typeGroup? then groups.modify (·.insert group out.shared)
    return {
      module := job.module.toString, files
      functions := out.decls.filterMap fun
        | .fdecl (f := f) .. => some {lean := f.toString, name := fnName f}
        | .extern .. => none
      externs := out.externs
      skipped := out.skipped.map fun s => {name := s.name.toString, reason := s.reason}
      data := Json.mkObj [("public", Json.arr (out.publics.map fun (l, r) =>
        Json.mkObj [("lean", toString l), ("name", r)]))] }

def modelNamespace (parsed : Parsed) : Except String (Option Name) :=
  (parsed.get? "--model-namespace").mapM (Module.optionName "--model-namespace")

def moduleGenerate : Language Data := {
  lang := "rust"
  summary := "Generate a Rust module for functions of a Lean module."
  target := "<path>"
  runOptions := #[
    {name := "--model-namespace", metavar := "<Name>"
     description := "Namespace of the crate's Aeneas model, whose types are the crate's Rust types (crate::<module>::<Type>)."},
    {name := "--runtime-path", metavar := "<path>", default? := some "::leanfran::runtime"
     description := "Rust path of the runtime."},
    {name := "--facade-path", metavar := "<path>", default? := some "::leanfran"
     description := "Rust path of the leanfran crate."},
    {name := "--internal-only", arity := .flag, description := "Do not generate public functions."}]
  details := "The keys of a --batch job are module, output_file, roots, namespace, type_modules ({\"namespace\", \"target\"}),\n" ++
    "model_namespace, path (the Rust path of the generated module), and type_group (jobs that share types)."
  keys := #["model_namespace"]
  read := fun parsed fields => do
    let modelNs? ← match ← fields.string? "model_namespace" with
      | some text => match Module.leanName text with
        | some name => pure (some name)
        | none => throw s!"'model_namespace': '{text}' is not a Lean name"
      | none => modelNamespace parsed
    return {modelNs?}
  parse := fun parsed => return {modelNs? := ← modelNamespace parsed}
  check := fun job => if job.typeGroup?.isSome && job.path?.isNone then throw "'type_group' requires 'path'" else pure ()
  emit := fun parsed => return emit {
    runtimePath := parsed.getD "--runtime-path" "", facadePath := parsed.getD "--facade-path" ""
    internalOnly := parsed.flag "--internal-only" } (← IO.mkRef {}) }

/-- Rust module name of a Lean module: `RomanNumerals.Basic` → `roman_numerals_basic`. -/
def rustModName (m : Name) : String :=
  rustIdent ("_".intercalate (m.components.map fun c => sanitize (snakeCase (componentString c))))

partial def oleanModules (root : System.FilePath) (dir : System.FilePath) (pre : Name) : IO (Array Name) := do
  let mut out := #[]
  for e in ← dir.readDir do
    if ← e.path.isDir then
      out := out ++ (← oleanModules root e.path (pre.str e.fileName))
    else if e.fileName.endsWith ".olean" then
      out := out.push (pre.str (e.path.fileStem.getD ""))
  return out

/-- `mod.rs` declaring the generated modules of a directory. -/
def modRs (names : Array String) : String :=
  firstLine none ++ "\n" ++
    String.join ((names.qsort (· < ·)).toList.map fun name =>
      s!"#[allow(dead_code, non_snake_case, non_camel_case_types, unused_imports, unused_parens, unused_qualifications, unsafe_op_in_unsafe_fn, clippy::all)]\npub mod {name};\n")

def policy : Check.Policy := {library := #[`Aeneas, `Mathlib], models := #[`LeanRustGen]}

def lakeEnv (lake : String) (lakeDir : System.FilePath) (name : String) : IO String := do
  let out ← IO.Process.output {cmd := lake, args := #["env", "printenv", name], cwd := lakeDir}
  if out.exitCode != 0 then
    IO.eprint out.stderr
    throw (IO.userError s!"{lake} env printenv {name} failed in {lakeDir} ({out.exitCode})")
  return out.stdout.trimAscii.toString

def checkPackage (parsed : Parsed) (lakeDir : System.FilePath) : IO UInt32 := do
  let modules ← match Check.moduleNames parsed with
    | .ok modules => pure modules
    | .error message => return ← Leanfran.Cli.Exit.usageError s!"{moduleGenerate.place} obligations check" message
  unless ← lakeDir.isDir do return ← Leanfran.Cli.Exit.fail Leanfran.Cli.Exit.content s!"not a directory: {lakeDir}"
  let lake := (← IO.getEnv "LAKE").getD "lake"
  let leanPath ← lakeEnv lake lakeDir "LEAN_PATH"
  let paths := (leanPath.splitOn ":").filter (!·.isEmpty) |>.toArray.map System.FilePath.mk
  let sysroot ← lakeEnv lake lakeDir "LEAN_SYSROOT"
  let lib := lakeDir / ".lake" / "build" / "lib" / "lean"
  let modules ← if !modules.isEmpty then pure modules
    else if ← lib.isDir then oleanModules lib lib .anonymous
    else pure #[]
  if modules.isEmpty then return ← Leanfran.Cli.Exit.fail Leanfran.Cli.Exit.content s!"no modules built in {lakeDir}"
  let modules := modules.filter (fun m => !m.toString.endsWith "_Template") |>.qsort (·.toString < ·.toString)
  Check.check policy (parsed.getD "--obligations" "") modules
    ((parsed.many "--search-path").map System.FilePath.mk ++ paths) (some sysroot)

def obligationsCheck : Leanfran.Cli.Command :=
  let shared := Check.command "rust" policy
  { shared with
    options := #[{name := "--lake-dir", metavar := "<dir>"
                  description := "The built Lean package of a crate, whose search path and toolchain are used."}] ++
      shared.options.map fun opt => if opt.name == "--modules" then
        {opt with
          required := false
          description := "Modules with the obligations and their proofs (default: every module of --lake-dir)."} else opt
    run := fun parsed => match parsed.get? "--lake-dir" with
      | some dir => checkPackage parsed dir
      | none =>
        if parsed.flag "--modules" then shared.run parsed
        else Leanfran.Cli.Exit.usageError s!"{moduleGenerate.place} obligations check" "--modules is required" }

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := (Leanfran.Embed.commands (LeanRust.Embed.backend generatorVersion)).filter (·.name == "sync") ++
    #[Leanfran.Module.command moduleGenerate, obligationsCheck, Check.theoremsCommand "rust" policy]
  notes := "sync runs `cargo leanfran scan` in the project." }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanRust.Cli
