// Swift Int and UInt correspond to unbounded Lean Int and Nat, even inside containers.
// A bridge must finish converting all inputs before consuming any of the IR arguments.
public protocol LeanModelValue {
  associatedtype Native
  func nativeValue() throws -> Native
  static func modelValue(_ value: Native) -> Self
}
extension LeanModelValue where Self == Native {
  public func nativeValue() throws -> Self { self }
  public static func modelValue(_ value: Self) -> Self { value }
}
extension LeanInt: LeanModelValue {
  public func nativeValue() throws -> Int {
    guard let n = Int(description) else { throw ValidationError("$", "outside Int") }
    return n
  }
  public static func modelValue(_ value: Int) -> Self { LeanInt(String(value))! }
}
extension LeanNat: LeanModelValue {
  public func nativeValue() throws -> UInt {
    guard let n = UInt(description) else { throw ValidationError("$", "outside UInt") }
    return n
  }
  public static func modelValue(_ value: UInt) -> Self { LeanNat(String(value))! }
  public static func modelValue(_ value: Int) -> Self {
    precondition(value >= 0, "negative Nat result")
    return LeanNat(UInt64(value))
  }
}
extension Bool: LeanModelValue { public typealias Native = Self }
extension String: LeanModelValue { public typealias Native = Self }
extension Unicode.Scalar: LeanModelValue { public typealias Native = Self }
extension Float: LeanModelValue { public typealias Native = Self }
extension Double: LeanModelValue { public typealias Native = Self }
extension Int8: LeanModelValue { public typealias Native = Self }
extension Int16: LeanModelValue { public typealias Native = Self }
extension Int32: LeanModelValue { public typealias Native = Self }
extension Int64: LeanModelValue { public typealias Native = Self }
extension UInt8: LeanModelValue { public typealias Native = Self }
extension UInt16: LeanModelValue { public typealias Native = Self }
extension UInt32: LeanModelValue { public typealias Native = Self }
extension UInt64: LeanModelValue { public typealias Native = Self }
extension Array: LeanModelValue where Element: LeanModelValue {
  public func nativeValue() throws -> [Element.Native] { try map { try $0.nativeValue() } }
  public static func modelValue(_ value: [Element.Native]) -> Self { value.map(Element.modelValue) }
}
extension Optional: LeanModelValue where Wrapped: LeanModelValue {
  public func nativeValue() throws -> Wrapped.Native? { try map { try $0.nativeValue() } }
  public static func modelValue(_ value: Wrapped.Native?) -> Self { value.map(Wrapped.modelValue) }
}
