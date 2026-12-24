import Foundation
@_spi(Embed) import Leanfran

/// Part of the hash of every model: raise it when the translation of an unchanged function changes.
let translatorVersion = "2"

func leanType(_ t: String) throws -> String {
  if t.hasSuffix("?") { return "(Option \(try leanType(String(t.dropLast()))))" }
  if t.hasPrefix("[") && t.hasSuffix("]") {
    return "(Array \(try leanType(String(t.dropFirst().dropLast()))))"
  }
  switch t {
  case "Int", "Int8", "Int16", "Int32", "Int64", "UInt8", "UInt16", "UInt32", "UInt64", "Bool",
    "String":
    return t
  case "UInt": return "Nat"
  case "Unicode.Scalar": return "Char"
  case "Double": return "Float"
  case "Float": return "Float32"
  default: throw SourceError("unsupported type \(t)")
  }
}

func specName(_ ref: String) -> String {
  ref.split(separator: ".").dropFirst().joined(separator: ".")
}
func model(_ id: String) -> String { "LeanSwiftModel." + id }

// Keep failing expressions inside their branch. Lean's do notation sequences the binds.
final class Parser {
  let f: Function
  let functions: [String: Function]
  var i = 0
  var depth = 0
  var locals: Set<String>
  var mutable = [String]()
  /// The Swift types of the locals whose type is known.
  var types: [String: String]
  /// The Swift type of the last expression, when it is known. `nil` has the type "nil".
  var type: String?
  init(_ f: Function, _ functions: [String: Function]) {
    self.f = f; self.functions = functions; locals = Set(f.params.map(\.name))
    types = Dictionary(f.params.map { ($0.name, $0.type) }, uniquingKeysWith: { a, _ in a })
  }
  static func element(_ t: String?) -> String? {
    guard let t, t.hasPrefix("["), t.hasSuffix("]") else { return nil }
    return String(t.dropFirst().dropLast())
  }
  static func unwrapped(_ t: String?) -> String? {
    guard let t, t.hasSuffix("?") else { return t }
    return String(t.dropLast())
  }
  /// Swift compares strings by canonical equivalence of extended grapheme clusters and Lean by
  /// code points, so a model compares the `unicodeScalars` or `utf8` view.
  func comparable(_ a: String?, _ b: String?) throws {
    if a == "nil" || b == "nil" { return }
    for t in [a, b] {
      if let t, t.contains("String"), !t.hasSuffix("View") {
        throw SourceError(
          "unsupported comparison of \(t): compare the unicodeScalars or utf8 of the strings")
      }
    }
  }
  var token: String { i < f.body.count ? f.body[i] : "" }
  func take(_ s: String) -> Bool { if token != s { return false }; i += 1; return true }
  func require(_ s: String) throws {
    if !take(s) { throw SourceError("expected \(s), found \(token)") }
  }
  func name() throws -> String {
    guard identifier(token) else { throw SourceError("expected identifier") }; defer { i += 1 };
    return token
  }
  static let precedence = [
    "||": 1, "&&": 2, "==": 3, "!=": 3, "<": 3, ">": 3, "<=": 3, ">=": 3, "??": 4, "+": 5, "-": 5,
    "&+": 5, "&-": 5, "*": 6, "/": 6, "%": 6, "&*": 6,
  ]
  static let arithmetic = [
    "+": "Arithmetic.plus", "-": "Arithmetic.minus", "*": "Arithmetic.times",
    "/": "Arithmetic.divide", "%": "rem", "&+": "wadd", "&-": "wsub",
    "&*": "wmul",
  ]
  func binary(_ op: String, _ a: String, _ b: String) -> String {
    if let method = Self.arithmetic[op] {
      if op.hasPrefix("&") { return "(Swift.\(method) \(a) \(b))" }
      return "(← Swift.\(method) \(a) \(b))"
    }
    if op == "&&" { return "(← if \(a) then (do return \(b)) else pure false)" }
    if op == "||" { return "(← if \(a) then pure true else (do return \(b)))" }
    if op == "??" { return "(← match \(a) with | some v => pure v | none => (do return \(b)))" }
    if ["<", ">", "<=", ">="].contains(op) { return "(decide (\(a) \(op) \(b)))" }
    return "(\(a) \(op) \(b))"
  }
  func expression(_ min: Int = 0) throws -> String {
    guard depth < 128 else { throw SourceError("RangeError: expression too deep") }
    depth += 1
    defer { depth -= 1 }
    var a = token
    var t: String? = nil
    defer { type = t }
    if take("(") {
      a = "(\(try expression()))"; try require(")")
      t = type
    } else if take("!") {
      a = "(!\(try expression(7)))"
      t = "Bool"
    } else if take("-") {
      a = "(← Swift.neg \(try expression(7)))"
      t = type
    } else if take("nil") {
      a = "none"
      t = "nil"
    } else if UInt64(a) != nil, i + 2 < f.body.count, f.body[i + 1] == ".",
      UInt64(f.body[i + 2]) != nil
    {
      a += "." + f.body[i + 2]; i += 3
    } else if ["true", "false"].contains(a) || UInt64(a) != nil {
      if UInt64(a) == nil { t = "Bool" }
      i += 1
    } else if a.first == "\"", !a.contains("\\"), !a.contains("\n") {
      t = "String"
      i += 1
    } else {
      var n = try name()
      if locals.contains(n) {
        a = "v_" + n
        t = types[n]
      } else {
        if take(".") { n += "." + (try name()) }
        try require("(")
        let id = f.resolve(n, functions)
        guard functions[id] != nil else { throw SourceError("unsupported call \(id)") }
        var args = [String]()
        if !take(")") {
          repeat {
            if i + 1 < f.body.count && f.body[i + 1] == ":" { i += 2 }
            args.append(try expression())
          } while take(",")
          try require(")")
        }
        a = "(← \(model(id)) \(args.joined(separator:" ")))"
        t = functions[id]?.result
      }
    }
    while true {
      if take("[") {
        a = "(← Swift.get \(a) \(try expression()))"; try require("]")
        t = Self.element(t)
      } else if take("!") {
        a = "(← Swift.present \(a))"
        t = Self.unwrapped(t)
      } else if take(".") {
        let member = try name()
        guard let m = ["count": "count", "unicodeScalars": "scalars", "utf8": "utf8"][member] else {
          throw SourceError("unsupported member \(member)")
        }
        a = "(Swift.\(m) \(a))"
        t =
          [
            "count": "Int", "unicodeScalars": "String.UnicodeScalarView", "utf8": "String.UTF8View",
          ][member]
      } else if let prec = Self.precedence[token], prec >= min {
        let op = token; i += 1
        let rhs = try expression(op == "??" ? prec : prec + 1)
        if prec == 3 { try comparable(t, type) }
        a = binary(op, a, rhs)
        if prec <= 3 {
          t = "Bool"
        } else if op == "??" {
          t = t == "nil" ? type : Self.unwrapped(t)
        } else {
          t = t ?? type
        }
      } else {
        break
      }
    }
    if min == 0 && take("?") {
      let yes = try expression(); try require(":")
      let yesType = type
      a = "(← if \(a) then (do return \(yes)) else (do return \(try expression())))"
      t = yesType == "nil" ? type : yesType
    }
    return a
  }
  func block(_ indent: String) throws -> String {
    try require("{")
    let body = try statements(indent + "  ")
    try require("}")
    return body
  }
  func statements(_ indent: String) throws -> String {
    let old = locals, vars = mutable, known = types
    defer { locals = old; mutable = vars; types = known }
    var lines = [String]()
    while !["", "}", "case", "default"].contains(token) {
      if take(";") { continue }
      var line = ""
      if take("if") {
        line = "if \(try expression()) then\n\(try block(indent))"
        if take("else") { line += "\n\(indent)else\n\(try block(indent))" }
      } else if take("guard") {
        line = "if !\(try expression()) then\n"
        try require("else"); line += try block(indent)
      } else if take("switch") {
        let value = try expression(); try require("{")
        let valueType = type
        var first = true
        while take("case") {
          let pattern = try expression(); try require(":")
          try comparable(valueType, type)
          line +=
            (first ? "" : "\n\(indent)else ") + "if \(value) == \(pattern) then\n"
            + (try statements(indent + "  "))
          first = false
        }
        try require("default"); try require(":")
        line += "\n\(indent)else\n" + (try statements(indent + "  "))
        try require("}")
      } else if take("for") {
        let n = try name(); try require("in")
        var seq = try expression()
        var item = Self.element(type)
        if take("..<") { seq = "(← Swift.range \(seq) \(try expression()))"; item = "Int" }
        locals.insert(n); types[n] = item
        line = "for v_\(n) in \(seq) do\n\(try block(indent))"
        locals.remove(n)
      } else if take("while") {
        let condition = try expression()
        guard mutable.count == 1, let n = mutable.first else {
          throw SourceError("while requires one state variable")
        }
        let inner = try block(indent + "  ")
        line =
          "v_\(n) ← Swift.loop (fun state => do\n\(indent)  let mut v_\(n) := state\n\(indent)  if \(condition) then\n\(inner)\n\(indent)    return .inl v_\(n)\n\(indent)  return .inr v_\(n)) 10000 v_\(n)"
      } else if token == "let" || token == "var" {
        let mut = token == "var"; i += 1
        let n = try name()
        let declared = take(":") ? try name() : nil
        var ty = try declared.map { " : " + (try leanType($0)) } ?? ""
        try require("=")
        if ty.isEmpty, Int(token) != nil, i + 1 < f.body.count,
          [";", "while", "for", "if", "return"].contains(f.body[i + 1])
        {
          ty = " : Int"
        }
        line = "let \(mut ? "mut " : "")v_\(n)\(ty) := \(try expression())"
        locals.insert(n); if mut { mutable.append(n) }
        types[n] = declared ?? (type == "nil" ? nil : type)
      } else if mutable.contains(token), i + 1 < f.body.count,
        ["=", "+=", "-=", "*="].contains(f.body[i + 1])
      {
        let lhs = "v_" + token; i += 1; let op = token; i += 1
        let rhs = try expression()
        line = lhs + " := " + (op == "=" ? rhs : binary(String(op.prefix(1)), lhs, rhs))
      } else {
        let explicit = take("return")
        line = "return " + (try expression())
        if !explicit && !["", "}"].contains(token) { throw SourceError("unsupported statement") }
      }
      lines.append(indent + line)
    }
    return lines.joined(separator: "\n")
  }
  func definition() throws -> String {
    guard f.contract?.invalid != true else { throw SourceError("invalid contract") }
    guard f.body.count < 4000 else { throw SourceError("RangeError: expression too deep") }
    let sig = try f.params.map { "(v_\($0.name) : \(try leanType($0.type)))" }.joined(
      separator: " ")
    let args = f.params.map { "v_" + $0.name }.joined(separator: " ")
    let n = model(f.id)
    var text =
      "def \(n) \(sig) : Swift.M \(try leanType(f.result)) := do\n\(try statements("  "))\n\n"
    guard token == "" else { throw SourceError("unexpected \(token)") }
    guard let c = f.contract else { return text }
    var prefix = sig.isEmpty ? "" : "∀ \(sig), "
    if let pre = c.pre { prefix += "(_root_.\(specName(pre)) \(args)) = true → " }
    if let spec = c.spec {
      text +=
        "def \(n).obligation.refines : Prop := \(prefix)(\(n) \(args)) = Except.ok (_root_.\(specName(spec)) \(args))\n\n"
    }
    for (label, pred) in c.posts {
      text +=
        "def \(n).obligation.\(label) : Prop := \(prefix)Swift.Ensures (\(n) \(args)) (_root_.\(specName(pred)) \(args))\n\n"
    }
    return text
  }
}

func translate(root: URL, request: Object) throws -> Object {
  let config = request["config"] as? Object
  var models = Models()
  for file in try sources(root, configPaths(config)) {
    try models.read(SourceToken.read(root.appendingPathComponent(file), file: file), file: file)
  }
  let roots = models.roots, functions = models.functions
  if roots.isEmpty { return ["format": 1, "modules": [], "aggregates": [], "functions": []] }
  var rows = [Object](), users = [String: [String]](), definitions = [String: String](),
    order = [String]()
  for id in roots {
    let f = functions[id]!, c = f.contract!
    let deps = models.reachable(id)
    var row: Object = [
      "id": id, "model": model(id),
      "dependencies": deps.filter { $0 != id && functions[$0]?.contract != nil },
    ]
    do {
      for dep in deps where definitions[dep] == nil {
        let d = functions[dep]!
        do {
          guard !models.duplicates.contains(dep),
            !d.dependencies(functions).contains(where: { definitions[$0] == nil })
          else { throw SourceError("recursive or ambiguous call") }
          definitions[dep] = try Parser(d, functions).definition()
          order.append(dep)
        } catch {
          if dep != id { throw SourceError("calls \(dep), which is unextracted") }
          throw error
        }
      }
      for dep in deps { users[dep, default: []].append(id) }
      if let spec = c.spec, c.pre == nil, !f.params.isEmpty {
        row["csimp"] = [["label": "refines", "spec": specName(spec), "extern": "swift:" + id]]
      }
    } catch {
      var origin = f.origin; origin["message"] = String(describing: error); row["error"] = origin
    }
    rows.append(row)
  }
  let blocks = request["blocks"] as? [String: Object] ?? [:]
  let imports = blocks.values.compactMap { $0["module"] as? String }.sorted().map {
    "import \($0)\n"
  }.joined()
  let parts: [Object] = order.compactMap { n in
    guard let ids = users[n] else { return nil };
    return ["functions": ids, "text": definitions[n]!]
  }
  let mod: Object = [
    "module": "LeanSwiftModel.Project", "path": "LeanSwiftModel/Project.lean",
    "text": "import LeanSwiftLib.Swift\n" + imports + "\n", "functions": roots, "parts": parts,
  ]
  return [
    "format": 1, "modules": [mod],
    "aggregates": [
      [
        "module": "LeanSwiftModels", "path": "LeanSwiftModels.lean",
        "text": "import LeanSwiftModel.Project\n",
      ]
    ], "functions": rows,
  ]
}
