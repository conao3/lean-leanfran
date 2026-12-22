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

def multiplyAdd (s : BitVec 70) (x : BitVec 35 × BitVec 35) : BitVec 70 × BitVec 70 :=
  let next := s + x.1.setWidth 70 * x.2.setWidth 70
  (next, next)

end Machines
