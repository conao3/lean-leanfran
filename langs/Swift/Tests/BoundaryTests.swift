import Foundation
import Leanfran

#if os(Linux)
  import Glibc
#else
  import Darwin
#endif

@main enum BoundaryTests {
  typealias B = Boundaries
  static func check(_ value: Bool, line: Int = #line) { precondition(value, "line \(line)") }
  static func invalid<T>(_ path: String, _ body: () throws -> T) throws {
    do { _ = try body(); fatalError("expected validation error at \(path)") } catch let e
      as ValidationError
    { precondition(e.path == path, "expected \(path), got \(e)") }
  }
  static func main() throws {
    let bytes = LeanBytes([0, 255])
    let p = try B.Packet(
      data: bytes, tree: .branch(children: [.leaf(data: bytes)]), color: .red,
      nested: [nil, .some(nil), .some(.some(bytes))], unit: LeanUnit(),
      pair: LeanPair(bytes, .ok(bytes)), small: B.Small(value: 1))
    try check(B.Packet.fromJson(p.toJson()) == p)
    try check(B.packet(p) == [p])
    try invalid("$.value") { try B.Small(value: 3) }
    try invalid("$.x") { try B.refined(bytes) }
    try invalid("$.x") { try B.zeroBound(0) }
    try invalid("$.data") {
      try B.Packet.fromJson(p.toJson().replacingOccurrences(of: "AP8=", with: "AP9="))
    }
    for invalidText in ["AP8", "AP8=\n", "_w==", "AA=A", "===="] {
      try invalid("$") { try LeanBytes(base64: invalidText) }
    }
    let r = B.Reserved(hash2: 1, class2: 2, toH: 3, deconstructKeys: 4)
    try check(B.Reserved.fromJson(r.toJson()) == r && r.toJson().contains("\"class\":2"))
    let mixed = try B.Mixed(
      obj: 5, size: .max, idx: .min, f: 1.5, f32: -2, flag: true, cp: "🍎", signed: -128)
    try check(
      B.echo(mixed) == mixed
        && B.project(mixed) == LeanPair(.max, LeanPair(.min, LeanPair("🍎", true))))
    try check(B.Mixed.fromJson(mixed.toJson()) == mixed)
    try invalid("$.f") {
      try B.Mixed.fromJson(mixed.toJson().replacingOccurrences(of: "1.5", with: "1e999"))
    }
    let w = try B.Widths(
      u8: 255, u16: .max, u32: .max, u64: .max, i8: .min, i16: .min, i32: .min, i64: .min,
      signed: -1, bound: 4)
    try check(B.Widths.fromJson(w.toJson()) == w)
    try invalid("$.u8") {
      try B.Widths.fromJson(w.toJson().replacingOccurrences(of: "255", with: "256"))
    }
    try invalid("$.signed") {
      try B.Widths.fromJson(
        w.toJson().replacingOccurrences(
          of: "\"signed\":-1", with: "\"signed\":" + String(repeating: "9", count: 4097)))
    }
    check(B.base(8) == 8 && B.infallible(9) == 9 && B.clock() > 0)
    check(B.isNegOne8(-1) && !B.isNegOne8(0) && !B.isNegOne8(127))
    try check(B.bump(7) == 8 && B.effect(3) == 3)
    check(B.env("LEANFRAN_SWIFT_TEST") == "works")
    do { _ = try B.failWith("expected"); fatalError() } catch let e as LeanIOError {
      check(e.message.contains("expected"))
    }
    let path = "test-out/io.txt"
    _ = try B.writeBytes(path, bytes)
    try check(B.readBytes(path) == bytes)
    _ = try B.writeText(path, "猫\n")
    try check(B.readText(path) == "猫\n")
    do { _ = try B.readText(path + ".missing"); fatalError() } catch let e as LeanIOError {
      check(
        e.message
          == "no such file or directory (error code: \(ENOENT))\n  file: \(path).missing")
    }
    let single = B.Single.wrap(value: 77)
    try check(B.unwrap(single) == 77 && B.Single.fromJson(single.toJson()) == single)
    try check(B.child() == 7)
    try check(B.pipe("猫\n") == "猫\n")
    _ = try B.say("swift-io")
    try invalid("$") { try B.Packet.jsonSchema(target: "unknown") }
    print(p.toJson())
    for target in ["draft-2020-12", "draft-07", "openapi-3.0"] {
      print(try B.Packet.jsonSchema(target: target))
      print(try B.Limits.jsonSchema(target: target))
    }
  }
}
