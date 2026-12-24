import Foundation
@_spi(Embed) import Leanfran

func identifier(_ s: String) -> Bool {
  s.range(of: "^[A-Za-z_][A-Za-z0-9_]*$", options: .regularExpression) != nil
}

struct Parameter {
  let name: String
  let type: String
}

struct Contract {
  var spec: String?
  var pre: String?
  var posts = [(String, String)]()
  var labels: [String] { (spec == nil ? [] : ["refines"]) + posts.map(\.0) }
  var refs: [String] { [spec, pre].compactMap { $0 } + posts.map(\.1) }
  var invalid = false

  init(_ words: [String]) {
    for w in words {
      let p = w.components(separatedBy: "=")
      guard p.count == 2 else { invalid = true; continue }
      switch p[0] {
      case "refines" where spec == nil: spec = p[1]
      case "requires" where pre == nil: pre = p[1]
      case "ensures":
        let pair = p[1].components(separatedBy: ":")
        guard pair.count == 2, pair[0].first?.isLowercase == true, identifier(pair[0]),
          !labels.contains(pair[0]), pair[0] != "refines"
        else { invalid = true; continue }
        posts.append((pair[0], pair[1]))
      default: invalid = true
      }
    }
    if labels.isEmpty
      || refs.contains(where: {
        let parts = $0.components(separatedBy: ".");
        return parts.count < 2 || !parts.allSatisfy(identifier)
      })
    {
      invalid = true
    }
  }
}

struct Function {
  var id: String
  var owner: String
  var file: String
  var line: Int
  var column: Int
  var source: [String]
  var params: [Parameter]
  var result: String
  var body: [String]
  var contract: Contract?
  var prefix: String {
    guard let slash = file.lastIndex(of: "/") else { return "" }
    return String(file[...slash])
  }
  var origin: Object { ["file": file, "line": line, "column": column] }
  func resolve(_ name: String, _ functions: [String: Function]) -> String {
    let local = owner + name
    return functions[local] == nil ? name : local
  }
  func dependencies(_ functions: [String: Function]) -> [String] {
    var found = Set<String>()
    for i in body.indices where body[i] == "(" && i > 0 {
      let name = i >= 3 && body[i - 2] == "." ? body[i - 3] + "." + body[i - 1] : body[i - 1]
      let target = resolve(name, functions)
      if functions[target] != nil { found.insert(target) }
    }
    return found.sorted()
  }
}

struct Models {
  var functions = [String: Function]()
  var duplicates = Set<String>()
  var roots: [String] { functions.keys.filter { functions[$0]?.contract != nil }.sorted() }
  mutating func read(_ tokens: [SourceToken], file: String) throws {
    var stack = [String](), comments = [String]()
    var i = 0
    func at(_ j: Int) -> String { tokens.indices.contains(j) ? tokens[j].text : "" }
    func error(_ t: SourceToken) -> SourceError {
      SourceError("\(file):\(t.line):\(t.column): error: invalid Swift model declaration")
    }
    while i < tokens.count {
      let t = tokens[i], s = t.text
      i += 1
      if s.hasPrefix("//") || s.hasPrefix("/*") {
        comments += s.dropFirst(2).split(whereSeparator: {
          $0.isWhitespace || $0 == "*" || $0 == "/"
        }).map(String.init)
        continue
      }
      let words = comments
      comments = []
      if s == "{" { stack.append(""); continue }
      if s == "}" { if !stack.isEmpty { stack.removeLast() }; continue }
      if ["enum", "struct"].contains(s), identifier(at(i)), at(i + 1) == "{" || at(i + 1) == ":" {
        stack.append(at(i) + ".")
        while i < tokens.count && at(i) != "{" { i += 1 }
        i += 1; continue
      }
      let marker = words.firstIndex(of: "leanfran:model")
      let owner = stack.joined()
      var j = i - 1
      let start = j
      if ["private", "public", "fileprivate", "internal"].contains(at(j)) { j += 1 }
      let isStatic = at(j) == "static"
      if isStatic { j += 1 }
      let candidate = at(j) == "func" && !stack.contains("") && (owner.isEmpty != isStatic)
      if marker != nil && (!candidate || s != "public") { throw error(t) }
      guard candidate, identifier(at(j + 1)), at(j + 2) == "(" else { continue }
      let id = owner + at(j + 1)
      j += 3
      var params = [Parameter](), valid = true
      while j < tokens.count && at(j) != ")" {
        if at(j + 1) != ":" { j += 1 }
        let name = at(j)
        if !identifier(name) || at(j + 1) != ":" { valid = false; break }
        j += 2
        let begin = j
        while j < tokens.count && ![",", ")", "{"].contains(at(j)) { j += 1 }
        params.append(Parameter(name: name, type: tokens[begin..<j].map(\.text).joined()))
        if at(j) == "," { j += 1 }
      }
      guard valid, at(j) == ")", at(j + 1) == "->" else {
        if marker != nil { throw error(t) }; continue
      }
      j += 2
      let begin = j
      while j < tokens.count && at(j) != "{" { j += 1 }
      let result = tokens[begin..<j].map(\.text).joined()
      let open = j
      j += 1
      var depth = 1
      while j < tokens.count && depth > 0 {
        if at(j) == "{" { depth += 1 }
        if at(j) == "}" { depth -= 1 }
        j += 1
      }
      guard depth == 0 else { throw error(t) }
      let f = Function(
        id: id, owner: owner, file: file, line: t.line, column: t.column,
        source: words + tokens[start..<j].map(\.text), params: params, result: result,
        body: tokens[(open + 1)..<(j - 1)].map(\.text).filter {
          !$0.hasPrefix("//") && !$0.hasPrefix("/*")
        },
        contract: marker.map {
          Contract(Array(words.dropFirst($0 + 1)).filter { $0 != "leanfran:model" })
        })
      if let old = functions[id] {
        if f.contract != nil || old.contract != nil { throw error(t) }
        duplicates.insert(id)
      }
      functions[id] = f
      i = j
    }
  }

  func reachable(_ id: String) -> [String] {
    var seen = Set<String>(), order = [String]()
    func visit(_ name: String) {
      guard seen.insert(name).inserted, let f = functions[name] else { return }
      for next in f.dependencies(functions) { visit(next) }
      order.append(name)
    }
    visit(id)
    return order
  }

  func rows(_ blocks: [Object]) throws -> [Object] {
    try roots.map { id in
      let f = functions[id]!, c = f.contract!
      var inputs = [["translator", translatorVersion]]
      inputs += reachable(id).map { [$0] + functions[$0]!.source }
      var seen = Set<String>()
      func include(_ name: String) {
        guard seen.insert(name).inserted,
          let b = blocks.first(where: { $0["name"] as? String == name })
        else { return }
        inputs.append([name, b["hash"] as! String])
        for use in b["uses"] as? [String] ?? [] { include(use) }
      }
      for dep in reachable(id) {
        guard let helper = functions[dep], let contract = helper.contract else { continue }
        for ref in contract.refs { include(helper.prefix + ref.components(separatedBy: ".")[0]) }
      }
      let hash = sha256(String(decoding: try JSONEncoder().encode(inputs), as: UTF8.self))
      return [
        "id": id, "origin": f.origin, "labels": c.invalid ? ["model"] : c.labels, "hash": hash,
        "data": ["dir": f.prefix, "test": f.testSource()],
      ]
    }
  }
}

extension Function {
  func testSource() -> String {
    guard let c = contract, !c.invalid, (try? leanType(result)) != nil,
      params.allSatisfy({ (try? leanType($0.type)) != nil })
    else { return "" }
    func call(_ ref: String, _ output: Bool = false) -> String {
      let parts = ref.components(separatedBy: ".")
      let block = parts[0].split(separator: "_").map { $0.prefix(1).uppercased() + $0.dropFirst() }
        .joined()
      let name = parts.dropFirst().joined()
      var args = params.indices.map { "try ModelTester.argument(xs[\($0)])" }
      if output { args.append("try ModelTester.argument(value)") }
      return "try \(block)._spec_\(name)(\(args.joined(separator:", ")))"
    }
    let args = params.enumerated().map { "xs[\($0.offset)] as! \($0.element.type)" }.joined(
      separator: ", ")
    let inputs = params.map { "ModelInput(\"\($0.name)\", \($0.type).self)" }.joined(
      separator: ", ")
    let pre = c.pre.map { "{ xs in \(call($0)) }" } ?? "nil"
    let spec = c.spec.map { "{ xs in \(call($0)) as Any }" } ?? "nil"
    let posts = c.posts.map { label, pred in
      "Postcondition(\"\(label)\", \"\(specName(pred))\") { xs, value in \(call(pred,true)) }"
    }.joined(separator: ", ")
    return """
          do {
            let host = \(id)
            if !ModelTester.checkModel("\(id)", [\(inputs)], requires: \(pre), spec: \(spec), ensures: [\(posts)], host: { xs in host(\(args)) as Any }) { passed = false }
          }

      """
  }
}
