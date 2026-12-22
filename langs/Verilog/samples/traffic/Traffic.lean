namespace Traffic

inductive Light where
  | red
  | green
  | amber
  deriving BEq, DecidableEq

structure State where
  light : Light
  /-- Cycles that the light stays. -/
  timer : UInt8

structure Lamps where
  red : Bool
  amber : Bool
  green : Bool

/-- A pedestrian light: `request` asks a red light to become green for 4 cycles and then amber for 2. -/
def next (s : State) (request : Bool) : State :=
  match s.light with
  | .red => if request then ⟨.green, 3⟩ else s
  | .green => if s.timer == 0 then ⟨.amber, 1⟩ else {s with timer := s.timer - 1}
  | .amber => if s.timer == 0 then ⟨.red, 0⟩ else {s with timer := s.timer - 1}

def lamps (light : Light) : Lamps :=
  {red := light == .red, amber := light == .amber, green := light == .green}

def controller (s : State) (request : Bool) : State × Lamps :=
  (next s request, lamps s.light)

theorem one_lamp (s : State) (request : Bool) :
    let out := (controller s request).2
    out.red.toNat + out.amber.toNat + out.green.toNat = 1 := by
  cases h : s.light <;> simp [controller, lamps, h] <;> decide

theorem green_after_request (s : State) (h : s.light = .red) : (next s true).light = .green := by
  simp [next, h]

end Traffic
