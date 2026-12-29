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
def divideI8 (a b : Int8) : Division Int8 := ⟨a / b, a % b⟩
def divideI16 (a b : Int16) : Division Int16 := ⟨a / b, a % b⟩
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
def vector0 (a b : BitVec 0) : VectorOps 0 := vectorOps a b
def vector64 (a b : BitVec 64) : VectorOps 64 := vectorOps a b
def vectorDivide1 (a b : BitVec 1) : VectorDivisions 1 := vectorDivisions a b
def vectorDivide5 (a b : BitVec 5) : VectorDivisions 5 := vectorDivisions a b
def vectorDivide8 (a b : BitVec 8) : VectorDivisions 8 := vectorDivisions a b
def vectorDivide12 (a b : BitVec 12) : VectorDivisions 12 := vectorDivisions a b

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

/-! Widths that a run-time value does not have. -/

def widthKept (x : BitVec 16) : BitVec 8 :=
  let y := x ^^^ 0x00ff#16
  y.extractLsb' 4 8

def specialized (x : BitVec 64) : BitVec 32 × BitVec 16 × BitVec 64 :=
  let half := foldHalves (n := 32) x
  (half, foldHalves (n := 16) half, bytesSwapped x (by decide))

def signedParts (x : BitVec 13) (k : BitVec 7) : BitVec 64 × BitVec 13 × Bool :=
  (x.signExtend 64, x.sshiftRight k.toNat, (x.extractLsb' 0 7).slt k)

/-- The amount of a `UInt16` shift is taken modulo 16, and that of a `BitVec 16` shift is not. -/
def shiftKinds (x : UInt16) (k : UInt16) : UInt16 × UInt16 × BitVec 16 × BitVec 16 :=
  (x <<< k, x >>> k, x.toBitVec <<< (k.toBitVec &&& 255), x.toBitVec >>> k.toBitVec)

/-! Types with several constructors. -/

inductive Packet where
  | idle
  | byte (value : UInt8) (last : Bool)
  | word (value : UInt16)
  | nested (x : Option (BitVec 3)) (op : Opcode)

def route (p : Packet) (k : UInt8) : Packet :=
  match p with
  | .idle => .byte k true
  | .byte v false => .word (v.toUInt16 * k.toUInt16)
  | .byte v true => if v == k then .idle else .byte (v - k) false
  | .word v => .nested (if v > 0xff then some (v.toBitVec.extractLsb' 8 3) else none) .xor
  | .nested none op => .nested none (execute op 0 0).2
  | .nested (some x) _ => .byte (UInt8.ofBitVec (x.setWidth 8)) (x == 5)

/-- The constructor is unknown, and both have the field. -/
def payload (p : Packet) : UInt16 :=
  match p with
  | .byte v _ => v.toUInt16
  | .word v => v
  | _ => 0xffff

inductive Fault where
  | overflow
  | underflow
  deriving BEq

def checked (a b : UInt8) (subtract : Bool) : Except Fault UInt8 := do
  if subtract then
    if a < b then throw .underflow
    return a - b
  let sum := a.toUInt16 + b.toUInt16
  if sum > 255 then throw .overflow
  return sum.toUInt8

def recover (x : Except Fault UInt8) : UInt8 :=
  match x with
  | .ok v => v
  | .error .overflow => 255
  | .error .underflow => 0

def either (x : UInt8 ⊕ BitVec 4) : BitVec 4 ⊕ UInt8 :=
  match x with
  | .inl v => if v < 16 then .inl (v.toBitVec.setWidth 4) else .inr (v / 16)
  | .inr v => .inr (UInt8.ofBitVec (v ++ v))

/-! Types without bits, which have no ports. -/

structure Nothing where

structure Sparse where
  before : Unit
  value : UInt8
  empty : BitVec 0
  after : Nothing

def sparse (_ : Unit) (x : Sparse) (event : Option Unit) (none' : BitVec 0) : Sparse × Option Unit × BitVec 8 :=
  ({x with value := if event.isSome then x.value + 1 else x.value},
    if x.value > 100 then some () else none, none' ++ x.value.toBitVec)

/-! Loops and recursion with constant bounds. -/

def finFold (x : BitVec 16) : UInt8 :=
  Fin.foldl 16 (fun (acc : UInt8) (i : Fin 16) => if x[i] then acc * 3 + 1 else acc ^^^ i.val.toUInt8) 7

/-- A loop with two variables and several conditions in its body. -/
def twoVariables (x : UInt32) (limit : UInt8) : UInt32 × UInt8 := Id.run do
  let mut acc := x
  let mut count : UInt8 := 0
  for i in [0:12] do
    if acc &&& 1 == 1 then acc := (acc >>> 1) ^^^ 0xEDB88320 else acc := acc >>> 1
    if acc > 0x80000000 then count := count + 1
    if count > limit then acc := acc + i.toUInt32
    if acc &&& 6 == 6 then count := count ^^^ 3
  return (acc, count)

def crc32 (crc : UInt32) (data : BitVec 32) : UInt32 := Id.run do
  let mut c := crc ^^^ UInt32.ofBitVec data
  for _ in [0:32] do
    c := if c &&& 1 == 1 then (c >>> 1) ^^^ 0xEDB88320 else c >>> 1
  return c

/-- Sequential conditions, whose rests are shared. -/
def sharedRests (x y : UInt8) : UInt8 := Id.run do
  let mut r := x
  if y &&& 1 != 0 then r := r + 1
  if y &&& 2 != 0 then r := r ^^^ 0x55
  if y &&& 4 != 0 then r := r * 3
  if y &&& 8 != 0 then r := r - 7
  if y &&& 16 != 0 then r := r + y
  if y &&& 32 != 0 then return r
  if y &&& 64 != 0 then r := ~~~r
  if y &&& 128 != 0 then r := r >>> 1
  if r > 100 then r := r - 100
  if r > 50 then r := r + 9
  if r &&& 3 == 2 then r := r <<< 2
  if r < x then r := r ||| 0x80
  return r

/-- A recursion whose bound follows from the width of its argument. -/
def halving (n : UInt32) (k : UInt8) : UInt8 := if n ≤ 1 then k else halving (n / 2) (k + 1)
termination_by n.toNat
decreasing_by simp_all [UInt32.le_iff_toNat_le]; omega

def recursions (x : UInt8) : UInt16 × UInt8 := (power x.toUInt16 7, halve x 100)

/-- State and exceptions, whose functions have no run-time value. -/
def monads (x y : UInt8) : Except Fault UInt8 × UInt8 := Id.run do
  let step (k : UInt8) : ExceptT Fault (StateM UInt8) Unit := do
    if k > 200 then throw .overflow
    modify fun s => s + k
    if (← get) > 220 then throw .underflow
  let run : ExceptT Fault (StateM UInt8) UInt8 := do
    step x
    for i in [0:3] do step (y + i.toUInt8)
    return (← get) * 2
  return run.run.run 1

def functions (x y : UInt8) (c : Bool) : UInt8 := twice (if c then fun z => z + y else fun z => z ^^^ y) x

/-- Integers whose size follows from the inputs. -/
def integers (x y : Int8) : Bool × UInt8 := (x.toInt * 3 < y.toInt - 5, (x.toInt - y.toInt).natAbs.toUInt8)

def mixedMatch (op : Opcode) (n : UInt8) : UInt8 :=
  match op, n with
  | .add, 3 => 1
  | .sub, _ => 2
  | .xor, 200 => n + 5
  | _, x => x * 3 + 1

/-! Functions of `BitVec` that are evaluated from their definitions. -/

def variableIndex (x : BitVec 24) (i : BitVec 5) : Bool × BitVec 24 := (x.getLsbD i.toNat, x.rotateLeft i.toNat)
def leadingZeros (x : BitVec 32) : BitVec 32 := x.clz
def signedOverflow (a b : BitVec 8) : Bool × Bool × Bool :=
  (BitVec.smulOverflow a b, BitVec.saddOverflow a b, BitVec.ssubOverflow a b)
def highProduct (a b : UInt32) : UInt32 := ((a.toNat * b.toNat) >>> 32).toUInt32

def literals (x : UInt16) (y : BitVec 6) : UInt8 × Bool :=
  (match x with | 0x1234 => 1 | 0xffff => 2 | 7 => 3 | _ => 4, match y with | 0b101010#6 => true | 3#6 => true | _ => false)

def nestedSums (x : Except (Option UInt8) (UInt8 ⊕ Bool)) : UInt8 :=
  match x with
  | .error (some e) => e
  | .error none => 1
  | .ok (.inl a) => a + 1
  | .ok (.inr b) => if b then 2 else 3

def lanes (xs : Vector (BitVec 3) 3) (i : Fin 3) (x : Fin 5) :
    Vector (BitVec 3) 3 × BitVec 3 × Fin 5 :=
  let ys := xs.set i.val (BitVec.ofNat 3 x.val) i.isLt
  let zs := ys.map fun y => y + xs.get i
  (zs, zs.foldl (fun a b => a - b) 0, x)

def finBounds (_ : Fin 1) (x : Fin (2 ^ 64)) : Fin (2 ^ 64) := x

end Vectors
