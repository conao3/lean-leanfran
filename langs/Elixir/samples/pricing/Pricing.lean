namespace Pricing

structure LineItem where
  cents : Nat
  quantity : Nat
  positive : 0 < quantity

inductive Discount where
  | regular
  | percent (value : Fin 101)
  | coupon (code : String) (cents : Nat)

def subtotal (items : List LineItem) : Nat :=
  items.foldl (fun sum item => sum + item.cents * item.quantity) 0

def total (items : List LineItem) (discount : Discount) : Nat :=
  let sum := subtotal items
  match discount with
  | .regular => sum
  | .percent value => sum * (100 - value) / 100
  | .coupon _ cents => sum - cents

end Pricing
