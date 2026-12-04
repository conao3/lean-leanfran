import { lean, type LeanBlock } from "leanfran"
import type { Nat } from "leanfran/schema"
import { model } from "leanfran/verify"
import * as spec from "./_lean/stock.ts"
import type { Item, Kind } from "./_lean/stock.ts"

export const block: LeanBlock = lean(
  "spec",
  String.raw`
inductive Kind where
  | tool
  | food
  deriving DecidableEq

structure Item where
  name : String
  kind : Kind
  qty : Nat

def total (stock : List Item) : Int := (stock.map fun i => (i.qty : Int)).sum

def sameLength (stock : List Item) (_name : String) (_n : Int) (r : List Item) : Bool :=
  r.length == stock.length

def grows (stock : List Item) (_name : String) (n : Int) (r : List Item) : Bool :=
  decide (0 ≤ n → total stock ≤ total r)

def shrinks (stock : List Item) (_kind : Kind) (r : List Item) : Bool := decide (total r ≤ total stock)

def without (_stock : List Item) (kind : Kind) (r : List Item) : Bool := r.all (·.kind != kind)

inductive Cmd where
  | restock (name : String) (n : Nat)
  | discard (kind : Kind)

structure StepObs where
  totalQty : Int
  items : List Item

def init : List Item :=
  [{ name := "kit", kind := .tool, qty := 2 },
   { name := "kit", kind := .food, qty := 3 },
   { name := "saw", kind := .tool, qty := 1 }]

def advance (stock : List Item) (command : Cmd) : List Item :=
  match command with
  | .restock name n =>
    stock.map fun i => if i.name == name then { i with qty := i.qty + n } else i
  | .discard kind => stock.filter (·.kind != kind)

def step (stock : List Item) (command : Cmd) : List Item × StepObs :=
  let items := advance stock command
  (items, { totalQty := total items, items })

def trace (stock : List Item) (commands : List Cmd) : List StepObs :=
  match commands with
  | [] => []
  | command :: rest =>
    let (next, observation) := step stock command
    observation :: trace next rest

def Preserves (start : List Item) (transition : List Item → Cmd → List Item × StepObs)
    (inv : List Item → Prop) : Prop :=
  inv start ∧ ∀ s, inv s → ∀ c, inv (transition s c).1

theorem totalNonnegative (stock : List Item) : 0 ≤ total stock := by
  induction stock with
  | nil => simp [total]
  | cons i rest ih =>
    simpa [total] using Int.add_nonneg (Int.natCast_nonneg i.qty) ih

theorem stepPreservesNonNeg : Preserves init step (fun stock => 0 ≤ total stock) :=
  ⟨totalNonnegative init, fun stock _ command => totalNonnegative (step stock command).1⟩

theorem machineOK : Preserves init step (fun stock => 0 ≤ total stock) := stepPreservesNonNeg
`,
)

export function total(stock: readonly Item[]): bigint {
  let t = 0n
  for (const i of stock) t += i.qty
  return t
}

model(total, { refines: spec.total })

export function restock(stock: readonly Item[], name: string, n: Nat): Item[] {
  const out: Item[] = []
  for (const i of stock) {
    if (i.name === name) {
      const j: Item = { name: i.name, kind: i.kind, qty: i.qty + n }
      out.push(j)
    } else out.push(i)
  }
  return out
}

model(restock, { ensures: { same_length: spec.sameLength, grows: spec.grows } })

export function discard(stock: readonly Item[], kind: Kind): Item[] {
  return stock.filter((i) => i.kind !== kind)
}

model(discard, { ensures: { shrinks: spec.shrinks, without: spec.without } })

export { spec }
