import Std.Data.HashMap

/-! A netlist of fixed-width operations. Every node has a width and a signedness, and equal nodes are shared.
The value of an unsigned node is a natural number below `2 ^ width`; a signed node holds the same bits. -/

namespace LeanVerilog

/-- A reference to a node of the netlist. -/
structure Node where
  id : Nat
  width : Nat
  signed : Bool := false
  deriving BEq, Hashable, Inhabited, Repr

/-- The operands of a binary operation have the width of its result, except for shift amounts.
    Comparisons have operands of one width and a result of one bit. The operands of `sdiv`, `srem`, `slt` and the
    first one of `sar` are signed; both values of a `mux` have the signedness of its result, and every other operand
    is unsigned. -/
inductive Op where
  | const (value : Nat)
  | input (name : String)
  | add (a b : Node)
  | sub (a b : Node)
  | mul (a b : Node)
  | div (a b : Node)
  | mod (a b : Node)
  | sdiv (a b : Node)
  | srem (a b : Node)
  | and (a b : Node)
  | or (a b : Node)
  | xor (a b : Node)
  | not (a : Node)
  | shl (a amount : Node)
  | shr (a amount : Node)
  | sar (a amount : Node)
  | eq (a b : Node)
  | ult (a b : Node)
  | slt (a b : Node)
  | mux (c a b : Node)
  | slice (a : Node) (low : Nat)
  | concat (high low : Node)
  | replicate (bit : Node)
  | asSigned (a : Node)
  | asUnsigned (a : Node)
  deriving BEq, Hashable, Inhabited

def Op.operands : Op → List Node
  | .const _ | .input _ => []
  | .not a | .slice a _ | .replicate a | .asSigned a | .asUnsigned a => [a]
  | .add a b | .sub a b | .mul a b | .div a b | .mod a b | .sdiv a b | .srem a b | .and a b | .or a b | .xor a b
  | .shl a b | .shr a b | .sar a b | .eq a b | .ult a b | .slt a b | .concat a b => [a, b]
  | .mux c a b => [c, a, b]

structure Netlist where
  /-- Accept dividers with a variable divisor of more than `maxDivider` bits. -/
  allowDividers : Bool := false
  nodes : Array Op := #[]
  index : Std.HashMap (Op × Nat × Bool) Nat := {}
  deriving Inhabited

def Netlist.op (netlist : Netlist) (n : Node) : Op := netlist.nodes[n.id]!

abbrev Build := StateT Netlist (Except String)

/-- The widest node that is not a constant. -/
def maxWidth : Nat := 64

/-- The widest constant, which only exists while the generator evaluates the definition. -/
def maxConstant : Nat := 16384

def maxNodes : Nat := 200000

/-- The widest divider with a variable divisor that needs no permission. -/
def maxDivider : Nat := 16

namespace Build

def node (op : Op) (width : Nat) (signed := false) : Build Node := do
  if let some id := (← get).index[(op, width, signed)]? then return {id, width, signed}
  if width > (if op matches .const _ then maxConstant else maxWidth) then
    throw s!"needs a number of {width} bits; the limit is {maxWidth}"
  let id := (← get).nodes.size
  if id ≥ maxNodes then throw s!"needs more than {maxNodes} netlist nodes"
  modify fun c => {c with nodes := c.nodes.push op, index := c.index.insert (op, width, signed) id}
  return {id, width, signed}

def op (n : Node) : Build Op := return (← get).op n

def const (width value : Nat) (signed := false) : Build Node := node (.const (value % 2 ^ width)) width signed

/-- The bits that a natural number needs; 0 needs none. -/
def bitsFor (value : Nat) : Nat := if value == 0 then 0 else value.log2 + 1

def nat (value : Nat) : Build Node := do
  if bitsFor value > maxConstant then throw s!"needs a constant of {bitsFor value} bits; the limit is {maxConstant}"
  const (bitsFor value) value

def const? (n : Node) : Build (Option Nat) := do
  if n.width == 0 then return some 0
  match ← op n with
  | .const v => return some v
  | _ => return none

def low : Build Node := const 1 0

def high : Build Node := const 1 1

def ones (width : Nat) : Build Node := const width (2 ^ width - 1)

mutual
  /-- `width` bits of `a` from the bit `low`. -/
  partial def slice (a : Node) (low width : Nat) : Build Node := do
    if width == 0 then return ← const 0 0
    if low == 0 && width == a.width then return a
    if low ≥ a.width then return ← const width 0
    if low + width > a.width then
      return ← concat (← const (low + width - a.width) 0) (← slice a low (a.width - low))
    match ← op a with
    | .const v => const width (v >>> low)
    | .slice b start => slice b (start + low) width
    | .concat h l =>
      if low ≥ l.width then slice h (low - l.width) width
      else if low + width ≤ l.width then slice l low width
      else concat (← slice h 0 (low + width - l.width)) (← slice l low (l.width - low))
    | .replicate b => replicate b width
    | _ => node (.slice a low) width

  partial def concat (h l : Node) : Build Node := do
    if h.width == 0 then return l
    if l.width == 0 then return h
    let width := h.width + l.width
    match ← op h, ← op l with
    | .const x, .const y => const width (x <<< l.width ||| y)
    | .slice a i, .slice b j =>
      if a == b && i == j + l.width then slice a j width else node (.concat h l) width
    | .const x, .concat m r =>
      match ← op m with
      | .const y => concat (← const (h.width + m.width) (x <<< m.width ||| y)) r
      | _ => node (.concat h l) width
    | _, _ => node (.concat h l) width

  partial def replicate (bit : Node) (width : Nat) : Build Node := do
    if width == 1 then return bit
    match ← const? bit with
    | some 0 => const width 0
    | some _ => ones width
    | none => if width == 0 then const 0 0 else node (.replicate bit) width
end

/-- The number modulo `2 ^ width`, or the same number in more bits. -/
def resize (a : Node) (width : Nat) : Build Node := slice a 0 width

def signBit (a : Node) : Build Node := slice a (a.width - 1) 1

def signExtend (a : Node) (width : Nat) : Build Node := do
  if a.width == 0 || width ≤ a.width then resize a width
  else concat (← replicate (← signBit a) (width - a.width)) a

/-- The same number without the high bits that are zero in the structure of the netlist. -/
partial def trim (a : Node) : Build Node := do
  match ← op a with
  | .const v => nat v
  | .concat h l =>
    if (← const? h) == some 0 then trim l
    else match ← op h with
      | .const v => concat (← nat v) l
      | _ => return a
  | _ => return a

def not (a : Node) : Build Node := do
  match ← op a with
  | .const v => const a.width (2 ^ a.width - 1 - v)
  | .not b => return b
  | _ => node (.not a) a.width

/-- The operands of a commutative operation in one order, with a constant last. -/
private def ordered (make : Node → Node → Op) (a b : Node) (width : Nat) : Build Node := do
  let constant (n : Node) : Build Bool := return (← const? n).isSome
  if ((← constant b) || a.id ≤ b.id) && !(← constant a) then node (make a b) width else node (make b a) width

private def opposite (a b : Node) : Build Bool := do
  return (← op a) == .not b || (← op b) == .not a

def and (a b : Node) : Build Node := do
  if a == b then return a
  let all := 2 ^ a.width - 1
  match ← const? a, ← const? b with
  | some x, some y => const a.width (x &&& y)
  | some x, none => if x == 0 then return a else if x == all then return b else ordered .and a b a.width
  | none, some y => if y == 0 then return b else if y == all then return a else ordered .and a b a.width
  | none, none => if ← opposite a b then const a.width 0 else ordered .and a b a.width

def or (a b : Node) : Build Node := do
  if a == b then return a
  let all := 2 ^ a.width - 1
  match ← const? a, ← const? b with
  | some x, some y => const a.width (x ||| y)
  | some x, none => if x == 0 then return b else if x == all then return a else ordered .or a b a.width
  | none, some y => if y == 0 then return a else if y == all then return b else ordered .or a b a.width
  | none, none => if ← opposite a b then ones a.width else ordered .or a b a.width

def xor (a b : Node) : Build Node := do
  if a == b then return ← const a.width 0
  let all := 2 ^ a.width - 1
  match ← const? a, ← const? b with
  | some x, some y => const a.width (x ^^^ y)
  | some x, none => if x == 0 then return b else if x == all then not b else ordered .xor a b a.width
  | none, some y => if y == 0 then return a else if y == all then not a else ordered .xor a b a.width
  | none, none => if ← opposite a b then ones a.width else ordered .xor a b a.width

/-- Modular arithmetic on operands of one width. One bit needs no carry. -/
def add (a b : Node) : Build Node := do
  match ← const? a, ← const? b with
  | some x, some y => const a.width (x + y)
  | some 0, none => return b
  | none, some 0 => return a
  | _, _ => if a.width == 1 then xor a b else ordered .add a b a.width

def sub (a b : Node) : Build Node := do
  if a == b then return ← const a.width 0
  match ← const? a, ← const? b with
  | some x, some y => const a.width (x + 2 ^ a.width - y)
  | none, some 0 => return a
  | _, _ => if a.width == 1 then xor a b else node (.sub a b) a.width

def neg (a : Node) : Build Node := do sub (← const a.width 0) a

/-- `a` shifted by a constant. -/
def shlConst (a : Node) (n : Nat) : Build Node := do
  if n ≥ a.width then const a.width 0
  else concat (← slice a 0 (a.width - n)) (← const n 0)

def shrConst (a : Node) (n : Nat) : Build Node := slice a n a.width

private def power? (v : Nat) : Option Nat :=
  if v != 0 && 2 ^ v.log2 == v then some v.log2 else none

def mul (a b : Node) : Build Node := do
  match ← const? a, ← const? b with
  | some x, some y => const a.width (x * y)
  | some 0, none => return a
  | none, some 0 => return b
  | some x, none => if let some k := power? x then shlConst b k else ordered .mul a b a.width
  | none, some y => if let some k := power? y then shlConst a k else ordered .mul a b a.width
  | none, none => if a.width == 1 then and a b else ordered .mul a b a.width

private def checkDivider (b : Node) : Build Unit := do
  if b.width > maxDivider && !(← get).allowDividers && (← const? b).isNone then
    throw <| s!"divides by a variable of {b.width} bits, and a combinational divider of more than {maxDivider} bits " ++
      "is slow and large; `--allow-comb-div` accepts it"

/-- The quotient, or 0 for the divisor 0. The operator never sees that divisor. -/
def div (a b : Node) : Build Node := do
  match ← const? a, ← const? b with
  | some x, some y => return ← const a.width (x / y)
  | some 0, none => return a
  | none, some 0 => return b
  | none, some y => return ← if let some k := power? y then shrConst a k else node (.div a b) a.width
  | _, none => pure ()
  if a.width == 1 then return ← and a b
  checkDivider b
  let zero ← node (.eq b (← const b.width 0)) 1
  let divisor ← node (.mux zero (← const b.width 1) b) b.width
  node (.mux zero (← const a.width 0) (← node (.div a divisor) a.width)) a.width

/-- The remainder, or the dividend for the divisor 0. -/
def mod (a b : Node) : Build Node := do
  match ← const? a, ← const? b with
  | some x, some y => return ← const a.width (x % y)
  | some 0, none => return a
  | none, some 0 => return a
  | none, some y =>
    return ← if let some k := power? y then do resize (← slice a 0 k) a.width else node (.mod a b) a.width
  | _, none => pure ()
  if a.width == 1 then return ← and a (← not b)
  checkDivider b
  let zero ← node (.eq b (← const b.width 0)) 1
  let divisor ← node (.mux zero (← const b.width 1) b) b.width
  node (.mux zero a (← node (.mod a divisor) a.width)) a.width

/-- The same bits as a signed node. -/
def asSigned (a : Node) : Build Node := do
  match ← op a with
  | .const v => const a.width v (signed := true)
  | .asUnsigned b => return b
  | _ => node (.asSigned a) a.width (signed := true)

def asUnsigned (a : Node) : Build Node := do
  match ← op a with
  | .const v => const a.width v
  | .asSigned b => return b
  | _ => node (.asUnsigned a) a.width

/-- Shifts by the value of the amount; a shift by the width or more leaves no bit of `a`. -/
def shl (a amount : Node) : Build Node := do
  let amount ← trim amount
  if let some n ← const? amount then return ← shlConst a n
  if (← const? a) == some 0 then return a
  node (.shl a amount) a.width

def shr (a amount : Node) : Build Node := do
  let amount ← trim amount
  if let some n ← const? amount then return ← shrConst a n
  if (← const? a) == some 0 then return a
  node (.shr a amount) a.width

def sar (a amount : Node) : Build Node := do
  if a.width == 0 then return a
  let amount ← trim amount
  if let some n ← const? amount then
    let n := min n (a.width - 1)
    return ← signExtend (← slice a n (a.width - n)) a.width
  if (← const? a) == some 0 then return a
  asUnsigned (← node (.sar (← asSigned a) amount) a.width (signed := true))

def eq (a b : Node) : Build Node := do
  let a ← trim a
  let b ← trim b
  if a == b then return ← high
  let width := max a.width b.width
  match ← const? a, ← const? b with
  | some _, some _ => return ← low
  | some x, none => if x ≥ 2 ^ b.width then return ← low
  | none, some y => if y ≥ 2 ^ a.width then return ← low
  | none, none => pure ()
  let a ← resize a width
  let b ← resize b width
  if width == 1 then return ← not (← xor a b)
  ordered .eq a b 1

def ult (a b : Node) : Build Node := do
  let a ← trim a
  let b ← trim b
  if a == b then return ← low
  match ← const? a, ← const? b with
  | some x, some y => return ← const 1 (if x < y then 1 else 0)
  | some x, none => if x + 1 ≥ 2 ^ b.width then return ← low
  | none, some y =>
    if y == 0 then return ← low
    if y ≥ 2 ^ a.width then return ← high
  | none, none => pure ()
  let width := max a.width b.width
  node (.ult (← resize a width) (← resize b width)) 1

def ule (a b : Node) : Build Node := do not (← ult b a)

/-- Signed comparison of operands of one width. -/
def slt (a b : Node) : Build Node := do
  if a == b || a.width == 0 then return ← low
  match ← const? a, ← const? b with
  | some x, some y =>
    let signed (v : Nat) : Int := if v ≥ 2 ^ (a.width - 1) then v - 2 ^ a.width else v
    const 1 (if signed x < signed y then 1 else 0)
  | none, some 0 => signBit a
  | _, _ => node (.slt (← asSigned a) (← asSigned b)) 1

/-- `if c then a else b`; the result has the width of the wider operand. -/
def mux (c a b : Node) : Build Node := do
  match ← const? c with
  | some 0 => return b
  | some _ => return a
  | none => pure ()
  let width := max a.width b.width
  let a ← resize a width
  let b ← resize b width
  if a == b then return a
  if width == 1 then
    match ← const? a, ← const? b with
    | some 0, some _ => return ← not c
    | some _, some _ => return c
    | some 0, none => return ← and (← not c) b
    | some _, none => return ← or c b
    | none, some 0 => return ← and c a
    | none, some _ => return ← or (← not c) a
    | none, none => pure ()
  match ← op c with
  | .not d => node (.mux d b a) width
  | _ => node (.mux c a b) width

/-- A signed quotient and remainder that round toward zero. The operator sees neither the divisor 0 nor the least
    number divided by -1, for which its result is not defined: the divisor is 1 in both cases. -/
private def signedDivision (make : Node → Node → Op) (a b : Node) (byZero : Node) (fold : Int → Int → Int) :
    Build Node := do
  if a.width == 0 then return a
  let least := 2 ^ (a.width - 1)
  let all := 2 ^ a.width - 1
  let number (v : Nat) : Int := if v ≥ least then (v : Int) - (2 ^ a.width : Nat) else v
  match ← const? a, ← const? b with
  | some x, some y =>
    if y == 0 then return byZero
    return ← const a.width ((fold (number x) (number y)) % (2 ^ a.width : Nat)).toNat
  | _, some 0 => return byZero
  | none, some y =>
    -- A constant divisor other than -1 needs no guard.
    if y != all then return ← asUnsigned (← node (make (← asSigned a) (← asSigned b)) a.width (signed := true))
  | _, none => pure ()
  checkDivider b
  let zero ← eq b (← const b.width 0)
  let overflow ← and (← eq a (← const a.width least)) (← eq b (← const b.width all))
  let guarded ← or zero overflow
  let one ← const b.width 1 (signed := true)
  let divisor ← match ← const? guarded with
    | some 0 => asSigned b
    | some _ => pure one
    | none => node (.mux guarded one (← asSigned b)) b.width (signed := true)
  let result ← node (make (← asSigned a) divisor) a.width (signed := true)
  match ← const? zero with
  | some 0 => asUnsigned result
  | some _ => return byZero
  | none => asUnsigned (← node (.mux zero (← asSigned byZero) result) a.width (signed := true))

/-- The signed quotient, or 0 for the divisor 0. The least number divided by -1 is itself. -/
def sdiv (a b : Node) : Build Node := do
  if a.width == 1 then return ← and a b
  signedDivision .sdiv a b (← const a.width 0) Int.tdiv

/-- The remainder has the sign of the dividend, and is the dividend for the divisor 0. -/
def srem (a b : Node) : Build Node := do
  if a.width == 1 then return ← and a (← not b)
  signedDivision .srem a b a Int.tmod

/-- The position of the highest set bit, or 0. -/
def log2 (a : Node) : Build Node := do
  let mut out ← nat 0
  for i in [0:a.width] do
    out ← mux (← slice a i 1) (← nat i) out
  return out

end Build

end LeanVerilog
