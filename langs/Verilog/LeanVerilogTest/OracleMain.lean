import LeanVerilogTest.Vectors
import LeanVerilogTest.Machines

/-! Test vectors with the results of Lean's C backend: `verilog-oracle <random inputs of each module>`.

A line is `<module> <1 when the outputs count> <input ports in hexadecimal> <output ports in hexadecimal>`.
The inputs of a clocked module, without `clk`, are those of one cycle, and its outputs are read before the edge. -/

open Vectors Machines

abbrev Gen := StateM UInt64

def random : Gen UInt64 := do
  let s := (← get) + 0x9E3779B97F4A7C15
  set s
  let z := (s ^^^ (s >>> 30)) * 0xBF58476D1CE4E5B9
  let z := (z ^^^ (z >>> 27)) * 0x94D049BB133111EB
  return z ^^^ (z >>> 31)

def oneOf (xs : Array Nat) : Gen Nat := return xs[(← random).toNat % xs.size]!

/-- A type whose values are the numbers of its ports. -/
class Wire (α : Type) where
  ports : α → Array Nat
  gen : Gen α
  edgeCount : Nat
  edges : Unit → Array α

/-- Numbers around the bounds of the unsigned and signed readings and around the shift amounts of a width. -/
def edgeNumbers (width : Nat) : Array Nat :=
  #[0, 1, 2, 3, width - 1, width, width + 1, 2 ^ (width - 1) - 1, 2 ^ (width - 1), 2 ^ (width - 1) + 1,
    2 ^ width - 2, 2 ^ width - 1].map (· % 2 ^ width)

def genNumber (width : Nat) : Gen Nat := do
  match (← random).toNat % 4 with
  | 0 => oneOf (edgeNumbers width)
  | 1 => return (← random).toNat % 2 ^ min width 7
  | _ =>
    let mut n := 0
    for _ in [0:width / 64 + 1] do n := n * 2 ^ 64 + (← random).toNat
    return n % 2 ^ width

@[instance_reducible] def numeric (width : Nat) (ofNat : Nat → α) (toNat : α → Nat) : Wire α where
  ports x := #[toNat x]
  gen := ofNat <$> genNumber width
  edgeCount := (edgeNumbers width).size
  edges _ := (edgeNumbers width).map ofNat

instance : Wire UInt8 := numeric 8 UInt8.ofNat UInt8.toNat
instance : Wire UInt16 := numeric 16 UInt16.ofNat UInt16.toNat
instance : Wire UInt32 := numeric 32 UInt32.ofNat UInt32.toNat
instance : Wire UInt64 := numeric 64 UInt64.ofNat UInt64.toNat
instance : Wire Int8 := numeric 8 Int8.ofNat (·.toUInt8.toNat)
instance : Wire Int16 := numeric 16 Int16.ofNat (·.toUInt16.toNat)
instance : Wire Int32 := numeric 32 Int32.ofNat (·.toUInt32.toNat)
instance : Wire Int64 := numeric 64 Int64.ofNat (·.toUInt64.toNat)
instance {n} : Wire (BitVec n) := numeric n (BitVec.ofNat n) BitVec.toNat
instance : Wire Bool := numeric 1 (· == 1) (·.toNat)

instance [Wire α] [Wire β] : Wire (α × β) where
  ports x := Wire.ports x.1 ++ Wire.ports x.2
  gen := return (← Wire.gen, ← Wire.gen)
  edgeCount := Wire.edgeCount α * Wire.edgeCount β
  edges _ := (Wire.edges () : Array α).flatMap fun a => (Wire.edges () : Array β).map (a, ·)

instance [Wire α] : Wire (Option α) where
  ports
    | none => #[0] ++ (Wire.ports ((Wire.gen : Gen α).run 0).1).map fun _ => 0
    | some x => #[1] ++ Wire.ports x
  gen := do if (← random) % 3 == 0 then return none else return some (← Wire.gen)
  edgeCount := Wire.edgeCount α + 1
  edges _ := #[none] ++ (Wire.edges () : Array α).map some

@[instance_reducible] def via [Wire β] (to : α → β) (of : β → α) : Wire α where
  ports x := Wire.ports (to x)
  gen := of <$> Wire.gen
  edgeCount := Wire.edgeCount β
  edges _ := (Wire.edges () : Array β).map of

@[instance_reducible] def enumeration (all : Array α) [BEq α] [Inhabited α] : Wire α where
  ports x := #[all.idxOf x]
  gen := return all[(← random).toNat % all.size]!
  edgeCount := all.size
  edges _ := all

instance : Inhabited Opcode := ⟨.add⟩
instance : Inhabited Light := ⟨.red⟩
instance : Wire Opcode := enumeration #[.add, .sub, .xor, .pass, .zero]
instance : Wire Light := enumeration #[.red, .green, .amber]
instance : Wire Inner := via (fun x => (x.flag, x.tag)) fun (flag, tag) => {flag, tag}
instance : Wire Wrapped := via (·.value) fun value => {value}
instance : Wire Point :=
  via (fun p => (p.x, p.inner, p.y, p.far, p.only)) fun (x, inner, y, far, only) => {x, inner, y, far, only}
instance : Wire Accumulator :=
  via (fun s => (s.total, s.count, s.peak)) fun (total, count, peak) => {total, count, peak}

/-- A result, which needs no generator. -/
class Result (α : Type) where
  ports : α → Array Nat

instance (priority := low) [Wire α] : Result α := ⟨Wire.ports⟩
instance [Result α] [Result β] : Result (α × β) := ⟨fun x => Result.ports x.1 ++ Result.ports x.2⟩
instance [Wire α] : Result (Alu α) where
  ports x := #[x.sum, x.difference, x.product, x.conjunction, x.disjunction, x.parity,
    x.left, x.right, x.complement, x.negation, x.least].flatMap Wire.ports ++
    #[x.less, x.atMost, x.equal].flatMap Wire.ports
instance [Wire α] : Result (Division α) := ⟨fun x => Wire.ports (x.quotient, x.remainder)⟩
instance : Result (VectorDivisions n) := ⟨fun x => Wire.ports (x.udiv, x.umod, x.sdiv, x.srem, x.smod)⟩
instance : Result Casts where
  ports x := Wire.ports (x.u8, x.u16, x.u32, x.u64, x.i8, x.i16, x.i32, x.i64)
instance : Result (VectorOps n) where
  ports x := #[x.sum, x.difference, x.product, x.negation, x.complement, x.mixed, x.left, x.right, x.signedRight].flatMap Wire.ports ++
    #[x.below, x.atMost, x.signedBelow, x.signedAtMost].flatMap Wire.ports
instance : Result Slices where
  ports x := Wire.ports (x.joined, x.field, x.wide, x.narrow, x.signed, x.rotatedLeft, x.rotatedRight, x.reversed) ++
    Wire.ports (x.constantShift, x.third, x.top, x.repeated, x.counted)
instance : Result Report where
  ports x := Wire.ports (x.mean, x.total, x.count, x.peak)

def line (name : String) (counts : Bool) (inputs outputs : Array Nat) : IO Unit := do
  let hex (n : Nat) := String.ofList (Nat.toDigits 16 n)
  let outputs := if counts then outputs else outputs.map fun _ => 0
  (← IO.getStdout).putStrLn <|
    " ".intercalate ([name, if counts then "1" else "0"] ++ (inputs ++ outputs).toList.map hex)

def test [Wire α] [Result β] (count : Nat) (name : String) (f : α → β) (exhaustive : Array α := #[]) : IO Unit := do
  let run (x : α) : IO Unit := line name true (Wire.ports x) (Result.ports (f x))
  -- The generator samples the edges when many ports multiply them.
  if Wire.edgeCount α ≤ 2000 then (Wire.edges () : Array α).forM run
  exhaustive.forM run
  let mut seed := hash name
  for _ in [0:count] do
    let (x, next) := (Wire.gen : Gen α).run seed
    seed := next
    run x

/-- Cycles of a clocked module. The first loads the initial state, and later ones do so rarely. -/
def simulate [Wire σ] [Wire ι] [Result ο] (count : Nat) (name : String) (step : σ → ι → σ × ο) : IO Unit := do
  let mut state? : Option σ := none
  let mut seed := hash name
  for _ in [0:count] do
    let (((initial, input), reset, valid), next) :=
      (do return ((← Wire.gen, ← Wire.gen), (← random) % 64 == 0, (← random) % 4 != 0) : Gen ((σ × ι) × Bool × Bool)).run seed
    seed := next
    let reset := reset || state?.isNone
    let inputs := #[if reset then 0 else 1] ++ Wire.ports initial ++ #[valid.toNat] ++ Wire.ports input
    match state? with
    | none => line name false inputs (Result.ports (step initial input).2)
    | some state => line name true inputs (Result.ports (step state input).2)
    if reset then state? := some initial
    else if valid then state? := state?.map fun state => (step state input).1

def main (args : List String) : IO Unit := do
  let count := (args.head?.bind String.toNat?).getD 1000
  let bytes := (Array.range 65536).map fun n => (n / 256, n % 256)
  let all (α : Type) (values : Array α) := if count ≥ 1000 then values else #[]
  let unsigned := all _ (bytes.map fun (a, b) => (a.toUInt8, b.toUInt8))
  let signed := all _ (bytes.map fun (a, b) => (Int8.ofNat a, Int8.ofNat b))
  test count "aluU8" (Function.uncurry aluU8) unsigned
  test count "aluI8" (Function.uncurry aluI8) signed
  test count "divideU8" (Function.uncurry divideU8) unsigned
  test count "divideI8" (Function.uncurry divideI8) signed
  test count "aluU16" (Function.uncurry aluU16)
  test count "aluU32" (Function.uncurry aluU32)
  test count "aluU64" (Function.uncurry aluU64)
  test count "aluI16" (Function.uncurry aluI16)
  test count "aluI32" (Function.uncurry aluI32)
  test count "aluI64" (Function.uncurry aluI64)
  test count "divideU16" (Function.uncurry divideU16)
  test count "divideU32" (Function.uncurry divideU32)
  test count "divideI16" (Function.uncurry divideI16)
  test count "divideI32" (Function.uncurry divideI32)
  test count "quotientU64" (Function.uncurry quotientU64)
  test count "remainderU64" (Function.uncurry remainderU64)
  test count "quotientI64" (Function.uncurry quotientI64)
  test count "remainderI64" (Function.uncurry remainderI64)
  test count "vectorDivide1" (Function.uncurry vectorDivide1)
  test count "vectorDivide5" (Function.uncurry vectorDivide5)
  test count "vectorDivide12" (Function.uncurry vectorDivide12)
  test count "vectorDivide70" (Function.uncurry vectorDivide70)
  test count "scale" (Function.uncurry scale)
  test count "gray" gray
  test count "castU8" castU8
  test count "castU64" castU64
  test count "castI16" castI16
  test count "castI64" castI64
  test count "absolute" fun (a, b, c, d) => absolute a b c d
  test count "logarithms" fun (a, b, c, d) => logarithms a b c d
  test count "constants" (Function.uncurry constants)
  test count "booleans" fun (a, b, c) => booleans a b c
  test count "average" (Function.uncurry average)
  test count "saturating" (Function.uncurry saturating)
  test count "vector1" (Function.uncurry vector1)
  test count "vector5" (Function.uncurry vector5)
  test count "vector8" (Function.uncurry vector8)
  test count "vector12" (Function.uncurry vector12)
  test count "vector64" (Function.uncurry vector64)
  test count "vector100" (Function.uncurry vector100)
  test count "slices" (Function.uncurry slices)
  test count "bitVecCasts" fun (a, b, c) => bitVecCasts a b c
  test count "move" (Function.uncurry move)
  test count "checkedDiv" (Function.uncurry checkedDiv)
  test count "nested" (Function.uncurry nested)
  test count "firstSome" (Function.uncurry firstSome)
  test count "chain" (Function.uncurry chain)
  test count "execute" fun (op, a, b) => execute op a b
  test count "decode" decode (all _ ((Array.range 256).map Nat.toUInt8))
  test count "crc8" (Function.uncurry crc8)
  test count "popCount" popCount
  test count "firstSet" firstSet
  test count "skipping" skipping
  test count "matrix" matrix
  test count "folded" folded
  test count "isqrt" isqrt
  test count "helpers" (Function.uncurry helpers)
  line "answer" true #[] #[answer.toNat]
  test count "module_" fun (reg, out, wire) => «module» reg out wire
  simulate count "accumulate" accumulate
  simulate count "light" light
  simulate count "lfsr" lfsr
  simulate count "multiplyAdd" multiplyAdd
