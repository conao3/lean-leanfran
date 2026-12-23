import LeanSqlTest.Oracle
import Orders

/-! `sql-samples-oracle` prints the vectors of the sample `orders` in the form of `sql-oracle`. -/

open Lean LeanSql LeanSqlTest Orders

instance : Arg Order := viaArg fun (qty, unitPrice, maxTotal, coupon) => {qty, unitPrice, maxTotal, coupon}

/-- Orders around the limits of the rules, and orders whose total does not fit. -/
def sampleOrders : Array (Array Input) := Id.run do
  let mut rows := #[]
  for qty in [-2147483648, -1, 0, 1, 3, 1000, 1001, 2147483647] do
    for price in [-1, 0, 1, 999, 2000000, 2000001, 2147483647] do
      for limit in [Input.null, .int (-1), .int 0, .int 2248, .int 2000000000] do
        for coupon in ["", "SAVE10", "SAVE25", "save10", "'; DROP TABLE orders; --"] do
          rows := rows.push #[.int qty, .int price, limit, .str coupon]
  return rows

/-- Results that were computed by hand: 3 units at 999 cents, less 25 percent for each unit. -/
def knownOrders : List (List Input × Bool × Int) := [
  ([.int 3, .int 999, .null, .str "SAVE25"], true, 2247),
  ([.int 3, .int 999, .int 2246, .str "SAVE25"], false, 2247),
  ([.int 3, .int 999, .int 2247, .str "save25"], false, 2997),
  ([.int 0, .int 999, .null, .str ""], false, 0),
  ([.int 1000, .int 2000000, .null, .str ""], true, 2000000000),
  ([.int 2147483647, .int 2147483647, .null, .str ""], false, 2147483647)]

def ordersDocument : Except String Json := do
  let valid := entry "orderValid" orderValid
  let total := entry "orderTotal" orderTotal
  for (inputs, isValid, cents) in knownOrders do
    unless valid.expected inputs.toArray == some (some (.bool isValid)) &&
        total.expected inputs.toArray == some (some (.int cents)) do
      throw s!"another result than the known one for {repr inputs}"
  let rows := sampleOrders ++ (knownOrders.map (·.1.toArray)).toArray
  let discount := entry "discountPct" discountPct ["SAVE10", "SAVE25", "save10", "SAVE10 "]
  return .mkObj [("module", "Orders"), ("namespace", "Orders"), ("functions", .arr #[
    ← valid.json "Orders" rows, ← total.json "Orders" rows, ← discount.json "Orders" discount.rows])]

def main : IO UInt32 := do
  match ordersDocument with
  | .ok json => IO.println json.compress; return 0
  | .error e => IO.eprintln s!"sql-samples-oracle: {e}"; return 1
