import LeanRust.Instances

/-! Functions called through the generated public API by the `tests/public` crate. -/

namespace LeanRustTest.Public

def double (n : Nat) : Nat := n + n

def isEven : Nat → Bool
  | 0 => true
  | n + 1 => !isEven n

def negate (i : Int) : Int := -i

def mix (a : UInt8) (b : UInt16) (c : UInt32) (d : UInt64) (e : USize) : UInt64 :=
  a.toUInt64 + b.toUInt64 + c.toUInt64 + d + e.toUInt64

def signed (a : Int8) (b : Int16) (c : Int32) (d : Int64) (e : ISize) : Int64 :=
  a.toInt64 + b.toInt64 + c.toInt64 + d + e.toInt64

def halve (x : Float) : Float := x / 2

def halve32 (x : Float32) : Float32 := x / 2

def nextChar (c : Char) : Char := Char.ofNat (c.toNat + 1)

def greet (name : String) : String := s!"こんにちは, {name}! ({name.length})"

def unit (_ : Unit) : Unit := ()

def answer : Nat := 42

def big : Nat := 2 ^ 100

structure Point where
  x : Nat
  y : Int
  deriving Repr, DecidableEq

def Point.add (p q : Point) : Point := ⟨p.x + q.x, p.y + q.y⟩

structure Sample where
  name : String
  count : UInt32
  weight : Float
  flag : Bool
  tags : List String

def Sample.describe (s : Sample) : String :=
  s!"{s.name}:{s.count}:{s.weight}:{s.flag}:{s.tags}"

def Sample.bump (s : Sample) : Sample := { s with count := s.count + 1, flag := !s.flag }

structure Meters where
  val : UInt64
  deriving DecidableEq

def Meters.twice (m : Meters) : Meters := ⟨m.val * 2⟩

inductive Color where
  | red | green | blue
  deriving DecidableEq

def Color.next : Color → Color
  | .red => .green
  | .green => .blue
  | .blue => .red

inductive Shape where
  | circle (radius : Nat)
  | rect (width height : Nat)
  | dot
  deriving DecidableEq

def Shape.area : Shape → Nat
  | .circle r => 3 * r * r
  | .rect w h => w * h
  | .dot => 0

inductive Tree where
  | leaf
  | node (left : Tree) (value : Nat) (right : Tree)

def Tree.insert (t : Tree) (x : Nat) : Tree :=
  match t with
  | .leaf => .node .leaf x .leaf
  | .node l v r => if x < v then .node (l.insert x) v r else .node l v (r.insert x)

def Tree.toList : Tree → List Nat
  | .leaf => []
  | .node l v r => l.toList ++ [v] ++ r.toList

def Tree.ofList (xs : List Nat) : Tree := xs.foldl Tree.insert .leaf

def sumList (xs : List Nat) : Nat := xs.foldl (· + ·) 0

def evens (xs : Array Int) : Array Int := xs.filter (· % 2 == 0)

def find? (xs : List Nat) (p : Nat) : Option Nat := xs.find? (· > p)

def safeDiv (a b : Nat) : Except String Nat :=
  if b == 0 then .error "division by zero" else .ok (a / b)

def swap (p : Nat × String) : String × Nat := (p.2, p.1)

def pick (i : Fin 3) : String := #["zero", "one", "two"][i]

def pickPow (i : Fin (2 ^ 2)) : Nat := i.val * 10

def bigFin (i : Fin (2 ^ 70)) : Fin (2 ^ 70) := ⟨(i.val + 1) % 2 ^ 70, Nat.mod_lt _ (by decide)⟩

def lastIndex (n : Nat) : Fin (n + 1) := Fin.last n

def hello (name : String) : IO Nat := do
  IO.println s!"hello from Lean, {name}"
  return name.length

def failing (code : Nat) : IO Unit := do
  if code > 0 then throw (IO.userError s!"failed with {code}")

def counter : IO Nat := do
  let r ← IO.mkRef 0
  for _ in [0:5] do r.modify (· + 2)
  r.get

def slowLength (xs : List Nat) : Nat := xs.foldl (fun n _ => n + 1) 0

def fastLength (xs : List Nat) : Nat := xs.length * 1

@[csimp] theorem slowLength_eq : @slowLength = @fastLength := by
  funext xs
  simp only [slowLength, fastLength, Nat.mul_one]
  suffices ∀ n, List.foldl (fun n _ => n + 1) n xs = n + xs.length by simp [this 0]
  induction xs with
  | nil => simp
  | cons _ _ ih => intro n; simp [ih]; omega

def withInst [inst : Inhabited Nat] (n : Nat) : Nat := n + inst.default

def generic {α : Type} (xs : List α) : Nat := xs.length

def compose (f : Nat → Nat) (x : Nat) : Nat := f (f x)

def positive : { n : Nat // n > 0 } := ⟨1, by decide⟩

def «type» (n : Nat) : Nat := n

def first! (xs : List Nat) : Nat := xs.head!

def double' (n : Nat) : Nat := 2 * n

def largest {α : Type} [Ord α] [Inhabited α] (xs : List α) : α :=
  xs.foldl (fun a b => if compare a b == .lt then b else a) default

rust_instances largest [Nat, String, Int]

def pairWith {α β : Type} (x : α) (ys : List β) : List (α × β) := ys.map (x, ·)

rust_instances pairWith [(α := Nat) (β := String), (α := String) (β := Bool)]

def same {α : Type} (x : α) : α := x

rust_instances same [Nat, Bool]

def sameNat (x : Nat) : Nat := x + 0

@[csimp] theorem same_inst_nat_eq : @same.inst_Nat = @sameNat := by
  funext x
  simp [same.inst_Nat, same, sameNat]

/-! A kernel in the shape of a web service: one number per user, a snapshot of all of them. The
tests and `handle-bench` call it with Rust values and with handles. -/

namespace Calc

structure Principal where
  org : UInt64
  user : UInt64

structure Memory where
  user : UInt64
  value : UInt64

structure Snapshot where
  memories : List Memory

inductive Op where
  | add | sub | mul | div

inductive Command where
  | set (value : UInt64)
  | apply (op : Op) (arg : UInt64)
  | get

inductive Reply where
  | value (v : UInt64)

inductive Error where
  | overflow | underflow | divByZero

def memoryOf : List Memory → UInt64 → UInt64
  | [], _ => 0
  | m :: ms, u => if m.user = u then m.value else memoryOf ms u

def upsert (m : Memory) : List Memory → List Memory
  | [] => [m]
  | x :: xs => if x.user = m.user then m :: xs else x :: upsert m xs

def compute (op : Op) (a b : UInt64) : Except Error UInt64 :=
  match op with
  | .add => if a > 18446744073709551615 - b then .error .overflow else .ok (a + b)
  | .sub => if a < b then .error .underflow else .ok (a - b)
  | .mul => if b ≠ 0 ∧ a > 18446744073709551615 / b then .error .overflow else .ok (a * b)
  | .div => if b = 0 then .error .divByZero else .ok (a / b)

def transition (actor : Principal) (snap : Snapshot) (cmd : Command) :
    Except Error (Option Memory × Reply) :=
  match cmd with
  | .set value => .ok (some { user := actor.user, value }, .value value)
  | .apply op arg =>
    match compute op (memoryOf snap.memories actor.user) arg with
    | .ok v => .ok (some { user := actor.user, value := v }, .value v)
    | .error e => .error e
  | .get => .ok (none, .value (memoryOf snap.memories actor.user))

def apply (snap : Snapshot) (w : Option Memory) : Snapshot :=
  match w with
  | none => snap
  | some m => { memories := upsert m snap.memories }

def init : Snapshot := { memories := [] }

def readOnly : Command → Bool
  | .get => true
  | _ => false

def users (snap : Snapshot) : Array UInt64 := (snap.memories.map (·.user)).toArray

def describe (snap : Snapshot) (label : String) : String := s!"{label}: {snap.memories.length}"

/-- The same snapshot in an `Array`: the search reads a contiguous block and the write updates one
slot in place. `handle-bench` compares it with the `List`. -/
structure ArraySnapshot where
  memories : Array Memory

def memoryOfArray (ms : Array Memory) (u : UInt64) : UInt64 :=
  match ms.find? (·.user = u) with
  | some m => m.value
  | none => 0

def applyArray (snap : ArraySnapshot) (w : Option Memory) : ArraySnapshot :=
  match w with
  | none => snap
  | some m =>
    match snap.memories.findIdx? (·.user = m.user) with
    | some i => { memories := snap.memories.setIfInBounds i m }
    | none => { memories := snap.memories.push m }

end Calc

private partial def advance (i step : UInt32) : UInt32 :=
  if i >= 1 then i else advance (i + step) step

@[noinline] private def stride (x : UInt32) : UInt32 :=
  if x == 5 then panic! "invalid stride" else 1

@[noinline, nospecialize] private def applyStride (f : UInt32 → UInt32) (x : UInt32) : UInt32 :=
  f x

def specStride (s : @& String) (x : UInt32) : UInt32 :=
  advance 0 (stride x) + s.utf8ByteSize.toUInt32

def specClosure (s : @& String) (x : UInt32) : UInt32 :=
  let n := applyStride (fun y => stride (y + if s.isEmpty then 1 else 0)) x
  advance 0 n + s.utf8ByteSize.toUInt32

def specReplace (p : String × String) (x : UInt32) : String × String :=
  (p.1, toString (advance 0 (stride x)))

/-- An admission decision. -/
inductive Admission where
  /-- An approved request. -/
  | accepted (count : Nat) (positive : count > 0)
  | denied

/-- Preserve a validated decision. -/
def admit (x : Admission) := x

/-- A bounded byte. -/
structure Level where
  /-- The brightness. -/
  brightness : UInt8
  valid : brightness < 10

def brightness (x : Level) := x

def appendByte (xs : ByteArray) (b : UInt8) := xs.push b

def incrementByte (b : UInt8) : BaseIO UInt8 := pure (b + 1)

inductive Packet where
  | data : ByteArray → Packet
  | pair : UInt8 → String → Packet

def packet (x : Packet) := x

inductive Limit where
  | bounded (value : Nat) (small : value < 7)

def limit (x : Limit) := x

end LeanRustTest.Public
