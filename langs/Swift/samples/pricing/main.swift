import Leanfran

let item = try Pricing.LineItem.fromJson(#"{"cents":125,"quantity":3}"#)
let total = try Pricing.total([item, Pricing.LineItem(cents: 100, quantity: 2)])
precondition(total == 575)
print("\(total) cents")
