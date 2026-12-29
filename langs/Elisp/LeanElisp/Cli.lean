import LeanElisp.Marshal
import Leanfran.Check
import Leanfran.Generate.Backend
import Leanfran.Header
import Leanfran.Module
import Leanfran.Version

open Lean Leanfran Leanfran.IRAnalysis
open Leanfran.Module (Job Language Summary)

namespace LeanElisp.Cli

def generatorVersion : String := "2"

private def validSymbol (s : String) : Bool :=
  s.toList.head?.any Char.isAlpha && s.toList.all fun c => c.isAlphanum || "-_+".contains c

/-- The declarations that `roots` reach. A function with a builtin has no body to visit. -/
private def reachable (env : Environment) (roots : Array Name) : Except String (Array IR.Decl) := do
  let resolve f := (IR.findEnvDecl env f).map fun d =>
    if (builtin? f).isSome then .extern f d.params d.resultType {entries := []} else d
  let decls ← collectWith roots resolve fun _ => none
  if let some reason := uninitialized? env decls then throw reason
  return decls

private def generate (job : Job Unit) : MarshalM (String × Summary) := do
  let env ← getEnv
  let mod := job.module
  let strip := job.namespace?.getD mod
  let mut roots := #[]
  let mut publics := #[]
  let mut skipped := #[]
  let mut names := #[]
  let candidates := if job.roots.isEmpty then Module.defaultRoots env mod else job.roots
  for f in candidates do
    let target := csimpTarget env f
    let some d := IR.findEnvDecl env target | throwError "no IR for {target}"
    let name := kebab mod ++ "-" ++ kebab (stripName strip f)
    if names.contains name then throwError "duplicate Elisp symbol {name}"
    let saved ← get
    try
      let form ← wrapper target d.params name false (← Lean.findDocString? env f)
      publics := publics.push form
      names := names.push name
      roots := roots.push target
    catch e =>
      set saved
      if !job.roots.isEmpty then throw e
      skipped := skipped.push ({name := f.toString, reason := ← e.toMessageData.toString} : Module.Skipped)
  -- A host return type can introduce further proof checks.
  let mut bridges : Std.HashMap Name String := {}
  let mut decls := #[]
  repeat
    let env ← getEnv
    let deciders := (← get).deciders
    decls ← ofExcept (reachable env (roots ++ deciders))
    for d in decls do
      let .extern f ps .. := d | continue
      if bridges.contains f || (builtin? f).isSome then continue
      let some sym := getExternNameFor env `elisp f <|> externSymbol env f | continue
      let some host := sym.dropPrefix? "elisp:" | continue
      unless validSymbol host.toString do throwError "invalid Elisp extern '{sym}'"
      bridges := bridges.insert f (← wrapper f ps host.toString true)
    if deciders.size == (← get).deciders.size then break
  let env ← getEnv
  let (targets, cores) := trampolinePlan decls
  let arities := decls.foldl (fun m d => m.insert d.name d.params.size) ({} : Std.HashMap Name Nat)
  let mut forms := #[]
  let mut externs := #[]
  for d in decls do
    match d with
    | .fdecl f ps _ b _ => forms := forms.push (← ofExcept (function targets cores arities f ps b))
    | .extern f ps .. =>
      if let some host := builtin? f then
        forms := forms.push (defun (internal f) (params ps) (call host (params ps)))
        continue
      let some sym := getExternNameFor env `elisp f <|> externSymbol env f
        | throwError "missing extern symbol for {f}"
      if !externs.contains sym then externs := externs.push sym
      if let some host := sym.dropPrefix? "elisp:" then
        forms := forms.push s!"(declare-function {host} \"ext:elisp\")\n"
        forms := forms.push bridges[f]!
      else
        let xs := ps.toList.filterMap fun p =>
          if p.ty.isErased || p.ty.isVoid then none else some (variableName p.x)
        forms := forms.push (defun (internal f) (params ps) (← ofExcept (primitive sym xs)))
  let header : Header := {lang := "elisp", generator := generatorVersion, module? := some mod.toString}
  let code := ";;; -*- lexical-binding: t; -*-\n;; " ++ header.text ++ "\n\n" ++
    "\n".intercalate ((← get).forms ++ forms ++ publics).toList ++
    s!"\n(provide '{kebab mod})\n"
  return (code, {module := mod.toString, externs, skipped
                 functions := (roots.zip names).map fun (f,n) => {lean := f.toString, name := n}})

def emit (job : Job Unit) : CoreM Summary := do
  try
    let (code, summary) ← ((generate job).run' {module := job.module}).run'
    return {summary with files := ← job.write code}
  catch e => return .failure job.module Leanfran.Cli.Exit.content (← e.toMessageData.toString)

def moduleGenerate : Language Unit := {
  lang := "elisp"
  summary := "Generate a standalone Emacs Lisp file for functions of a Lean module."
  shape := {path := false, typeModules := false}
  read := fun _ _ => pure ()
  parse := fun _ => pure ()
  emit := fun _ => pure emit }

def generateBackend : Leanfran.Generate.Backend := {
  lang := "elisp"
  pathPolicy := .rejected "the module names its functions"
  bindPolicy := .rejected "values use native Emacs Lisp types"
  allowTagKey := false
  caseInsensitiveOutput := true
  constant? := none
  validateEntry := fun _ => pure ()
  defaultOutput := kebab
  validateOutput := fun m => unless validSymbol m.output do throw s!"invalid Elisp output name '{m.output}'"
  outputOf := fun e m => .file (e.outDir / (m.output ++ ".el"))
  jobPath? := fun _ _ => none
  jobFields := fun _ _ _ => [] }

def policy : Check.Policy := {library := #[], models := #[]}

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := #[Module.command moduleGenerate, Check.command "elisp" policy, Check.theoremsCommand "elisp" policy] }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanElisp.Cli
