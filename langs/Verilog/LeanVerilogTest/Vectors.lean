import LeanVerilogTest.Operations

/-! Definitions that the differential tests generate as Verilog and run with Lean's C backend. -/

namespace Vectors

alu aluU8 UInt8
alu aluU16 UInt16
alu aluU32 UInt32
alu aluU64 UInt64
alu aluI8 Int8
alu aluI16 Int16
alu aluI32 Int32
alu aluI64 Int64

def divideU8 (a b : UInt8) : Division UInt8 := ⟨a / b, a % b⟩
def divideU16 (a b : UInt16) : Division UInt16 := ⟨a / b, a % b⟩
def divideU32 (a b : UInt32) : Division UInt32 := ⟨a / b, a % b⟩
def divideI8 (a b : Int8) : Division Int8 := ⟨a / b, a % b⟩
def divideI16 (a b : Int16) : Division Int16 := ⟨a / b, a % b⟩
def divideI32 (a b : Int32) : Division Int32 := ⟨a / b, a % b⟩
def quotientU64 (a b : UInt64) : UInt64 := a / b
def remainderU64 (a b : UInt64) : UInt64 := a % b
def quotientI64 (a b : Int64) : Int64 := a / b
def remainderI64 (a b : Int64) : Int64 := a % b

structure Casts where
  u8 : UInt8
  u16 : UInt16
  u32 : UInt32
  u64 : UInt64
  i8 : Int8
  i16 : Int16
  i32 : Int32
  i64 : Int64

def castU8 (x : UInt8) : Casts :=
  ⟨x, x.toUInt16, x.toUInt32, x.toUInt64, x.toInt8, x.toInt8.toInt16, x.toInt8.toInt32, x.toInt8.toInt64⟩

def castU64 (x : UInt64) : Casts :=
  ⟨x.toUInt8, x.toUInt16, x.toUInt32, x, x.toUInt8.toInt8, x.toUInt16.toInt16, x.toUInt32.toInt32, x.toInt64⟩

def castI16 (x : Int16) : Casts :=
  ⟨x.toInt8.toUInt8, x.toUInt16, x.toInt32.toUInt32, x.toInt64.toUInt64, x.toInt8, x, x.toInt32, x.toInt64⟩

def castI64 (x : Int64) : Casts :=
  ⟨x.toInt8.toUInt8, x.toInt16.toUInt16, x.toInt32.toUInt32, x.toUInt64, x.toInt8, x.toInt16, x.toInt32, x⟩

def absolute (a : Int8) (b : Int16) (c : Int32) (d : Int64) : Int64 :=
  a.abs.toInt64 + b.abs.toInt64 + c.abs.toInt64 + d.abs

def logarithms (a : UInt8) (b : UInt16) (c : UInt32) (d : UInt64) : UInt64 :=
  a.log2.toUInt64 + b.log2.toUInt64 * 16 + c.log2.toUInt64 * 256 + d.log2 * 65536

def constants (a : Int8) (b : UInt16) : Int8 × UInt16 × UInt16 × Int8 × Bool :=
  (a * -4 + 7, b / 8, b % 10, a >>> 3, a < -100)

def booleans (a b c : Bool) : Bool × Bool × UInt8 :=
  (a && !b || c, a ^^ b, a.toUInt8 + b.toUInt8 + c.toUInt8)

/-- Natural numbers of bounded size between fixed-width values. -/
def average (a b : UInt8) : UInt8 := ((a.toNat + b.toNat + 1) / 2).toUInt8

def saturating (a b : UInt16) : UInt16 := (min (a.toNat * 3 - b.toNat) 65535).toUInt16

def vector1 (a b : BitVec 1) : VectorOps 1 := vectorOps a b
def vector5 (a b : BitVec 5) : VectorOps 5 := vectorOps a b
def vector8 (a b : BitVec 8) : VectorOps 8 := vectorOps a b
def vector12 (a b : BitVec 12) : VectorOps 12 := vectorOps a b
def vector64 (a b : BitVec 64) : VectorOps 64 := vectorOps a b
def vector100 (a b : BitVec 100) : VectorOps 100 := vectorOps a b

def vectorDivide1 (a b : BitVec 1) : VectorDivisions 1 := vectorDivisions a b
def vectorDivide5 (a b : BitVec 5) : VectorDivisions 5 := vectorDivisions a b
def vectorDivide12 (a b : BitVec 12) : VectorDivisions 12 := vectorDivisions a b

/-- The divisor is not 1, by which Icarus Verilog 13.0 divides numbers of more than 64 bits wrongly. -/
def vectorDivide70 (a b : BitVec 70) : BitVec 70 := a / (b &&& ~~~1)

structure Slices where
  joined : BitVec 24
  field : BitVec 5
  wide : BitVec 20
  narrow : BitVec 7
  signed : BitVec 20
  rotatedLeft : BitVec 12
  rotatedRight : BitVec 12
  reversed : BitVec 12
  constantShift : BitVec 12
  third : Bool
  top : Bool
  repeated : BitVec 36
  counted : BitVec 12

def slices (a b : BitVec 12) : Slices := {
  joined := a ++ b, field := a.extractLsb 7 3, wide := a.setWidth 20, narrow := b.setWidth 7
  signed := a.signExtend 20, rotatedLeft := a.rotateLeft 5, rotatedRight := a.rotateRight 3
  reversed := a.reverse, constantShift := (a <<< 3) ||| (b >>> 9), third := a[3], top := a.msb
  repeated := a.replicate 3, counted := a.cpop }

def bitVecCasts (a : BitVec 8) (b : UInt16) (c : Int32) : UInt8 × BitVec 16 × BitVec 32 :=
  (UInt8.ofBitVec a, b.toBitVec, c.toBitVec)

structure Inner where
  flag : Bool
  tag : BitVec 5
  deriving BEq

structure Wrapped where
  value : UInt16

/-- The run-time object keeps these fields in another order. -/
structure Point where
  x : UInt8
  inner : Inner
  y : Int16
  far : UInt64
  only : Wrapped

def move (p : Point) (by' : Option UInt8) : Point :=
  match by' with
  | none => {p with inner.flag := !p.inner.flag}
  | some d => {p with x := p.x + d, y := p.y >>> 2, inner.tag := p.inner.tag + 1, only := ⟨p.only.value * 3⟩}

def checkedDiv (a b : UInt32) : Option UInt32 := if b == 0 then none else some (a / b)

def nested (x : Option (Option UInt8)) (d : UInt8) : Option (Option UInt8) :=
  match x with
  | none => some none
  | some none => none
  | some (some v) => if v < d then some (some (d - v)) else some none

def firstSome (a b : Option Inner) : Option Inner := a <|> b

def chain (a : Option UInt8) (b : UInt8) : Option UInt8 := do
  let x ← a
  guard (x > b)
  let y ← if x == 255 then none else some (x + 1)
  return y * 2

inductive Opcode where
  | add
  | sub
  | xor
  | pass
  | zero
  deriving BEq

def execute (op : Opcode) (a b : UInt16) : UInt16 × Opcode :=
  match op with
  | .add => (a + b, .sub)
  | .sub => (a - b, .xor)
  | .xor => (a ^^^ b, .pass)
  | .pass => (a, .zero)
  | .zero => (0, .add)

def decode (x : UInt8) : Option Opcode :=
  match x with
  | 0 => some .add
  | 1 => some .sub
  | 17 => some .xor
  | 200 => some .pass
  | 255 => some .zero
  | _ => none

def crc8 (crc data : UInt8) : UInt8 := Id.run do
  let mut r := crc ^^^ data
  for _ in [0:8] do
    if r &&& 0x80 != 0 then r := (r <<< 1) ^^^ 0x07 else r := r <<< 1
  return r

def popCount (x : UInt64) : UInt8 := Id.run do
  let mut n := 0
  for i in 0...64 do
    if x.toBitVec.getLsbD i then n := n + 1
  return n

/-- A loop that leaves early on a condition of the input. -/
def firstSet (x : UInt32) : Option UInt8 := Id.run do
  for i in [0:32] do
    if (x >>> i.toUInt32) &&& 1 == 1 then return some i.toUInt8
  return none

def skipping (x : UInt16) : UInt16 := Id.run do
  let mut total := 0
  for i in [0:16:3] do
    let bit := (x >>> i.toUInt16) &&& 1
    if bit == 0 then continue
    if total > 20 then break
    total := total + i.toUInt16 + 1
  return total

def matrix (x : UInt16) : UInt8 := Id.run do
  let mut out : UInt8 := 0
  for i in [0:4] do
    for j in [0:4] do
      if x.toBitVec.getLsbD (4 * i + j) && !x.toBitVec.getLsbD (4 * j + i) then
        out := out ^^^ (1 <<< (i.toUInt8 + j.toUInt8))
  return out

def folded (x : UInt8) : UInt8 :=
  let mix (acc : UInt8) (i : Nat) : UInt8 := acc * 3 + ((x >>> i.toUInt8) &&& 1)
  (List.range 8).foldl mix 1

def isqrt (x : UInt32) : UInt32 := Id.run do
  let mut root := 0
  let mut bit : UInt32 := 0x40000000
  let mut rest := x
  for _ in [0:16] do
    if rest ≥ root + bit then
      rest := rest - (root + bit)
      root := (root >>> 1) + bit
    else
      root := root >>> 1
    bit := bit >>> 2
  return root

@[noinline] def gray (x : UInt8) : UInt8 := x ^^^ (x >>> 1)

@[noinline] def scale (x : UInt8) (k : UInt8) : UInt8 := gray (x * k) + gray k

def helpers (a b : UInt8) : UInt8 := scale a 3 ^^^ scale b (gray a)

def answer : UInt8 := scale 14 3

/-- Verilog keywords and the names of other ports as parameters. -/
def «module» (reg out : UInt8) (wire' : Bool) : UInt8 := if wire' then reg else out

end Vectors
