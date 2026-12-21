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
  static func bitwise(_ x: Self, _ y: Self, _ f: (UInt32, UInt32) -> UInt32) -> Self {
    let a = x.words
    let b = y.words
    return Self(
      words: (0..<max(a.count, b.count)).map {
        f($0 < a.count ? a[$0] : 0, $0 < b.count ? b[$0] : 0)
      })
  }
  var bitWidth: Int {
    let w = words
    guard let i = w.lastIndex(where: { $0 != 0 }) else { return 0 }
    return 32 * i + 32 - w[i].leadingZeroBitCount
  }
  func shiftedLeft(_ n: Int) -> Self {
    if self == Self(0) { return self }
    let w = words
    var out = [UInt32](repeating: 0, count: n / 32 + w.count + 1)
    for (i, x) in w.enumerated() {
      let v = UInt64(x) << UInt64(n % 32)
      out[n / 32 + i] |= UInt32(truncatingIfNeeded: v)
      out[n / 32 + i + 1] |= UInt32(truncatingIfNeeded: v >> 32)
    }
    return Self(words: out)
  }
  func shiftedRight(_ n: Int) -> Self {
    let w = words
    guard n / 32 < w.count else { return Self(0) }
    return Self(
      words: (n / 32..<w.count).map { i in
        let v = UInt64(w[i]) | (i + 1 < w.count ? UInt64(w[i + 1]) << 32 : 0)
        return UInt32(truncatingIfNeeded: v >> UInt64(n % 32))
      })
  }
  static func gcd(_ x: Self, _ y: Self) -> Self {
    var (a, b) = (x, y)
    while b != Self(0) { (a, b) = (b, a.divMod(b).1) }
    return a
  }
  func power(_ exponent: Self) -> Self {
    var n = exponent
    var x = self
    var result = Self(1)
    while n > Self(0) {
      if n.low & 1 == 1 { result = result * x }
      n = n.shiftedRight(1)
      if n > Self(0) { x = x * x }
    }
    return result
  }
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
  // A negative x is ~m with m = |x| - 1, so each case reduces to Nat operations.
  static func land(_ x: Self, _ y: Self) -> Self {
    switch (x.negative, y.negative) {
    case (false, false): return Self(LeanNat.bitwise(x.magnitude, y.magnitude, &))
    case (false, true): return Self(LeanNat.bitwise(x.magnitude, y.complement) { $0 & ~$1 })
    case (true, false): return land(y, x)
    case (true, true): return Self(LeanNat.bitwise(x.complement, y.complement, |) + 1, true)
    }
  }
  static func lor(_ x: Self, _ y: Self) -> Self {
    switch (x.negative, y.negative) {
    case (false, false): return Self(LeanNat.bitwise(x.magnitude, y.magnitude, |))
    case (false, true):
      return Self(LeanNat.bitwise(y.complement, x.magnitude) { $0 & ~$1 } + 1, true)
    case (true, false): return lor(y, x)
    case (true, true): return Self(LeanNat.bitwise(x.complement, y.complement, &) + 1, true)
    }
  }
  static func xor(_ x: Self, _ y: Self) -> Self {
    let n = LeanNat.bitwise(
      x.negative ? x.complement : x.magnitude, y.negative ? y.complement : y.magnitude, ^)
    return x.negative == y.negative ? Self(n) : Self(n + 1, true)
  }
  private var complement: LeanNat { magnitude - 1 }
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
