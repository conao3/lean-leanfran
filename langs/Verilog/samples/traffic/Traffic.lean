namespace Traffic

/-- The light, with the cycles that it stays. -/
inductive Phase where
  | red
  | green (rest : BitVec 2)
  | amber (rest : BitVec 1)

structure Lamps where
  red : Bool
  amber : Bool
  green : Bool

/-- A pedestrian light: `request` asks a red light to become green for 4 cycles and then amber for 2. -/
def next (phase : Phase) (request : Bool) : Phase :=
  match phase with
  | .red => if request then .green 3 else .red
  | .green rest => if rest == 0 then .amber 1 else .green (rest - 1)
  | .amber rest => if rest == 0 then .red else .amber (rest - 1)

def lamps : Phase → Lamps
  | .red => {red := true, amber := false, green := false}
  | .green _ => {red := false, amber := false, green := true}
  | .amber _ => {red := false, amber := true, green := false}

def controller (phase : Phase) (request : Bool) : Phase × Lamps :=
  (next phase request, lamps phase)

def start : Phase := .red

theorem one_lamp (phase : Phase) (request : Bool) :
    let out := (controller phase request).2
    out.red.toNat + out.amber.toNat + out.green.toNat = 1 := by
  cases phase <;> rfl

/-- The cycles before the light is red, when nobody asks for green. -/
def remaining : Phase → Nat
  | .red => 0
  | .amber rest => rest.toNat + 1
  | .green rest => rest.toNat + 3

theorem remaining_decreases (phase : Phase) : remaining (next phase false) = remaining phase - 1 := by
  match phase with
  | .red => rfl
  | .amber rest => revert rest; decide
  | .green rest => revert rest; decide

end Traffic
