import Foundation

@_spi(Embed) public struct SourceError: Error, CustomStringConvertible {
  public let description: String
  public init(_ message: String) { description = message }
}

// Shared with the runtime so checking a block never evaluates its enclosing Swift file.
@_spi(Embed) public struct LiteralBlock {
  public let name: String
  public let uses: [String]
  public let text: String
  public let map: [[Int]]
  public var hash: String { contentHash(name, uses, text) }

  public static func read(_ url: URL, file: String) throws -> [Self] {
    let data = try Data(contentsOf: url)
    guard let source = String(data: data, encoding: .utf8) else {
      var bytes = data.makeIterator()
      var decoder = UTF8()
      var line = 1, column = 1
      while case .scalarValue(let c) = decoder.decode(&bytes) {
        if c == "\n" { line += 1; column = 1 } else { column += 1 }
      }
      throw SourceError("\(file):\(line):\(column): error: invalid UTF-8")
    }
    let normalized = source.replacingOccurrences(of: "\r\n", with: "\n").replacingOccurrences(
      of: "\r", with: "\n")
    return try Lexer(file: file, chars: Array(normalized.unicodeScalars)).scan()
  }
}

private final class Lexer {
  typealias Scalar = Unicode.Scalar
  let file: String
  let chars: [Scalar]
  var i = 0
  var line = 1
  var column = 1
  init(file: String, chars: [Scalar]) { self.file = file; self.chars = chars }
  var current: Scalar? { i < chars.count ? chars[i] : nil }
  func error(_ message: String) -> SourceError {
    SourceError("\(file):\(line):\(column): error: \(message)")
  }
  func advance() {
    if current == "\n" { line += 1; column = 1 } else { column += 1 }
    i += 1
  }
  func take(_ s: String) -> Bool {
    guard chars[i...].starts(with: s.unicodeScalars) else { return false }
    for _ in s.unicodeScalars { advance() }
    return true
  }
  func trivia() throws {
    while let c = current {
      if c.properties.isWhitespace {
        advance()
      } else if take("//") {
        while current != nil && current != "\n" { advance() }
      } else if take("/*") {
        var depth = 1
        while depth > 0 {
          if take("*/") {
            depth -= 1
          } else if take("/*") {
            depth += 1
          } else if current != nil {
            advance()
          } else {
            throw error("unterminated comment")
          }
        }
      } else {
        break
      }
    }
  }
  func expect(_ token: String) throws {
    try trivia()
    guard take(token) else { throw error("expected '\(token)'") }
    try trivia()
  }
  func delimiter() -> String? {
    var j = i
    while j < chars.count && chars[j] == "#" { j += 1 }
    guard j < chars.count && chars[j] == "\"" else { return nil }
    return String(repeating: "#", count: j - i)
  }
  // Skip nested strings and parentheses in unrelated interpolated strings.
  func interpolation() throws {
    var depth = 1
    while depth > 0 {
      try trivia()
      if take(")") {
        depth -= 1
      } else if take("(") {
        depth += 1
      } else if delimiter() != nil {
        _ = try literal(skip: true)
      } else if current != nil {
        advance()
      } else {
        throw error("unterminated interpolation")
      }
    }
  }
  struct Literal {
    var text = ""
    var map: [[Int]] = []
  }
  func literal(skip: Bool = false) throws -> Literal {
    guard let hashes = delimiter() else { throw error("expected a string literal") }
    _ = take(hashes + "\"")
    let multi = take("\"\"")
    let end = (multi ? "\"\"\"" : "\"") + hashes
    if multi && !take("\n") { throw error("expected newline after opening delimiter") }
    // Keep physical rows until the closing delimiter determines the indentation.
    var rows = [[(Scalar, Int, Int)]]()
    var row = [(Scalar, Int, Int)]()
    var indent = [Scalar]()
    var limit = [Int]()
    while true {
      let l = line, col = column
      guard let c = current else { throw error("unterminated string") }
      if take(end) {
        limit = [l, col]
        if multi {
          guard row.allSatisfy({ $0.0 == " " || $0.0 == "\t" }) else {
            throw error("expected closing delimiter on a new line")
          }
          indent = row.map(\.0)
          if !rows.isEmpty && rows[rows.count - 1].last?.0 == "\n" {
            rows[rows.count - 1].removeLast()
          }
        } else {
          rows.append(row)
        }
        break
      }
      if take("\\" + hashes) {
        guard let e = current else { throw error("incomplete escape") }
        advance()
        if e == "(" {
          guard skip else {
            throw SourceError("\(file):\(l):\(col): error: interpolation in Lean block")
          }
          try interpolation()
          continue
        }
        if multi && (e == "\n" || e == " " || e == "\t") {
          if e != "\n" {
            while current == " " || current == "\t" { advance() }
            guard take("\n") else { throw error("invalid continuation") }
          }
          rows.append(row); row = []
          continue
        }
        let escapes: [Scalar: Scalar] = [
          "n": "\n", "t": "\t", "r": "\r", "0": "\0", "\"": "\"", "'": "'", "\\": "\\",
        ]
        if e == "u" && take("{") {
          var digits = ""
          while let digit = current, digit.isASCII && digit.properties.isHexDigit {
            digits.unicodeScalars.append(digit); advance()
          }
          guard digits.count <= 8, let value = UInt32(digits, radix: 16),
            let scalar = Scalar(value), take("}")
          else { throw error("invalid Unicode escape") }
          row.append((scalar, l, col))
        } else if let scalar = escapes[e] {
          row.append((scalar, l, col))
        } else {
          throw error("invalid escape")
        }
      } else {
        advance()
        row.append((c, l, col))
        if c == "\n" {
          guard multi else { throw error("unterminated string") }
          rows.append(row); row = []
        }
      }
    }
    var result = Literal()
    if skip { return result }
    var offset = 0
    for row in rows {
      let prefix = row.prefix(indent.count).map(\.0)
      let blank = row.allSatisfy { $0.0 == " " || $0.0 == "\t" || $0.0 == "\n" }
      guard prefix == indent || blank else {
        throw SourceError("\(file):\(row[0].1):1: error: invalid multiline indentation")
      }
      let drop = prefix == indent ? indent.count : row.prefix { $0.0 != "\n" }.count
      for (c, l, col) in row.dropFirst(drop) {
        result.map.append([offset, l, col])
        result.text.unicodeScalars.append(c)
        offset += utf8Bytes(c.value).count
      }
    }
    result.map.append([offset] + limit)
    return result
  }
  func scan() throws -> [LiteralBlock] {
    var blocks = [LiteralBlock]()
    while current != nil {
      try trivia()
      guard let c = current else { break }
      if delimiter() != nil { _ = try literal(skip: true); continue }
      if c == "_" || c.properties.isIDContinue {
        let start = i
        repeat { advance() } while current?.properties.isIDContinue == true || current == "_"
        guard chars[start..<i].elementsEqual("Leanfran".unicodeScalars) else { continue }
      } else {
        advance(); continue
      }
      try trivia()
      guard take(".") else { continue }
      try trivia()
      guard take("lean") else { continue }
      try trivia()
      guard current == "(" else { continue }
      try expect("(")
      let name = try literal().text
      guard name.range(of: "^[a-zA-Z][a-zA-Z0-9_]*$", options: .regularExpression) != nil else {
        throw error("invalid block name")
      }
      try expect(",")
      var uses = [String]()
      if take("uses") {
        try expect(":"); try expect("[")
        while current != "]" {
          uses.append(try literal().text)
          try trivia()
          if !take(",") { break }
          try trivia()
        }
        try expect("]"); try expect(",")
      }
      let source = try literal()
      try expect(")")
      blocks.append(LiteralBlock(name: name, uses: uses, text: source.text, map: source.map))
    }
    return blocks
  }
}

@_spi(Embed) public struct SourceToken {
  public let text: String
  public let line: Int
  public let column: Int

  public static func read(_ url: URL, file: String) throws -> [Self] {
    let source = String(decoding: try Data(contentsOf: url), as: UTF8.self).replacingOccurrences(
      of: "\r\n", with: "\n"
    ).replacingOccurrences(of: "\r", with: "\n")
    let lex = Lexer(file: file, chars: Array(source.unicodeScalars))
    var tokens = [Self]()
    let ops = [
      "...", "..<", "->", "&+", "&-", "&*", "<=", ">=", "==", "!=", "&&", "||", "??", "+=", "-=",
      "*=",
    ]
    while let c = lex.current {
      if c.properties.isWhitespace { lex.advance(); continue }
      let start = lex.i, line = lex.line, column = lex.column
      if lex.take("//") {
        while lex.current != nil && lex.current != "\n" { lex.advance() }
      } else if lex.take("/*") {
        var depth = 1
        while depth > 0 {
          if lex.take("/*") {
            depth += 1
          } else if lex.take("*/") {
            depth -= 1
          } else if lex.current != nil {
            lex.advance()
          } else {
            throw lex.error("unterminated comment")
          }
        }
      } else if lex.delimiter() != nil {
        _ = try lex.literal(skip: true)
      } else if c.properties.isIDContinue || c == "_" {
        repeat {
          lex.advance()
        } while lex.current?.properties.isIDContinue == true || lex.current == "_"
      } else if !ops.contains(where: { lex.take($0) }) {
        lex.advance()
      }
      let text = String(String.UnicodeScalarView(lex.chars[start..<lex.i]))
      tokens.append(Self(text: text, line: line, column: column))
    }
    return tokens
  }
}
