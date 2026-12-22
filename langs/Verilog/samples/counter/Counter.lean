import Std.Tactic.BVDecide

namespace Counter

structure State where
  count : UInt8
  /-- The count has been limited since the last `clear`. -/
  saturated : Bool

structure Input where
  step : UInt8
  clear : Bool

def next (s : State) (x : Input) : State :=
  let sum := s.count + x.step
  if x.clear then {count := 0, saturated := false}
  else if sum < s.count then {count := 255, saturated := true}
  else {s with count := sum}

/-- A counter that stops at 255 instead of wrapping. The output is the new state. -/
def counter (s : State) (x : Input) : State × State :=
  let s := next s x
  (s, s)

def start : State := {count := 0, saturated := false}

theorem never_wraps (s : State) (step : UInt8) : s.count ≤ (next s {step, clear := false}).count := by
  simp only [next]
  bv_decide

theorem exact_below_limit (s : State) (step : UInt8) :
    (next s {step, clear := false}).count.toUInt16 = min (s.count.toUInt16 + step.toUInt16) 255 := by
  simp only [next, min]
  bv_decide

end Counter
