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
