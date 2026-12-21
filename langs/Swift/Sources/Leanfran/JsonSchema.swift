extension LeanJsonValue {
  public static func jsonSchema(target: String = "draft-2020-12") throws -> String {
    try Schema(target).render(_codec.shape)
  }
}

private final class Schema {
  typealias Object = [String: Json]
  let key: String
  let dialect: String?
  var openAPI: Bool { dialect == nil }
  var active = Set<String>()
  var definitions = Object()
  init(_ target: String) throws {
    key = target == "draft-2020-12" ? "$defs" : "definitions"
    switch target {
    case "draft-2020-12": dialect = "https://json-schema.org/draft/2020-12/schema"
    case "draft-07": dialect = "http://json-schema.org/draft-07/schema#"
    case "openapi-3.0": dialect = nil
    default: throw ValidationError("$", "unknown schema target " + target)
    }
  }
  func render(_ shape: LeanShape) -> String {
    var root = describe(shape)
    if root["$ref"] != nil && key == "definitions" { root = ["allOf": .array([.object(root)])] }
    if let dialect { root["$schema"] = .string(dialect) }
    if !definitions.isEmpty { root[key] = .object(definitions) }
    return Json.object(root).render
  }
  func object(_ fields: Object) -> Object {
    var o: Object = [
      "type": .string("object"), "properties": .object(fields),
      "additionalProperties": .bool(false),
    ]
    if !fields.isEmpty { o["required"] = .array(fields.keys.sorted().map(Json.string)) }
    return o
  }
  func bounded(_ base: Object, _ limits: [(String, String)]) -> Object {
    var o = base
    for (name, value) in limits {
      let exclusive = name.hasPrefix("exclusive")
      let k = openAPI && exclusive ? name.dropFirst(9).lowercased() : name
      let flag = "exclusive" + k.prefix(1).uppercased() + k.dropFirst()
      if case .number(let old) = o[k] {
        let a = LeanInt(old)!, b = LeanInt(value)!
        if k.lowercased().contains("max") ? a < b : a > b { continue }
        if old != value && openAPI { o[flag] = nil }
      }
      o[k] = .number(value)
      if openAPI && exclusive { o[flag] = .bool(true) }
    }
    return o
  }
  func integer(_ lo: String?, _ hi: String?) -> Object {
    var o: Object = ["type": .string("integer")]
    o["minimum"] = lo.map(Json.number)
    o["maximum"] = hi.map(Json.number)
    return o
  }
  func describe(_ shape: LeanShape) -> Object {
    switch shape {
    case .bool: return ["type": .string("boolean")]
    case .string: return ["type": .string("string")]
    case .char:
      return ["type": .string("string"), "minLength": .number("1"), "maxLength": .number("1")]
    case .unit:
      return openAPI
        ? ["type": .string("string"), "nullable": .bool(true), "enum": .array([.null])]
        : ["type": .string("null")]
    case .bytes:
      let pattern =
        #"^(?:[A-Za-z0-9+/]{4})*(?:[A-Za-z0-9+/][AQgw]==|[A-Za-z0-9+/]{2}[AEIMQUYcgkosw048]=)?(?![\s\S])"#
      return [
        "type": .string("string"), "pattern": .string(pattern),
        openAPI ? "format" : "contentEncoding": .string(openAPI ? "byte" : "base64"),
      ]
    case .fixed(let lo, let hi, _, _): return integer(lo, hi)
    case .integer(let lo, let hi, _): return integer(lo, hi)
    case .float(let small):
      let max = small ? "3.4028234663852886e38" : String(Double.greatestFiniteMagnitude)
      return ["type": .string("number"), "minimum": .number("-" + max), "maximum": .number(max)]
    case .refined(let d, _, let limits): return bounded(describe(d), limits)
    case .sequence(let d, _): return ["type": .string("array"), "items": .object(describe(d))]
    case .pair(let a, let b):
      return object(["fst": .object(describe(a)), "snd": .object(describe(b))])
    case .option(let d):
      return [
        "oneOf": .array([.object(object([:])), .object(object(["value": .object(describe(d))]))])
      ]
    case .except(let e, let a):
      return [
        "oneOf": .array([
          .object(object(["error": .object(describe(e))])),
          .object(object(["value": .object(describe(a))])),
        ])
      ]
    case .named(let name, let kind, let variants):
      let ref: Object = ["$ref": .string("#/" + key + "/" + name)]
      if !active.insert(name).inserted || definitions[name] != nil {
        if definitions[name] == nil { definitions[name] = .object([:]) }
        return ref
      }
      defer { active.remove(name) }
      let choices: [Object] = variants().map { v in
        let tag: Object = ["type": .string("string"), "enum": .array([.string(v.name)])]
        if kind == "enum" { return tag }
        var fields = Object()
        for f in v.fields { fields[f.key] = .object(bounded(describe(f.shape), f.bounds)) }
        return kind == "record"
          ? object(fields) : object(["ctor": .object(tag), "fields": .object(object(fields))])
      }
      let schema = choices.count == 1 ? choices[0] : ["oneOf": .array(choices.map(Json.object))]
      if definitions[name] != nil { definitions[name] = .object(schema); return ref }
      return schema
    }
  }
}
