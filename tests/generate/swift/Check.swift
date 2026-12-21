import Leanfran

@main enum Check {
  static func check(_ value: Bool) { precondition(value) }
  static func invalid<T>(_ path: String, _ f: () throws -> T) throws {
    do {
      _ = try f()
      fatalError("accepted invalid input at \(path)")
    } catch let e as ValidationError { precondition(e.path == path, "\(e)") }
  }
  static func main() throws {
    typealias API = Contract
    let huge = "1" + String(repeating: "0", count: 400)
    let row = API.Row(
      label: "🍎\0", active: true, count: LeanNat(huge)!, delta: LeanInt("-" + huge)!)
    try check(API.record(row) == API.Row.fromJson(row.toJson()))
    let choice = API.Choice.row(value: row)
    try check(API.variant(choice) == API.Choice.fromJson(choice.toJson()))
    try check(API.variant(.empty) == .empty)
    check(API.containers([[nil, 255]]) == [[nil, 255]])
    try invalid("$.x") { try API.finite(256) }
    try check(API.finite(255) == 255)
    check(API.widths(255, -128, .max, .min) == LeanPair(255, LeanPair(-128, LeanPair(.max, .min))))
    check(API.aliasResult(3) == .some(.some(3)))
    check(API.optionalUnit(LeanUnit()) == .some(LeanUnit()))
    check(API.optionalUnit(nil) == nil)
    let cases: [LeanNat??] = [nil, .some(nil), .some(.some(0))]
    for (x, json) in zip(cases, ["{}", #"{"value":{}}"#, #"{"value":{"value":0}}"#]) {
      let patch = API.Patch(value: x)
      try check(API.nested(x) == x && API.patchValue(patch) == patch)
      check(patch.toJson() == "{\"value\":" + json + "}")
      try check(API.Patch.fromJson(patch.toJson()) == patch)
    }
    try invalid("$.value") { try API.Patch.fromJson("{}") }
    try invalid("$.value") { try API.Patch.fromJson(#"{"value":null}"#) }
    try invalid("$.x") { try API.refined(5) }
    try check(API.refined(4) == 4)
    let ticket = try API.Ticket(count: 2, label: "é猫🌱")
    try check(API.checked(ticket) == API.Ticket.fromJson(ticket.toJson()))
    try invalid("$.allowed") { try API.Ticket.fromJson(#"{"count":4,"label":"ok"}"#) }
    try invalid("$.short") { try API.Ticket(count: 2, label: "abcd") }
    try invalid("$.count") { try API.Ticket.fromJson(#"{"count":1,"co\u0075nt":2,"label":""}"#) }
    try invalid("$.label") { try API.Ticket.fromJson(#"{"count":1,"label":"\ud800"}"#) }
    try invalid("$.count") { try API.Ticket.fromJson(#"{"count":1e0,"label":""}"#) }
    try invalid("$.extra") { try API.Ticket.fromJson(#"{"count":1,"label":"","extra":0}"#) }
    let bytes = LeanBytes([0, 255])
    try check(API.binary(bytes) == bytes && API.basic(row.count) == row.count)
    print(try API.Ticket.jsonSchema())
  }
}
