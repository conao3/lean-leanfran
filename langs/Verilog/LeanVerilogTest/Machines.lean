/-! Step functions that the differential tests generate as clocked modules. -/

namespace Machines

structure Accumulator where
  total : UInt32
  count : BitVec 6
  peak : Option UInt8

structure Report where
  mean : Bool
  total : UInt32
  count : BitVec 6
  peak : Option UInt8

def accumulate (s : Accumulator) (x : Option UInt8) : Accumulator × Report :=
  let next := match x with
    | none => s
    | some v => {
        total := s.total + v.toUInt32, count := s.count + 1
        peak := match s.peak with
          | none => some v
          | some p => some (max p v) }
  (next, {mean := next.total > 1000, total := s.total, count := next.count, peak := s.peak})

inductive Light where
  | red
  | green
  | amber
  deriving BEq

def light (s : Light × UInt8) (car : Bool) : (Light × UInt8) × Light :=
  let (color, timer) := s
  let next := match color with
    | .red => if car then (.green, 5) else (.red, timer)
    | .green => if timer == 0 then (.amber, 2) else (.green, timer - 1)
    | .amber => if timer == 0 then (.red, 0) else (.amber, timer - 1)
  (next, color)

def lfsr (s : UInt16) (seed : Option UInt16) : UInt16 × UInt16 :=
  let next := match seed with
    | some v => if v == 0 then 1 else v
    | none => (s >>> 1) ^^^ (if s &&& 1 == 1 then 0xB400 else 0)
  (next, s ^^^ next)

def multiplyAdd (s : BitVec 64) (x : BitVec 32 × BitVec 32) : BitVec 64 × BitVec 64 :=
  let next := s + x.1.setWidth 64 * x.2.setWidth 64
  (next, s)

def accumulateInit : Accumulator := {total := 1000 - 7, count := 60, peak := none}
def lightInit : Light × UInt8 := (.amber, 3)
def lfsrInit : UInt16 := 0xACE1
def multiplyAddInit : BitVec 64 := BitVec.ofNat 64 (2 ^ 40 + 5)

/-- A state with a payload for each constructor. -/
inductive Transfer where
  | idle
  | receive (left : BitVec 3) (sum : UInt8)
  | done (result : Except Bool UInt8)

inductive Command where
  | start (length : BitVec 3)
  | data (byte : UInt8)
  | abort
  | acknowledge

def transfer (s : Transfer) (c : Command) : Transfer × Option (Except Bool UInt8) :=
  match s, c with
  | .idle, .start n => (if n == 0 then .done (.ok 0) else .receive n 0, none)
  | .receive .., .abort => (.done (.error true), none)
  | .receive n sum, .data b =>
    let sum := sum + b
    (if n == 1 then .done (if sum == 0 then .error false else .ok sum) else .receive (n - 1) sum, none)
  | .done r, .acknowledge => (.idle, some r)
  | s, _ => (s, none)

def transferInit : Transfer := .receive 2 9

def saturate (s : UInt8 × Bool) (x : BitVec 4 × Bool) : (UInt8 × Bool) × (UInt8 × Bool) :=
  let sum := s.1.toNat + x.1.toNat
  let next := if x.2 then (0, false) else if sum > 255 then (255, true) else (sum.toUInt8, s.2)
  (next, next)

def saturateInit : UInt8 × Bool := (250, false)

/-- A step without input ports, and one without state. -/
def ticks (s : BitVec 5) (_ : Unit) : BitVec 5 × Bool := (s + 1, s == 31)
def ticksInit : BitVec 5 := 29

def registered (_ : Unit) (x : UInt8 × UInt8) : Unit × UInt8 := ((), x.1 * x.2)
def registeredInit : Unit := ()

/-- The output has no bits, and the names of the input ports are those of registers. -/
def silent (s : UInt8) (state : UInt8) : UInt8 × Unit := (s + state, ())
def silentInit : UInt8 := 0

def bank (s : Vector (Fin 5) 3) (inputData : Fin 3 × Fin 5) : Vector (Fin 5) 3 × Fin 5 :=
  let (i, x) := inputData
  (s.set i.val x i.isLt, s.get i)

def bankInit : Vector (Fin 5) 3 := Vector.ofFn fun i => ⟨i.val, Nat.lt_trans i.isLt (by decide)⟩

end Machines
