public protocol LeanJsonValue: Sendable, Hashable {
  static var _codec: LeanCodec<Self> { get }
}
extension LeanJsonValue {
  public func toJson() -> String {
    let codec = Self._codec
    let value = codec.box(self)
    defer { RT.dec(value) }
    return codec.shape.json(value).render
  }
  public static func fromJson(_ json: String) throws -> Self {
    var parser = Parser(bytes: Array(json.utf8))
    let input = try parser.value("$", 0)
    parser.space()
    guard parser.end else { throw ValidationError("$", "trailing input") }
    let value = try _codec.shape.decode(input, "$")
    defer { RT.dec(value) }
    try _codec.shape.validate(value, "$")
    return _codec.read(value)
  }
}

enum Json {
  case object([String: Json]), array([Json]), string(String), number(String), bool(Bool), null
  var render: String {
    switch self {
    case .object(let o):
      return "{"
        + o.keys.sorted().map { Json.string($0).render + ":" + o[$0]!.render }.joined(
          separator: ",") + "}"
    case .array(let a): return "[" + a.map(\.render).joined(separator: ",") + "]"
    case .string(let s):
      var out = "\""
      for c in s.unicodeScalars {
        switch c.value {
        case 34: out += "\\\""
        case 92: out += "\\\\"
        case 0...31: out += "\\u00" + (c.value < 16 ? "0" : "") + String(c.value, radix: 16)
        default: out.unicodeScalars.append(c)
        }
      }
      return out + "\""
    case .number(let s): return s
    case .bool(let b): return String(b)
    case .null: return "null"
    }
  }
  func fields(_ keys: [String], _ path: String) throws -> [String: Json] {
    guard case .object(let o) = self else { throw ValidationError(path, "expected object") }
    for k in keys where o[k] == nil { throw ValidationError(path + "." + k, "missing field") }
    for k in o.keys.sorted() where !keys.contains(k) {
      throw ValidationError(path + "." + k, "unexpected field")
    }
    return o
  }
}

// Keep the original number tokens. Converting through Double loses large integers
// and would also accept 1e0 for a field whose wire type is an integer.
private struct Parser {
  let bytes: [UInt8]
  var i = 0
  var end: Bool { i == bytes.count }
  var next: UInt8 { end ? 0 : bytes[i] }
  mutating func take(_ c: UInt8) -> Bool {
    guard next == c && !end else { return false }
    i += 1
    return true
  }
  mutating func space() { while [9, 10, 13, 32].contains(next) { i += 1 } }
  mutating func digits(_ path: String) throws {
    let start = i
    while (48...57).contains(next) { i += 1 }
    if start == i { throw ValidationError(path, "expected digit") }
  }
  mutating func hex(_ path: String) throws -> UInt32 {
    var n: UInt32 = 0
    for _ in 0..<4 {
      guard let d = UInt32(String(Unicode.Scalar(next)), radix: 16) else {
        throw ValidationError(path, "invalid unicode escape")
      }
      n = n * 16 + d; i += 1
    }
    return n
  }
  mutating func string(_ path: String) throws -> String {
    let invalid = ValidationError(path, "invalid string")
    guard take(34) else { throw invalid }
    var out = [UInt8]()
    while !take(34) {
      guard next >= 32 else { throw invalid }
      if !take(92) { out.append(next); i += 1; continue }
      let escape = next
      guard !end else { throw invalid }
      i += 1
      switch escape {
      case 34, 47, 92: out.append(escape)
      case 98: out.append(8)
      case 102: out.append(12)
      case 110: out.append(10)
      case 114: out.append(13)
      case 116: out.append(9)
      case 117:
        var n = try hex(path)
        if (0xd800...0xdbff).contains(n) {
          guard take(92), take(117) else { throw invalid }
          let low = try hex(path)
          guard (0xdc00...0xdfff).contains(low) else { throw invalid }
          n = 0x10000 + (n - 0xd800) * 1024 + (low - 0xdc00)
        }
        guard let scalar = Unicode.Scalar(n) else { throw invalid }
        out += String(scalar).utf8
      default: throw invalid
      }
    }
    return String(decoding: out, as: UTF8.self)
  }
  mutating func value(_ path: String, _ depth: Int) throws -> Json {
    guard depth < 128 else { throw ValidationError(path, "nesting limit") }
    space()
    if take(123) {
      var o = [String: Json]()
      space()
      if take(125) { return .object(o) }
      repeat {
        space()
        let key = try string(path)
        let p = path + "." + key
        guard o[key] == nil else { throw ValidationError(p, "duplicate key") }
        space()
        guard take(58) else { throw ValidationError(p, "expected colon") }
        o[key] = try value(p, depth + 1)
        space()
      } while take(44)
      guard take(125) else { throw ValidationError(path, "expected end of object") }
      return .object(o)
    }
    if take(91) {
      var a = [Json]()
      space()
      if take(93) { return .array(a) }
      repeat {
        a.append(try value(path + "[\(a.count)]", depth + 1)); space()
      } while take(44)
      guard take(93) else { throw ValidationError(path, "expected end of array") }
      return .array(a)
    }
    if next == 34 { return .string(try string(path)) }
    for (word, result) in [("true", Json.bool(true)), ("false", .bool(false)), ("null", .null)]
    where bytes[i...].starts(with: word.utf8) {
      i += word.utf8.count
      return result
    }
    let start = i
    _ = take(45)
    if take(48) {
      if (48...57).contains(next) { throw ValidationError(path, "leading zero") }
    } else {
      try digits(path)
    }
    if take(46) { try digits(path) }
    if take(101) || take(69) { _ = take(43) || take(45); try digits(path) }
    guard i - start <= 4096 else { throw ValidationError(path, "number too long") }
    return .number(String(decoding: bytes[start..<i], as: UTF8.self))
  }
}

extension LeanShape {
  func json(_ v: LeanVal) -> Json {
    switch self {
    case .unit: return .null
    case .bool: return .bool(v.scalar != 0)
    case .char: return .string(String(RT.charCodec.read(v)))
    case .string: return .string(v.text)
    case .bytes: return .string(RT.bytesCodec.read(v).base64)
    case .integer(_, _, let signed): return .number(signed ? v.signed : v.natural)
    case .fixed(_, _, let bits, let signed):
      let shift = 64 - bits
      let x = v.scalar << shift
      return .number(signed ? String(Int64(bitPattern: x) >> shift) : String(x >> shift))
    case .float(let small):
      let text = small ? String(RT.float32Codec.read(v)) : String(RT.floatCodec.read(v))
      return Double(text)?.isFinite == true ? .number(text) : .string(text)
    case .refined(let d, _, _): return d.json(v)
    case .sequence(let d, let list): return .array(Self.elements(v, list).map(d.json))
    case .option(let d): return .object(RT.tag(v) == 0 ? [:] : ["value": d.json(v.obj!.fields[0])])
    case .pair(let a, let b):
      return .object(["fst": a.json(v.obj!.fields[0]), "snd": b.json(v.obj!.fields[1])])
    case .except(let e, let a):
      let err = RT.tag(v) == 0
      return .object([err ? "error" : "value": (err ? e : a).json(v.obj!.fields[0])])
    case .named(_, let kind, let variants):
      let cases = variants()
      let variant = cases[cases.count == 1 ? 0 : Int(RT.tag(v))]
      let tag = Json.string(variant.name)
      if kind == "enum" { return tag }
      var fields = [String: Json]()
      for (f, x) in zip(variant.fields, variant.unpack(v)) { fields[f.key] = f.shape.json(x) }
      return kind == "record" ? .object(fields) : .object(["ctor": tag, "fields": .object(fields)])
    }
  }
  func decode(_ j: Json, _ path: String) throws -> LeanVal {
    let invalid = ValidationError(path, "invalid value or out of range")
    switch (self, j) {
    case (.unit, .null): return LeanVal()
    case (.bool, .bool(let b)): return RT.boolCodec.box(b)
    case (.char, .string(let s)):
      guard s.unicodeScalars.count == 1 else { throw invalid }
      return RT.charCodec.box(s.unicodeScalars.first!)
    case (.string, .string(let s)): return RT.string(s)
    case (.bytes, .string(let s)): return RT.bytesCodec.box(try LeanBytes(base64: s, path: path))
    case (.integer(_, _, let signed), .number(let s)):
      guard let n = LeanInt(s), signed || !n.negative else { throw invalid }
      return signed ? n.value : n.magnitude.value
    case (.fixed(let lo, let hi, let bits, let signed), .number(let s)):
      guard let n = LeanInt(s), n >= LeanInt(lo)!, n <= LeanInt(hi)! else { throw invalid }
      let raw = signed ? UInt64(bitPattern: Int64(s)!) : UInt64(s == "-0" ? "0" : s)!
      return LeanVal(raw & (UInt64.max >> (64 - bits)))
    case (.float(let small), .number(let s)):
      guard let n = Double(s), n.isFinite else { throw invalid }
      if small {
        guard let f = Float(s), f.isFinite else { throw invalid }
        return RT.float32Codec.box(f)
      }
      return RT.floatCodec.box(n)
    case (.refined(let d, _, _), _): return try d.decode(j, path)
    case (.sequence(let d, let list), .array(let xs)):
      let values = try xs.enumerated().map { try d.decode($1, path + "[\($0)]") }
      return list
        ? values.reversed().reduce(LeanVal()) { RT.ctor(1, [$1, $0]) } : RT.ctor(0, values)
    case (.option(let d), .object(let o)):
      if o.isEmpty { return LeanVal() }
      let fields = try j.fields(["value"], path)
      return RT.ctor(1, [try d.decode(fields["value"]!, path + ".value")])
    case (.pair(let a, let b), _):
      let o = try j.fields(["fst", "snd"], path)
      return RT.ctor(
        0, [try a.decode(o["fst"]!, path + ".fst"), try b.decode(o["snd"]!, path + ".snd")])
    case (.except(let e, let a), .object(let o)):
      let err = o["error"] != nil
      let k = err ? "error" : "value"
      let fields = try j.fields([k], path)
      return RT.ctor(err ? 0 : 1, [try (err ? e : a).decode(fields[k]!, path + "." + k)])
    case (.named(_, let kind, let variants), _):
      var input = j, p = path, tag = j
      if kind == "sum" {
        let o = try j.fields(["ctor", "fields"], path)
        tag = o["ctor"]!; input = o["fields"]!; p += ".fields"
      }
      let vs = variants()
      var variant = vs[0]
      if kind != "record" {
        guard case .string(let name) = tag, let found = vs.first(where: { $0.name == name }) else {
          throw ValidationError(kind == "sum" ? path + ".ctor" : path, "unknown constructor")
        }
        variant = found
      }
      if kind == "enum" { return LeanVal(variant.tag) }
      let o = try input.fields(variant.fields.map(\.key), p)
      return variant.pack(
        try variant.fields.map { try $0.shape.decode(o[$0.key]!, p + "." + $0.key) })
    default: throw invalid
    }
  }
}
