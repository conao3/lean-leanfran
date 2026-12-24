import Money
import Time

/-! Types of two headers in the namespace of this module. -/

namespace Bill

structure Bill where
  price : Money.Price
  hours : Time.Hours

def sameBill (x : Bill) : Bill := x

end Bill
