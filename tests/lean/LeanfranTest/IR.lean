import Leanfran.IR.Analysis

open Lean Leanfran.IRAnalysis

#guard Id.run do
  let edges : Std.HashMap Name TailEdges := .ofList [
    (`a, {direct := {`b, `external}}), (`b, {direct := {`a}}),
    (`loop, {direct := {`loop}}), (`caller, {direct := {`leaf}}),
    (`leaf, {}), (`closure, {apply := true})]
  let (targets, cores) := tailPlan edges false
  let (_, wrapped) := tailPlan edges true
  return targets.size == 3 && [`a, `b, `leaf].all targets.contains &&
    cores.size == 4 && [`a, `b, `caller, `closure].all cores.contains &&
    wrapped.size == 5 && wrapped.contains `leaf

open Lean.IR in
#guard Id.run do
  let tail := FnBody.vdecl ⟨3⟩ .object (.fap `loop #[]) (.ret (.var ⟨3⟩))
  let inner := FnBody.jdecl ⟨2⟩ #[] (.jmp ⟨1⟩ #[]) (.jmp ⟨2⟩ #[])
  let body := FnBody.jdecl ⟨1⟩ #[⟨⟨4⟩, false, .uint8⟩] inner
    (.vdecl ⟨5⟩ .object (.pap `worker #[]) (.case `Bool ⟨5⟩ .object
      #[.default tail, .default (.jmp ⟨1⟩ #[])]))
  let info := analyzeBody body `loop
  let calls := tailEdges (fun _ _ k => k matches .ret _) body {}
  return info.selfTail && info.vars.size == 3 && info.vars[4]? == some .uint8 &&
    info.joins[1]?.map (·.2.2) == some 2 && info.joins[2]?.map (·.2.2) == some 1 &&
    info.recursive.contains 1 && !info.recursive.contains 2 &&
    calls.closures.contains `worker && calls.direct.contains `loop && !calls.direct.contains `worker

open Lean.IR in
#guard Id.run do
  let body := FnBody.vdecl ⟨1⟩ .object (.fap `loop #[]) (.del ⟨2⟩ (.ret (.var ⟨1⟩)))
  let skip : FnBody → FnBody := fun b => match b with | .del _ k => k | _ => b
  let info := analyzeBody body `loop skip (locals := false)
  return info.selfTail && info.vars.isEmpty && !(analyzeBody body `loop).selfTail &&
    !(analyzeBody body `other skip).selfTail

namespace LeanfranTest.IR

open Lean.IR Leanfran.Csimp

private def fn (name : Name) (deps : List Name := []) : Decl :=
  .fdecl name #[] .object
    (deps.foldr (fun c k => .vdecl ⟨1⟩ .object (.fap c #[]) k) .unreachable)
    { maxJp := 0, maxVar := 1 }

#guard Id.run do
  let decls := #[fn `root [`a, `b, `a], fn `a [`root, `leaf], fn `b, fn `leaf, fn `copy]
  let resolve := fun n => decls.find? (fun d => d.name == n)
  let .ok ds := collectWith #[`root] resolve (fun _ => none)
    (fun n => if n == `root then some `copy else none) | return false
  let .error msg := collectWith #[`root] (fun n => if n == `leaf then none else resolve n)
    (fun _ => none) | return false
  return ds.map Decl.name == #[`root, `a, `leaf, `b, `copy] &&
    msg.contains "root -> a -> leaf" && (reaches decls {}).isEmpty

#guard Id.run do
  let .error msg := checkedSpecDecls #[fn `a, fn (specName `a)] {`a} | return false
  return msg.contains "a._leanfran_spec"

initialize sharedValue : IO.Ref Nat ← IO.mkRef 0

#eval show MetaM Unit from do
  let env ← getEnv
  let missing := Decl.extern `missing #[] .object { entries := [] }
  let decls := #[fn `root [`helper], fn `helper [`missing], missing]
  let .error msg := externsOf (fun _ => false) env {} decls
    | throwError "accepted an extern without a symbol"
  unless msg.contains "root -> helper -> missing" do throwError "{msg}"
  let inits := #[fn `root [`helper, ``sharedValue], fn `helper [``sharedValue], fn ``sharedValue]
  let some msg := uninitialized? env inits {} #[`root] | throwError "accepted an uninitialized value"
  unless msg.contains "root -> LeanfranTest.IR.sharedValue" do throwError "{msg}"
  unless (uninitialized? env inits {``sharedValue}).isNone do throwError "rejected a slot"

end LeanfranTest.IR
