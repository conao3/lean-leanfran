/-! Test vectors with the results of Lean's C backend.

A line is `<module> <input ports in hexadecimal> <output ports in hexadecimal>`. The inputs of a clocked module,
without `clk`, are those of one cycle, and its outputs are read after the edge. -/

namespace Oracle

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
  /-- The number of ports. -/
  count : Nat
  ports : α → Array Nat
  gen : Gen α
  edgeCount : Nat
  edges : Unit → Array α
  /-- The number of values. -/
  size : Nat
  all : Unit → Array α

/-- Numbers around the bounds of the unsigned and signed readings and around the shift amounts of a width. -/
def edgeNumbers (width : Nat) : Array Nat :=
  if width == 0 then #[0] else #[0, 1, 2, 3, width - 1, width, width + 1, 2 ^ (width - 1) - 1, 2 ^ (width - 1), 2 ^ (width - 1) + 1,
    2 ^ width - 2, 2 ^ width - 1].map fun n => n % 2 ^ width

def genNumber (width : Nat) : Gen Nat := do
  match (← random).toNat % 4 with
  | 0 => oneOf (edgeNumbers width)
  | 1 => return (← random).toNat % 2 ^ min width 7
  | _ =>
    let mut n := 0
    for _ in [0:width / 64 + 1] do n := n * 2 ^ 64 + (← random).toNat
    return n % 2 ^ width

@[instance_reducible] def numeric (width : Nat) (ofNat : Nat → α) (toNat : α → Nat) : Wire α where
  count := if width == 0 then 0 else 1
  ports x := if width == 0 then #[] else #[toNat x]
  gen := ofNat <$> genNumber width
  edgeCount := (edgeNumbers width).size
  edges _ := (edgeNumbers width).map ofNat
  size := 2 ^ width
  all _ := (Array.range (2 ^ width)).map ofNat

instance : Wire UInt8 := numeric 8 UInt8.ofNat UInt8.toNat
instance : Wire UInt16 := numeric 16 UInt16.ofNat UInt16.toNat
instance : Wire UInt32 := numeric 32 UInt32.ofNat UInt32.toNat
instance : Wire UInt64 := numeric 64 UInt64.ofNat UInt64.toNat
instance : Wire Int8 := numeric 8 Int8.ofNat (fun x => x.toUInt8.toNat)
instance : Wire Int16 := numeric 16 Int16.ofNat (fun x => x.toUInt16.toNat)
instance : Wire Int32 := numeric 32 Int32.ofNat (fun x => x.toUInt32.toNat)
instance : Wire Int64 := numeric 64 Int64.ofNat (fun x => x.toUInt64.toNat)
instance {n} : Wire (BitVec n) := numeric n (BitVec.ofNat n) BitVec.toNat
instance : Wire Bool := numeric 1 (fun n => n == 1) Bool.toNat
instance : Wire Unit := numeric 0 (fun _ => ()) (fun _ => 0)

instance [Wire α] [Wire β] : Wire (α × β) where
  count := Wire.count α + Wire.count β
  ports x := Wire.ports x.1 ++ Wire.ports x.2
  gen := return (← Wire.gen, ← Wire.gen)
  edgeCount := Wire.edgeCount α * Wire.edgeCount β
  edges _ := (Wire.edges () : Array α).flatMap fun a => (Wire.edges () : Array β).map fun b => (a, b)
  size := Wire.size α * Wire.size β
  all _ := (Wire.all () : Array α).flatMap fun a => (Wire.all () : Array β).map fun b => (a, b)

def zeros (α : Type) [Wire α] : Array Nat := Array.replicate (Wire.count α) 0

/-- Two constructors with a tag. The ports of the other constructor are 0. -/
instance [Wire α] [Wire β] : Wire (α ⊕ β) where
  count := 1 + Wire.count α + Wire.count β
  ports
    | .inl a => #[0] ++ Wire.ports a ++ zeros β
    | .inr b => #[1] ++ zeros α ++ Wire.ports b
  gen := do if (← random) % 2 == 0 then return .inl (← Wire.gen) else return .inr (← Wire.gen)
  edgeCount := Wire.edgeCount α + Wire.edgeCount β
  edges _ := (Wire.edges () : Array α).map .inl ++ (Wire.edges () : Array β).map .inr
  size := Wire.size α + Wire.size β
  all _ := (Wire.all () : Array α).map .inl ++ (Wire.all () : Array β).map .inr

@[instance_reducible] def via [Wire β] (to : α → β) (of : β → α) : Wire α where
  count := Wire.count β
  ports x := Wire.ports (to x)
  gen := of <$> Wire.gen
  edgeCount := Wire.edgeCount β
  edges _ := (Wire.edges () : Array β).map of
  size := Wire.size β
  all _ := (Wire.all () : Array β).map of

instance [Wire α] : Wire (Option α) :=
  via (β := Unit ⊕ α) (fun | none => .inl () | some x => .inr x) (fun | .inl () => none | .inr x => some x)
instance [Wire ε] [Wire α] : Wire (Except ε α) :=
  via (β := ε ⊕ α) (fun | .error e => .inl e | .ok x => .inr x) (fun | .inl e => .error e | .inr x => .ok x)

@[instance_reducible] def enumeration (values : Array α) [BEq α] [Inhabited α] : Wire α where
  count := 1
  ports x := #[values.idxOf x]
  gen := return values[(← random).toNat % values.size]!
  edgeCount := values.size
  edges _ := values
  size := values.size
  all _ := values

/-- A type with several constructors: the number of the constructor, and the ports of each one. -/
@[instance_reducible] def tagged [Wire β] (count : Nat) (ports : α → Array Nat) (of : β → α) : Wire α where
  count
  ports
  gen := of <$> Wire.gen
  edgeCount := Wire.edgeCount β
  edges _ := (Wire.edges () : Array β).map of
  size := Wire.size β
  all _ := (Wire.all () : Array β).map of

/-- A result, which needs no generator. -/
class Result (α : Type) where
  ports : α → Array Nat

instance (priority := low) [Wire α] : Result α := ⟨Wire.ports⟩
instance [Result α] [Result β] : Result (α × β) where
  ports x := Result.ports x.1 ++ Result.ports x.2

def line (name : String) (inputs outputs : Array Nat) : IO Unit := do
  let hex (n : Nat) := String.ofList (Nat.toDigits 16 n)
  (← IO.getStdout).putStrLn (" ".intercalate ([name] ++ (inputs ++ outputs).toList.map hex))

/-- Edge cases and random inputs, or every input when there are at most `2 ^ 16` and the run is not a short one. -/
def test [Wire α] [Result β] (count : Nat) (name : String) (f : α → β) : IO Unit := do
  let run (x : α) : IO Unit := line name (Wire.ports x) (Result.ports (f x))
  if Wire.size α ≤ (if count ≥ 1000 then 65536 else count) then
    return ← (Wire.all () : Array α).forM run
  -- The generator samples the edges when many ports multiply them.
  if Wire.edgeCount α ≤ 2000 then (Wire.edges () : Array α).forM run
  let mut seed := hash name
  for _ in [0:count] do
    let (x, next) := (Wire.gen : Gen α).run seed
    seed := next
    run x

/-- Cycles of a clocked module. The first one resets it, and later ones do so rarely, also while `en` is high.
    The registers are the state, the output and `valid_out`. -/
def simulate [Wire ι] [Result ο] (count : Nat) (name : String) (step : σ → ι → σ × ο) (init : σ) : IO Unit := do
  let mut state := init
  let mut out : Array Nat := #[]
  let mut seed := hash name
  for i in [0:count] do
    let ((input, reset, en), next) :=
      (do return (← Wire.gen, (← random) % 64 == 0, (← random) % 4 != 0) : Gen (ι × Bool × Bool)).run seed
    seed := next
    let reset := reset || i == 0
    let (next, result) := step state input
    if reset then
      state := init
      out := (Result.ports result).map fun _ => 0
    else if en then
      state := next
      out := Result.ports result
    line name (#[if reset then 0 else 1, en.toNat] ++ Wire.ports input) (out ++ #[(!reset && en).toNat])

end Oracle
