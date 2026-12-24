import Money
import Time

/-! Types of two headers that share a namespace. -/

namespace Entries

structure Entry where
  price : Money.Price
  hours : Time.Hours

def cents (x : Money.Price) : Nat := x.cents
def double (x : Entry) : Entry := ⟨⟨x.price.cents * 2⟩, ⟨x.hours.count * 2⟩⟩

end Entries
