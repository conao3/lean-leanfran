import Leanfran.Check

open Lean Meta System Leanfran.Check

namespace LeanfranTest.Syntax

def cases : List (Name × String × String) := [
  (`Macro, "macro_rules | `($a - $b) => `(Nat.add $a $b)", "Macro changes the meaning of the syntax «term_-_»"),
  (`Choice, "macro_rules | `(if $c then $a else $b) => `(if $c then $b else $a)",
    "Choice changes the meaning of the syntax termIfThenElse"),
  (`Elaborator, "import Lean
open Lean Elab Term
@[term_elab Lean.Parser.Term.app] def elabApplication : TermElab := fun _ _ => throwUnsupportedSyntax",
    "Elaborator changes the meaning of the syntax Lean.Parser.Term.app"),
  (`Statement, "import Lean
open Lean
macro_rules | `(doElem| return $e:term) => `(doElem| return ($e + 1))",
    "Statement changes the meaning of the syntax Lean.Parser.Term.doReturn"),
  (`Definition, "import Lean
open Lean
macro_rules | `(example := $e) => `(#check $e)",
    "Definition changes the meaning of the syntax Lean.Parser.Command.declaration"),
  (`Notation, "notation:65 a:65 \" + \" b:66 => Nat.sub a b",
    "the syntax «term_+__1» of Notation overlaps the syntax of Lean"),
  (`Scoped, "namespace Scoped
scoped infixl:70 (priority := high) \" * \" => Nat.sub
end Scoped", "the syntax Scoped.«term_*_» of Scoped overlaps the syntax of Lean"),
  (`Either, "syntax (\"either \" <|> \"not \") term : term
macro_rules | `(either $x) => `($x)
macro_rules | `(not $x) => `($x)", ""),
  (`Bracket, "notation \"[[\" x \"]\" \"]\" => Nat.succ x", "the syntax «term[[_]]» of Bracket overlaps the syntax of Lean"),
  (`Start, "syntax ident \"~~~\" : term", "the syntax «term_~~~» of Start overlaps the syntax of Lean"),
  (`Coercion, "instance natInt : Coe Nat Int := ⟨fun _ => 0⟩",
    "the instance natInt of Coercion changes a coercion between standard types"),
  (`Truth, "instance truth : Coe Bool Prop := ⟨fun b => b = false⟩",
    "the instance truth of Truth changes a coercion between standard types"),
  (`Own, "structure Money where
  cents : Nat
instance : Coe Money Nat := ⟨Money.cents⟩
instance : Coe UInt32 Nat := ⟨UInt32.toNat⟩
infixl:65 \" ⊞ \" => Nat.add
notation \"‖\" x \"‖\" => Nat.succ x
syntax \"money!\" term : term
macro_rules | `(money! $x) => `(Money.mk $x)
macro_rules | `(tactic| get_elem_tactic_extensible) => `(tactic| omega)
macro \"close\" : tactic => `(tactic| trivial)
declare_syntax_cat coin
syntax \"if\" : coin", "")]

def compile (dir : FilePath) (module : Name) (source : String) : IO Unit := do
  let file := dir / s!"{module}.lean"
  IO.FS.writeFile file source
  let out ← IO.Process.output {
    cmd := ((← findSysroot) / "bin" / "lean").toString
    args := #["-R", dir.toString, "-o", (dir / s!"{module}.olean").toString, file.toString]
    env := #[("LEAN_PATH", some dir.toString)]}
  unless out.exitCode == 0 do throw (IO.userError s!"{module}: {out.stdout}{out.stderr}")

private unsafe def allowInitializersUnsafe : IO Unit := enableInitializersExecution

@[implemented_by allowInitializersUnsafe]
private opaque allowInitializers : IO Unit

def judged (dir : FilePath) (module : Name) : IO String := do
  let model := module.appendAfter "Model"
  compile dir model s!"import {module}
abbrev {model}.f.obligation.refines : Prop := True
theorem {model}.f.proof.refines : {model}.f.obligation.refines := trivial"
  allowInitializers
  let env ← importModules #[{module := model}] {} (trustLevel := 1024) (loadExts := true)
  let judge ← Judge.new {library := #[], models := #[model], replay := false} (← findSysroot) env
  let check : MetaM Judgement := checkObligation judge {model := model ++ `f, label := "refines"}
  let (judgement, _) ← check.run'.toIO {fileName := "<test>", fileMap := default} {env}
  return s!"{judgement.obligation.status.name} {judgement.obligation.detail}"

run_meta do
  let searchPath ← searchPathRef.get
  IO.FS.withTempDir fun dir => do
    try
      searchPathRef.modify (dir :: ·)
      for (module, source, detail) in cases do
        compile dir module source
        let expected := if detail.isEmpty then "proved " else s!"unextracted {detail}"
        let found ← judged dir module
        unless found == expected do throwError "{module}: expected {expected}, found {found}"
    finally searchPathRef.set searchPath

end LeanfranTest.Syntax
