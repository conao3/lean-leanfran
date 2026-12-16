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
