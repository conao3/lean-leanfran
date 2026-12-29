import Lean
import Leanfran.Names

open Lean Meta

namespace Leanfran.Marshal

def literalInt? (e : Lean.Expr) : MetaM (Option Int) := do
  let e ← instantiateMVars e
  if let some i := e.int? then return some i
  if let some n ← (evalNat e).run then return some (Int.ofNat n)
  return none

def fixedLiteral (t : Lean.Expr) (c : Int) : MetaM (Option Int) := do
  match (← whnfR t).getAppFnArgs with
  | (``UInt8, _) => return some (c.emod (2 ^ 8))
  | (``UInt16, _) => return some (c.emod (2 ^ 16))
  | (``UInt32, _) => return some (c.emod (2 ^ 32))
  | (``UInt64, _) | (``USize, _) => return some (c.emod (2 ^ 64))
  | (``Int8, _) => return some (c.bmod (2 ^ 8))
  | (``Int16, _) => return some (c.bmod (2 ^ 16))
  | (``Int32, _) => return some (c.bmod (2 ^ 32))
  | (``Int64, _) | (``ISize, _) => return some (c.bmod (2 ^ 64))
  | (``Fin, #[n]) => return (← (evalNat n).run).map fun n => c.emod n
  | _ => return some c

inductive Comparison where
  | lt | le | gt | ge

structure Bound where
  op : Comparison
  lengthKind : Option String
  value : Int

structure Bounds where
  views : Bool := false
  bytes : Bool := false
  floats : Bool := false
  /-- Adjust a literal using the type of the compared expression or the literal itself. -/
  adjust : Expr → Expr → Int → MetaM (Option Int) := fun _ _ n => pure (some n)

def fixedBounds : Bounds := {
  views := true
  adjust := fun target _ n => do fixedLiteral (← inferType target) n
}

def boundOf (cfg : Bounds) (v p : Expr) : MetaM (Option Bound) := do
  let p := p.consumeMData
  let (op, a, b) : Comparison × Expr × Expr ← match p.getAppFnArgs with
    | (``LT.lt, #[_, _, a, b]) => pure (.lt, a, b)
    | (``LE.le, #[_, _, a, b]) => pure (.le, a, b)
    | (``GT.gt, #[_, _, a, b]) => pure (.gt, a, b)
    | (``GE.ge, #[_, _, a, b]) => pure (.ge, a, b)
    | _ => return none
  let lenKind (e : Lean.Expr) : Option String := match e.getAppFnArgs with
    | (``String.length, #[x]) => if x == v then some "Length" else none
    | (``List.length, #[_, x]) => if x == v then some "Items" else none
    | (``ByteArray.size, #[x]) => if cfg.bytes && x == v then some "Items" else none
    | (``FloatArray.size, #[x]) => if cfg.floats && x == v then some "Items" else none
    | (``Array.size, #[_, x]) => if x == v then some "Items" else none
    | _ => none
  let flip : Comparison → Comparison
    | .lt => .gt | .le => .ge | .gt => .lt | _ => .le
  let isNumericView (e : Lean.Expr) : Bool :=
    if !cfg.views then e == v else
    let e := match e.getAppFnArgs with | (``Int.ofNat, #[x]) => x | _ => e
    e == v || match e.getAppFnArgs with
      | (n, #[x]) =>
        ([``UInt8.toNat, ``UInt16.toNat, ``UInt32.toNat, ``UInt64.toNat, ``USize.toNat,
          ``Int8.toInt, ``Int16.toInt, ``Int32.toInt, ``Int64.toInt, ``ISize.toInt].contains n) && x == v
      | (``Fin.val, #[_, x]) => x == v
      | _ => false
  let (op, target, lit) := if isNumericView a || (lenKind a).isSome then (op, a, b) else (flip op, b, a)
  let some c ← literalInt? lit | return none
  let lengthKind := lenKind target
  if lengthKind.isNone && !isNumericView target then return none
  let some value ← if target == v then cfg.adjust target lit c else pure (some c) | return none
  return some { op, lengthKind, value }

def Bound.schema (b : Bound) : String × Int := Id.run do
  let c := b.value
  if let some k := b.lengthKind then
    return match b.op with
      | .lt => (s!"max{k}", c - 1)
      | .le => (s!"max{k}", c)
      | .gt => (s!"min{k}", c + 1)
      | _ => (s!"min{k}", c)
  return match b.op with
    | .lt => ("exclusiveMaximum", c)
    | .le => ("maximum", c)
    | .gt => ("exclusiveMinimum", c)
    | _ => ("minimum", c)

private def Bound.validSchema? (b : Bound) : Option (String × Int) := do
  let (key, val) := b.schema
  if b.lengthKind.isSome && val < 0 then none else some (key, val)

def schemaBound (cfg : Bounds) (v p : Expr) : MetaM (Option (String × Int)) := do
  let some b ← boundOf cfg v p | return none
  return b.validSchema?

/-- Keep the strongest bound for each schema key in first occurrence order. -/
def boundsOf (cfg : Bounds) (v p : Expr) : MetaM (Array Bound) := do
  let mut pending := [p]
  let mut out : Array Bound := #[]
  while let q :: rest := pending do
    pending := rest
    if let (``And, #[a, b]) := q.consumeMData.getAppFnArgs then
      pending := a :: b :: rest
      continue
    let some bound ← boundOf cfg v q | continue
    let some (key, value) := bound.validSchema? | continue
    if let some i := out.findIdx? (fun old => old.schema.1 == key) then
      out := out.modify i fun previous =>
        let old := previous.schema.2
        match bound.op with
        | .lt | .le => if value < old then bound else previous
        | .gt | .ge => if value > old then bound else previous
    else
      out := out.push bound
  return out

def schemaBounds (cfg : Bounds) (v p : Expr) : MetaM (Array (String × Int)) := do
  return (← boundsOf cfg v p).map Bound.schema

end Leanfran.Marshal
