// Keep the low word inline. A nonempty limb array is canonical and includes
// the low word, so truncating machine conversions never need a division.
public struct LeanNat: Hashable, Comparable, Sendable, CustomStringConvertible {
  let low: UInt64
  private let limbs: [UInt32]
  public init(_ n: UInt64) {
    low = n
    limbs = []
  }
  private init(words: [UInt32]) {
    var w = words
    while w.last == 0 { w.removeLast() }
    low = UInt64(w.first ?? 0) | (w.count > 1 ? UInt64(w[1]) << 32 : 0)
    limbs = w.count > 2 ? w : []
  }
  private var words: [UInt32] {
    if !limbs.isEmpty { return limbs }
    return [UInt32(truncatingIfNeeded: low), UInt32(low >> 32)]
  }
  public static func < (x: Self, y: Self) -> Bool {
    if x.limbs.count != y.limbs.count { return x.limbs.count < y.limbs.count }
    if x.limbs.isEmpty { return x.low < y.low }
    return x.limbs.reversed().lexicographicallyPrecedes(y.limbs.reversed())
  }
  static func + (x: Self, y: Self) -> Self {
    let (n, overflow) = x.low.addingReportingOverflow(y.low)
    if !overflow && x.limbs.isEmpty && y.limbs.isEmpty { return Self(n) }
    let a = x.words
    let b = y.words
    var w: [UInt32] = []
    var carry: UInt64 = 0
    for i in 0..<max(a.count, b.count) {
      carry += UInt64(i < a.count ? a[i] : 0) + UInt64(i < b.count ? b[i] : 0)
      w.append(UInt32(truncatingIfNeeded: carry))
      carry >>= 32
    }
    w.append(UInt32(carry))
    return Self(words: w)
  }
  static func - (x: Self, y: Self) -> Self {
    if x < y { return Self(0) }
    if x.limbs.isEmpty { return Self(x.low - y.low) }
    var w = x.words
    let b = y.words
    var borrow: UInt64 = 0
    for i in w.indices {
      let d = UInt64(w[i]) &- UInt64(i < b.count ? b[i] : 0) &- borrow
      w[i] = UInt32(truncatingIfNeeded: d)
      borrow = d >> 63
    }
    return Self(words: w)
  }
  static func * (x: Self, y: Self) -> Self {
    let (n, overflow) = x.low.multipliedReportingOverflow(by: y.low)
    if !overflow && x.limbs.isEmpty && y.limbs.isEmpty { return Self(n) }
    let a = x.words
    let b = y.words
    var w = [UInt32](repeating: 0, count: a.count + b.count)
    for i in a.indices {
      var carry: UInt64 = 0
      for j in b.indices {
        carry += UInt64(a[i]) * UInt64(b[j]) + UInt64(w[i + j])
        w[i + j] = UInt32(truncatingIfNeeded: carry)
        carry >>= 32
      }
      w[i + b.count] = UInt32(carry)
    }
    return Self(words: w)
  }
  func divMod(_ y: Self) -> (Self, Self) {
    if y == Self(0) || self < y { return (Self(0), self) }
    if limbs.isEmpty { return (Self(low / y.low), Self(low % y.low)) }
    var q = limbs
    var r = Self(0)
    for i in limbs.indices.reversed() {
      q[i] = 0
      for bit in (0..<32).reversed() {
        r = r + r + Self(UInt64((limbs[i] >> bit) & 1))
        if r >= y {
          r = r - y
          q[i] |= 1 << bit
        }
      }
    }
    return (Self(words: q), r)
  }
  public var description: String {
    if limbs.isEmpty { return String(low) }
    // Divide limbs by 10^9 per pass, avoiding a recursive call per digit.
    var words = limbs
    var chunks = [String]()
    while !words.isEmpty {
      var remainder: UInt64 = 0
      for i in words.indices.reversed() {
        let n = remainder << 32 | UInt64(words[i])
        words[i] = UInt32(n / 1_000_000_000)
        remainder = n % 1_000_000_000
      }
      while words.last == 0 { words.removeLast() }
      let digits = String(remainder)
      chunks.append(
        words.isEmpty ? digits : String(repeating: "0", count: 9 - digits.count) + digits)
    }
    return chunks.reversed().joined()
  }
  var value: LeanVal { limbs.isEmpty ? LeanVal(low) : LeanInt(self).boxed }
}

public struct LeanInt: Hashable, Comparable, Sendable, CustomStringConvertible {
  let magnitude: LeanNat
  let negative: Bool
  public init(_ n: LeanNat, _ sign: Bool = false) {
    magnitude = n
    negative = sign && n != LeanNat(0)
  }
  static prefix func - (x: Self) -> Self { Self(x.magnitude, !x.negative) }
  public static func < (x: Self, y: Self) -> Bool {
    if x.negative != y.negative { return x.negative }
    return x.negative ? x.magnitude > y.magnitude : x.magnitude < y.magnitude
  }
  static func + (x: Self, y: Self) -> Self {
    let a = x.magnitude
    let b = y.magnitude
    if x.negative == y.negative { return Self(a + b, x.negative) }
    return a < b ? Self(b - a, y.negative) : Self(a - b, x.negative)
  }
  static func * (x: Self, y: Self) -> Self {
    Self(x.magnitude * y.magnitude, x.negative != y.negative)
  }
  func divMod(_ y: Self, euclidean: Bool) -> (Self, Self) {
    let (q, r) = magnitude.divMod(y.magnitude)
    if euclidean && negative && r != LeanNat(0) && y.magnitude != LeanNat(0) {
      return (Self(q + LeanNat(1), !y.negative), Self(y.magnitude - r))
    }
    return (Self(q, negative != y.negative), Self(r, negative))
  }
  public var description: String { (negative ? "-" : "") + magnitude.description }
  var boxed: LeanVal {
    let o = LeanObj()
    o.integer = self
    return LeanVal(o)
  }
  var value: LeanVal {
    let n = magnitude.low
    if magnitude == LeanNat(n) && n <= UInt64(Int64.max) + (negative ? 1 : 0) {
      return LeanVal(negative ? 0 &- n : n)
    }
    return boxed
  }
}

extension LeanVal {
  var nat: LeanNat { obj?.integer?.magnitude ?? LeanNat(scalar) }
  var int: LeanInt {
    let i = Int64(bitPattern: scalar)
    return obj?.integer ?? LeanInt(LeanNat(i.magnitude), i < 0)
  }
  public var natural: String { nat.description }
  public var signed: String { int.description }
}

extension RT {
  public static func nat(_ digits: String) -> LeanVal {
    digits.utf8.reduce(LeanNat(0)) { $0 * LeanNat(10) + LeanNat(UInt64($1 - 48)) }.value
  }
  public static func integer(_ digits: String) -> LeanVal {
    LeanInt(nat(String(digits.drop(while: { $0 == "-" }))).nat, digits.first == "-").value
  }
}
