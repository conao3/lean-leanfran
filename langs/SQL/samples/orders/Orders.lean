/-! The rules of an order, with their proofs. The database runs the same definitions. -/

namespace Orders

/-- One row of the table `orders`. Prices are in cents. -/
structure Order where
  qty : Int32
  unitPrice : Int32
  maxTotal : Option Int32
  coupon : String

/-- The discount of a coupon in percent. A code that is not in the list has no discount. -/
def discountPct (coupon : String) : Int32 :=
  match coupon with
  | "SAVE10" => 10
  | "SAVE25" => 25
  | _ => 0

/-- The price of one unit after the discount, without the fraction of a cent. -/
def netPrice (order : Order) : Int :=
  (order.unitPrice.toInt * (100 - (discountPct order.coupon).toInt)).tdiv 100

/-- The total without the limits of a fixed-width integer. -/
def exactTotal (order : Order) : Int := order.qty.toInt * netPrice order

/-- The total in cents. A total that an `Int32` does not hold becomes the nearest `Int32`. -/
def orderTotal (order : Order) : Int32 := .ofIntClamp (exactTotal order)

/-- Whether the shop accepts an order. -/
def orderValid (order : Order) : Bool :=
  1 ≤ order.qty && order.qty ≤ 1000 &&
  0 ≤ order.unitPrice && order.unitPrice ≤ 2000000 &&
  (order.coupon == "" || discountPct order.coupon != 0) &&
  order.maxTotal.all (orderTotal order ≤ ·)

theorem discountPct_range (coupon : String) :
    0 ≤ (discountPct coupon).toInt ∧ (discountPct coupon).toInt ≤ 25 := by
  unfold discountPct
  split <;> decide

/-- The ranges that a valid order has. -/
theorem valid_ranges {order : Order} (h : orderValid order) :
    1 ≤ order.qty.toInt ∧ order.qty.toInt ≤ 1000 ∧
    0 ≤ order.unitPrice.toInt ∧ order.unitPrice.toInt ≤ 2000000 := by
  simp only [orderValid, Bool.and_eq_true, decide_eq_true_eq, Int32.le_iff_toInt_le] at h
  obtain ⟨⟨⟨⟨⟨h1, h2⟩, h3⟩, h4⟩, _⟩, _⟩ := h
  exact ⟨h1, h2, h3, h4⟩

theorem netPrice_nonneg {order : Order} (h : 0 ≤ order.unitPrice.toInt) : 0 ≤ netPrice order := by
  have range := discountPct_range order.coupon
  exact Int.tdiv_nonneg (Int.mul_nonneg h (by omega)) (by decide)

/-- A discount never raises the price. -/
theorem netPrice_le {order : Order} (h : 0 ≤ order.unitPrice.toInt) : netPrice order ≤ order.unitPrice.toInt := by
  have range := discountPct_range order.coupon
  have : order.unitPrice.toInt * (100 - (discountPct order.coupon).toInt) ≤ order.unitPrice.toInt * 100 :=
    Int.mul_le_mul_of_nonneg_left (by omega) h
  have low : 0 ≤ order.unitPrice.toInt * (100 - (discountPct order.coupon).toInt) := Int.mul_nonneg h (by omega)
  unfold netPrice
  rw [Int.tdiv_eq_ediv_of_nonneg low]
  omega

theorem exactTotal_range {order : Order} (h : orderValid order) :
    0 ≤ exactTotal order ∧ exactTotal order ≤ 2000000000 := by
  have ⟨h1, h2, h3, h4⟩ := valid_ranges h
  have low := netPrice_nonneg h3
  have high := netPrice_le h3
  refine ⟨Int.mul_nonneg (by omega) low, ?_⟩
  have : order.qty.toInt * netPrice order ≤ 1000 * 2000000 := Int.mul_le_mul h2 (by omega) low (by decide)
  exact this

/-- The total of a valid order is exact: no overflow and no clamping. -/
theorem orderTotal_exact {order : Order} (h : orderValid order) : (orderTotal order).toInt = exactTotal order := by
  have ⟨low, high⟩ := exactTotal_range h
  have min : Int32.minValue.toInt = -2147483648 := by decide
  have max : Int32.maxValue.toInt = 2147483647 := by decide
  unfold orderTotal Int32.ofIntClamp
  rw [dite_eq_left (by omega), dite_eq_left (by omega)]
  exact Int32.toInt_ofIntLE ..

theorem orderTotal_nonneg {order : Order} (h : orderValid order) : 0 ≤ (orderTotal order).toInt := by
  rw [orderTotal_exact h]
  exact (exactTotal_range h).1

/-- A valid order does not cost more than its limit. -/
theorem orderTotal_le_maxTotal {order : Order} {limit : Int32} (h : orderValid order)
    (some : order.maxTotal = some limit) : orderTotal order ≤ limit := by
  simp only [orderValid, some, Option.all_some, Bool.and_eq_true, decide_eq_true_eq] at h
  exact h.2

/-- More units at the same price and with the same coupon never cost less. -/
theorem orderTotal_mono {a b : Order} (ha : orderValid a) (hb : orderValid b) (qty : a.qty ≤ b.qty)
    (price : a.unitPrice = b.unitPrice) (coupon : a.coupon = b.coupon) : orderTotal a ≤ orderTotal b := by
  rw [Int32.le_iff_toInt_le] at *
  rw [orderTotal_exact ha, orderTotal_exact hb]
  have same : netPrice a = netPrice b := by simp only [netPrice, price, coupon]
  unfold exactTotal
  rw [same]
  exact Int.mul_le_mul_of_nonneg_right qty (netPrice_nonneg (valid_ranges hb).2.2.1)

end Orders
