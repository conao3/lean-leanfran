namespace Pricing

/-- A purchase with a positive quantity. -/
structure LineItem where
  cents : Nat
  quantity : Nat
  positive : 0 < quantity

/-- Compute the total price in cents. -/
def total (items : List LineItem) : Nat :=
  items.foldl (fun sum item => sum + item.cents * item.quantity) 0

end Pricing
