import Foundation

public struct LeanUnit: Hashable, Sendable { public init() {} }
public struct LeanBytes: Hashable, Sendable {
  public let bytes: [UInt8]
  public init(_ bytes: [UInt8]) { self.bytes = bytes }
  public var base64: String { Data(bytes).base64EncodedString() }
  public init(base64: String, path: String = "$") throws {
    guard let data = Data(base64Encoded: base64), data.base64EncodedString() == base64 else {
      throw ValidationError(path, "expected canonical Base64")
    }
    bytes = Array(data)
  }
}
extension LeanNat: ExpressibleByIntegerLiteral {
  public init(integerLiteral value: UInt64) { self.init(value) }
  public init?(_ digits: String) {
    guard !digits.isEmpty, digits.utf8.allSatisfy({ (48...57).contains($0) }) else { return nil }
    self = RT.nat(digits).nat
  }
}
extension LeanInt: ExpressibleByIntegerLiteral {
  public init(integerLiteral value: Int64) { self.init(LeanNat(value.magnitude), value < 0) }
  public init?(_ digits: String) {
    let negative = digits.hasPrefix("-")
    guard let n = LeanNat(String(digits.dropFirst(negative ? 1 : 0))) else { return nil }
    self.init(n, negative)
  }
}
public struct LeanPair<A: Hashable & Sendable, B: Hashable & Sendable>: Hashable, Sendable {
  public let fst: A
  public let snd: B
  public init(_ fst: A, _ snd: B) { self.fst = fst; self.snd = snd }
}
public enum LeanExcept<E: Hashable & Sendable, A: Hashable & Sendable>: Hashable, Sendable {
  case error(E), ok(A)
}
public struct ValidationError: Error, Hashable {
  public let path: String
  public let message: String
  public init(_ path: String, _ message: String) { self.path = path; self.message = message }
}
public struct LeanIOError: Error, Hashable {
  public let message: String
  public init(_ message: String) { self.message = message }
}
public struct StaleError: Error, Hashable {
  public let message: String
  public init(_ message: String) { self.message = message }
}

// Codecs are constructed on demand. A named reference defers its fields so recursive
// and mutually recursive types do not recurse during static initialization.
public struct LeanCodec<T> {
  public let shape: LeanShape
  public let box: (T) -> LeanVal
  public let read: (LeanVal) -> T
  public init(_ shape: LeanShape, _ box: @escaping (T) -> LeanVal, _ read: @escaping (LeanVal) -> T)
  {
    self.shape = shape; self.box = box; self.read = read
  }
  public func refined(_ proof: LeanProof, _ bounds: [(String, String)]) -> Self {
    Self(.refined(shape, proof, bounds), box, read)
  }
  public func option() -> LeanCodec<T?> {
    LeanCodec<T?>(
      .option(shape), { x in x.map { RT.ctor(1, [box($0)]) } ?? LeanVal() },
      { RT.tag($0) == 0 ? .none : .some(read($0.obj!.fields[0])) })
  }
  public func sequence(list: Bool) -> LeanCodec<[T]> {
    LeanCodec<[T]>(
      .sequence(shape, list),
      { xs in
        list
          ? xs.reversed().reduce(LeanVal()) { RT.ctor(1, [box($1), $0]) } : RT.ctor(0, xs.map(box))
      }, { LeanShape.elements($0, list).map(read) })
  }
  public func pair<B>(_ b: LeanCodec<B>) -> LeanCodec<LeanPair<T, B>> {
    LeanCodec<LeanPair<T, B>>(
      .pair(shape, b.shape), { RT.ctor(0, [box($0.fst), b.box($0.snd)]) },
      { LeanPair(read($0.obj!.fields[0]), b.read($0.obj!.fields[1])) })
  }
  public func except<B>(_ b: LeanCodec<B>) -> LeanCodec<LeanExcept<T, B>> {
    LeanCodec<LeanExcept<T, B>>(
      .except(shape, b.shape),
      { x in
        switch x {
        case .error(let e): RT.ctor(0, [box(e)]);
        case .ok(let v): RT.ctor(1, [b.box(v)])
        }
      }, { RT.tag($0) == 0 ? .error(read($0.obj!.fields[0])) : .ok(b.read($0.obj!.fields[0])) })
  }
  public func validate(_ value: T, _ path: String = "$") throws {
    let x = box(value)
    defer { RT.dec(x) }
    try shape.validate(x, path)
  }
}
extension RT {
  public static var natCodec: LeanCodec<LeanNat> {
    LeanCodec(.integer("0", nil, false), { $0.value }, { $0.nat })
  }
  public static var intCodec: LeanCodec<LeanInt> {
    LeanCodec(.integer(nil, nil, true), { $0.value }, { $0.int })
  }
  public static func fin(_ max: String) -> LeanCodec<LeanNat> {
    LeanCodec(.integer("0", max, false), { $0.value }, { $0.nat })
  }
  public static func fixed<T: FixedWidthInteger>(_ type: T.Type) -> LeanCodec<T> {
    LeanCodec(
      .fixed(String(T.min), String(T.max), T.bitWidth, T.isSigned),
      { LeanVal(UInt64(truncatingIfNeeded: $0)) }, { T(truncatingIfNeeded: $0.scalar) })
  }
  public static var boolCodec: LeanCodec<Bool> {
    LeanCodec(.bool, { LeanVal($0 ? 1 : 0) }, { $0.scalar != 0 })
  }
  public static var stringCodec: LeanCodec<String> { LeanCodec(.string, string, { $0.text }) }
  public static var bytesCodec: LeanCodec<LeanBytes> {
    LeanCodec(.bytes, { bytes($0.bytes) }, { LeanBytes($0.obj!.bytes) })
  }
  public static var unitCodec: LeanCodec<LeanUnit> {
    LeanCodec(.unit, { _ in LeanVal() }, { _ in LeanUnit() })
  }
  public static var charCodec: LeanCodec<Unicode.Scalar> {
    LeanCodec(.char, { LeanVal(UInt64($0.value)) }, { Unicode.Scalar(UInt32($0.scalar))! })
  }
  public static var floatCodec: LeanCodec<Double> {
    LeanCodec(.float(false), { LeanVal($0.bitPattern) }, { Double(bitPattern: $0.scalar) })
  }
  public static var float32Codec: LeanCodec<Float> {
    LeanCodec(
      .float(true), { LeanVal(UInt64($0.bitPattern)) }, { Float(bitPattern: UInt32($0.scalar)) })
  }
}
public struct LeanProof {
  let field: String
  let message: String
  let decide: ([LeanVal]) -> LeanVal
  let owned: [Int]
  public init(
    _ field: String, _ message: String, _ decide: @escaping ([LeanVal]) -> LeanVal, _ owned: [Int]
  ) {
    self.field = field; self.message = message; self.decide = decide; self.owned = owned
  }
  func check(_ args: [LeanVal], _ path: String) throws {
    for i in owned { RT.inc(args[i]) }
    if decide(args).scalar == 0 { throw ValidationError(path, message) }
  }
}
public struct LeanField {
  let key: String
  let shape: LeanShape
  let slot: String
  let pos: Int
  let bounds: [(String, String)]
  public init(
    _ key: String, _ shape: LeanShape, _ slot: String, _ pos: Int, _ bounds: [(String, String)]
  ) {
    self.key = key; self.shape = shape; self.slot = slot; self.pos = pos; self.bounds = bounds
  }
}
public struct LeanVariant {
  let name: String
  let tag: UInt64
  let count: Int
  let trivial: Int?
  let fields: [LeanField]
  let proofs: [LeanProof]
  public init(
    _ name: String, _ tag: UInt64, _ count: Int, _ trivial: Int?, _ fields: [LeanField],
    _ proofs: [LeanProof]
  ) {
    self.name = name; self.tag = tag; self.count = count; self.trivial = trivial;
    self.fields = fields; self.proofs = proofs
  }
  public func pack(_ values: [LeanVal]) -> LeanVal {
    if let trivial { return values[trivial] }
    if count == 0 && fields.allSatisfy({ $0.slot == "none" }) { return LeanVal(tag) }
    let v = RT.ctor(tag, Array(repeating: LeanVal(), count: count))
    for (f, x) in zip(fields, values) {
      switch f.slot {
      case "obj": v.obj!.fields[f.pos] = x;
      case "none": break;
      default: v.obj!.scalars[f.pos] = x
      }
    }
    return v
  }
  public func unpack(_ v: LeanVal) -> [LeanVal] {
    fields.enumerated().map { i, f in
      if let trivial { return trivial == i ? v : LeanVal() }
      switch f.slot {
      case "obj": return v.obj!.fields[f.pos];
      case "none": return LeanVal();
      default: return v.obj!.scalars[f.pos]!
      }
    }
  }
}
public indirect enum LeanShape {
  case integer(String?, String?, Bool), fixed(String, String, Int, Bool), bool, string, char, unit,
    bytes, float(Bool)
  case sequence(LeanShape, Bool), option(LeanShape), pair(LeanShape, LeanShape), except(
    LeanShape, LeanShape)
  case refined(LeanShape, LeanProof, [(String, String)])
  case named(String, String, () -> [LeanVariant])

  static func elements(_ v: LeanVal, _ list: Bool) -> [LeanVal] {
    if !list { return v.obj!.fields }
    var xs = [LeanVal](), cursor = v
    while RT.tag(cursor) != 0 { xs.append(cursor.obj!.fields[0]); cursor = cursor.obj!.fields[1] }
    return xs
  }
  func validate(_ v: LeanVal, _ path: String) throws {
    switch self {
    case .integer(_, let max, false):
      if let max, max == "-1" || v.nat > RT.nat(max).nat {
        throw ValidationError(path, "out of range")
      }
    case .float(let small):
      if !(small ? RT.float32Codec.read(v).isFinite : RT.floatCodec.read(v).isFinite) {
        throw ValidationError(path, "expected finite number")
      }
    case .refined(let base, let proof, _):
      try base.validate(v, path); try proof.check([v], path)
    case .sequence(let d, let list):
      for (i, x) in Self.elements(v, list).enumerated() { try d.validate(x, path + "[\(i)]") }
    case .option(let d):
      if RT.tag(v) != 0 { try d.validate(v.obj!.fields[0], path + ".value") }
    case .pair(let a, let b):
      try a.validate(v.obj!.fields[0], path + ".fst");
      try b.validate(v.obj!.fields[1], path + ".snd")
    case .except(let e, let a):
      let err = RT.tag(v) == 0
      try (err ? e : a).validate(v.obj!.fields[0], path + (err ? ".error" : ".value"))
    case .named(_, let kind, let variants):
      let cases = variants()
      let variant = cases[cases.count == 1 ? 0 : Int(RT.tag(v))]
      let values = variant.unpack(v)
      let p = kind == "sum" ? path + ".fields" : path
      for (f, x) in zip(variant.fields, values) { try f.shape.validate(x, p + "." + f.key) }
      for proof in variant.proofs { try proof.check(values, p + "." + proof.field) }
    default: break
    }
  }
}
