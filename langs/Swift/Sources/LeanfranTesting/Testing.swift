import Foundation
import Leanfran

#if os(Linux)
  import Glibc
#else
  import Darwin
#endif

public struct Generator {
  var state: UInt64
  mutating func next() -> UInt64 {
    state = state &* 6364136223846793005 &+ 1442695040888963407
    return state
  }
}

public protocol ModelValue {
  static func sample(_ run: Int, _ generator: inout Generator) -> Self
  var smaller: [Self] { get }
}
extension ModelValue {
  public var smaller: [Self] { [] }
}
extension ModelValue where Self: FixedWidthInteger {
  public static func sample(_ run: Int, _ generator: inout Generator) -> Self {
    let edges: [Self] = [
      0, 1, .min, .max, .max - 1, Self(truncatingIfNeeded: 256), Self(truncatingIfNeeded: -1),
    ]
    return run < edges.count ? edges[run] : Self(truncatingIfNeeded: generator.next())
  }
  public var smaller: [Self] {
    if self == 0 { return [] }
    var values: [Self] = [0], delta = self
    while delta != 0 {
      delta /= 2
      if delta != 0 {
        values.append(self - delta)
        if delta.magnitude > 1 {
          values.append(self - delta + (self > 0 ? 1 : Self(truncatingIfNeeded: -1)))
        }
      }
    }
    return values
  }
}
extension Int: ModelValue {}
extension Int8: ModelValue {}
extension Int16: ModelValue {}
extension Int32: ModelValue {}
extension Int64: ModelValue {}
extension UInt: ModelValue {}
extension UInt8: ModelValue {}
extension UInt16: ModelValue {}
extension UInt32: ModelValue {}
extension UInt64: ModelValue {}
extension Bool: ModelValue {
  public static func sample(_ run: Int, _ generator: inout Generator) -> Bool {
    run < 2 ? run == 1 : generator.next() >> 63 == 1
  }
  public var smaller: [Bool] { self ? [false] : [] }
}
extension Double: ModelValue {
  public static func sample(_ run: Int, _ generator: inout Generator) -> Double {
    run < 4 ? [0, 1, -1, 0.5][run] : Double(Int64(bitPattern: generator.next())) / 1024
  }
  public var smaller: [Double] { self == 0 ? [] : [0] }
}
extension Float: ModelValue {
  public static func sample(_ run: Int, _ generator: inout Generator) -> Float {
    Float(Double.sample(run, &generator))
  }
}
extension Unicode.Scalar: ModelValue {
  public static func sample(_ run: Int, _ generator: inout Generator) -> Unicode.Scalar {
    Unicode.Scalar(UInt32(generator.next() % 0x110000)) ?? "a"
  }
}
extension String: ModelValue {
  public static func sample(_ run: Int, _ generator: inout Generator) -> String {
    if run < 4 { return ["", "a", "😀", "e\u{301}"][run] }
    return String(String.UnicodeScalarView([Unicode.Scalar].sample(run, &generator)))
  }
  public var smaller: [String] { isEmpty ? [] : ["", String(dropLast())] }
}
extension Array: ModelValue where Element: ModelValue {
  public static func sample(_ run: Int, _ generator: inout Generator) -> Self {
    let count = run < 2 ? run : Int(generator.next() % 12)
    return (0..<count).map { Element.sample(run + $0, &generator) }
  }
  public var smaller: [Self] { isEmpty ? [] : [[], Array(dropLast())] }
}
extension Optional: ModelValue where Wrapped: ModelValue {
  public static func sample(_ run: Int, _ generator: inout Generator) -> Self {
    run == 0 || generator.next() % 4 == 0 ? nil : Wrapped.sample(run, &generator)
  }
  public var smaller: [Self] { self == nil ? [] : [nil] }
}

public struct ModelInput {
  let name: String
  let sample: (Int, inout Generator) -> Any
  let shrink: (Any) -> [Any]
  public init<T: ModelValue>(_ name: String, _ type: T.Type) {
    self.name = name
    sample = { T.sample($0, &$1) as Any }
    shrink = { ($0 as! T).smaller.map { $0 as Any } }
  }
}
public struct Postcondition {
  let label: String
  let name: String
  let test: ([Any], Any) throws -> Bool
  public init(_ label: String, _ name: String, _ test: @escaping ([Any], Any) throws -> Bool) {
    self.label = label; self.name = name; self.test = test
  }
}
private struct Failure: Codable {
  let label: String
  let reason: String
  let detail: String
  init(_ label: String, _ reason: String, _ detail: String) {
    self.label = label; self.reason = reason; self.detail = detail
  }
  // The forked child must not touch Foundation, so it writes JSON by hand.
  var json: String {
    func quote(_ s: String) -> String {
      var out = "\""
      for c in s.unicodeScalars {
        switch c {
        case "\"": out += "\\\""
        case "\\": out += "\\\\"
        case "\n": out += "\\n"
        case "\r": out += "\\r"
        case "\t": out += "\\t"
        case _ where c.value < 0x20:
          let hex = String(c.value, radix: 16)
          out += "\\u" + String(repeating: "0", count: 4 - hex.count) + hex
        default: out.unicodeScalars.append(c)
        }
      }
      return out + "\""
    }
    return "{\"label\":\(quote(label)),\"reason\":\(quote(reason)),\"detail\":\(quote(detail))}"
  }
}

// Darwin marks fork unavailable in Swift, so look it up at run time there.
private func forkProcess() -> pid_t {
  #if os(Linux)
    return fork()
  #else
    typealias Fork = @convention(c) () -> pid_t
    guard let symbol = dlsym(UnsafeMutableRawPointer(bitPattern: -2), "fork") else { return -1 }
    return unsafeBitCast(symbol, to: Fork.self)()
  #endif
}
private func writeAll(_ fd: Int32, _ text: String) {
  let bytes = Array(text.utf8)
  var offset = 0
  while offset < bytes.count {
    let n = bytes.withUnsafeBytes { write(fd, $0.baseAddress! + offset, bytes.count - offset) }
    if n > 0 {
      offset += n
    } else if n < 0 && errno != EINTR {
      return
    }
  }
}
private func readAll(_ fd: Int32) -> [UInt8] {
  var output = [UInt8](), buffer = [UInt8](repeating: 0, count: 4096)
  while true {
    let n = buffer.withUnsafeMutableBytes { read(fd, $0.baseAddress, 4096) }
    if n > 0 {
      output += buffer[..<n]
    } else if n == 0 || errno != EINTR {
      return output
    }
  }
}

extension LeanModelValue {
  fileprivate static func convert(_ value: Any) throws -> Any {
    guard let x = value as? Native else { throw ValidationError("$", "incompatible argument") }
    return modelValue(x) as Any
  }
}

public enum ModelTester {
  public static func argument<T>(_ value: Any) throws -> T {
    if let x = value as? T { return x }
    if let type = T.self as? any LeanModelValue.Type,
      let x = try type.convert(value) as? T
    {
      return x
    }
    throw ValidationError("$", "incompatible argument")
  }

  // A Swift precondition failure terminates its process. Write the current stage
  // before entering user code, so a trap still has the correct label and expected value.
  private static func isolated(_ test: ((Failure) -> Void) throws -> Failure?) -> Failure? {
    var fds: [Int32] = [0, 0]
    guard pipe(&fds) == 0 else { return Failure("model", "pipe failed", "error: \(errno)") }
    let reader = fds[0], writer = fds[1]
    let pid = forkProcess()
    if pid < 0 {
      _ = close(reader); _ = close(writer)
      return Failure("model", "fork failed", "error: \(errno)")
    }
    // On macOS a forked child may abort in Objective-C runtime initialization,
    // so it only uses the standard library and POSIX calls before _exit.
    if pid == 0 {
      _ = close(reader)
      _ = dup2(writer, STDERR_FILENO)
      func stage(_ failure: Failure) { writeAll(writer, failure.json + "\n") }
      do {
        if let failure = try test(stage) { stage(failure); _exit(2) }
        _exit(0)
      } catch {
        writeAll(writer, "Fatal error: \(error)\n"); _exit(1)
      }
    }
    _ = close(writer)
    let output = String(decoding: readAll(reader), as: UTF8.self)
    _ = close(reader)
    var status: Int32 = 0
    while waitpid(pid, &status, 0) < 0 && errno == EINTR {}
    if status == 0 { return nil }
    let lines = output.components(separatedBy: "\n")
    guard
      let last = lines.compactMap({ try? JSONDecoder().decode(Failure.self, from: Data($0.utf8)) })
        .last
    else { return Failure("model", "process failed", "error: \(status)") }
    if status == 512 { return last }
    let reason =
      (lines.first { $0.contains("Fatal error: ") }?.components(separatedBy: "Fatal error: ").last
      ?? "trap").replacingOccurrences(
        of: "^panic: PANIC at .*?:[0-9]+:[0-9]+: ", with: "panic: ", options: .regularExpression)
    return Failure(last.label, last.reason, last.detail + reason)
  }

  public static func checkModel(
    _ id: String, _ inputs: [ModelInput], requires: (([Any]) throws -> Bool)? = nil,
    spec: (([Any]) throws -> Any)? = nil, ensures: [Postcondition] = [], host: ([Any]) throws -> Any
  ) -> Bool {
    let env = ProcessInfo.processInfo.environment
    let seed = UInt64(env["LEANFRAN_SEED"] ?? "") ?? 1
    let runs = Int(env["LEANFRAN_RUNS"] ?? "") ?? 200
    guard runs > 0, runs < Int.max / 100 else { return false }
    var generator = Generator(state: seed)
    func evaluate(_ xs: [Any]) -> Failure? {
      isolated { stage in
        if let requires {
          stage(Failure("requires", "the spec failed", "error: "))
          if try !requires(xs) { return Failure("requires", "discard", "") }
        }
        var expected: String?
        if let spec {
          stage(Failure("refines", "the spec failed", "error: "))
          expected = String(reflecting: try spec(xs))
        }
        let prefix = expected.map { "expected: \($0), got: " } ?? ""
        stage(
          Failure(
            expected == nil ? ensures.first?.label ?? "model" : "refines", "mismatch",
            prefix + "failed: "))
        let actual = try host(xs)
        if let expected, expected != String(reflecting: actual) {
          return Failure("refines", "mismatch", prefix + String(reflecting: actual))
        }
        for p in ensures {
          stage(Failure(p.label, "the spec failed", "error: "))
          if try !p.test(xs, actual) {
            return Failure(p.label, p.name + " does not hold", "got: \(actual)")
          }
        }
        return nil
      }
    }
    var run = 0
    for attempt in 0..<(100 * runs) {
      var xs = inputs.enumerated().map { $0.element.sample(attempt + $0.offset, &generator) }
      guard var failure = evaluate(xs) else { run += 1; if run == runs { return true }; continue }
      if failure.reason == "discard" { continue }
      for i in inputs.indices {
        while true {
          var changed = false
          for x in inputs[i].shrink(xs[i]) {
            var candidate = xs; candidate[i] = x
            if let next = evaluate(candidate), next.label == failure.label,
              next.reason == failure.reason
            {
              failure = next; xs = candidate; changed = true; break
            }
          }
          if !changed { break }
        }
      }
      let values = inputs.indices.map { "\(inputs[$0].name)=\(xs[$0])" }.joined(separator: ", ")
      print(
        "\(id) [\(failure.label)]: \(failure.reason) (seed \(seed), run \(run))\n  input: \(values)\n  \(failure.detail)"
      )
      return false
    }
    print("\(id) [requires]: too many discarded inputs (seed \(seed), run \(run))")
    return false
  }
}
