namespace Pricing

/-- An order line with a positive quantity. -/
structure LineItem where
  cents : Nat
  quantity : Nat
  positive : 0 < quantity

/-- Sum the line totals in cents.
An empty order costs zero. -/
def total (items : List LineItem) : Nat :=
  items.foldl (fun sum item => sum + item.cents * item.quantity) 0

end Pricing
