// Each word crosses the IR boundary as its zero-extended bit pattern.
// Signed words reinterpret those bits; division and shifts follow lean.h.
extension LeanVal {
  func word<T: FixedWidthInteger>(_: T.Type) -> T { T(truncatingIfNeeded: scalar) }
}

extension RT {
  static func word<T: FixedWidthInteger>(_ x: T) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: x) & (UInt64.max >> (64 - T.bitWidth)))
  }
  static func lift<T: FixedWidthInteger>(_ a: [LeanVal], _: T.Type, _ f: (T, T) -> T) -> LeanVal {
    word(f(a[0].word(T.self), a[1].word(T.self)))
  }
  static func lift<T: FixedWidthInteger>(_ a: [LeanVal], _: T.Type, _ f: (T) -> T) -> LeanVal {
    word(f(a[0].word(T.self)))
  }
  static func test<T: FixedWidthInteger>(_ a: [LeanVal], _: T.Type, _ f: (T, T) -> Bool) -> LeanVal
  {
    LeanVal(f(a[0].word(T.self), a[1].word(T.self)) ? 1 : 0)
  }
  // Division by zero yields 0 and the remainder keeps the dividend; MIN / -1 wraps.
  static func quot<T: FixedWidthInteger>(_ x: T, _ y: T) -> T {
    y == 0 ? 0 : x.dividedReportingOverflow(by: y).partialValue
  }
  static func rem<T: FixedWidthInteger>(_ x: T, _ y: T) -> T {
    y == 0 ? x : x.remainderReportingOverflow(dividingBy: y).partialValue
  }
  static func truncate<T: FixedWidthInteger>(_ x: LeanInt, _: T.Type) -> LeanVal {
    let low = x.magnitude.low
    return word(T(truncatingIfNeeded: x.negative ? 0 &- low : low))
  }
}

extension RT {
  public static func lean_uint8_add(_ a: [LeanVal]) -> LeanVal { lift(a, UInt8.self) { $0 &+ $1 } }
  public static func lean_uint8_sub(_ a: [LeanVal]) -> LeanVal { lift(a, UInt8.self) { $0 &- $1 } }
  public static func lean_uint8_mul(_ a: [LeanVal]) -> LeanVal { lift(a, UInt8.self) { $0 &* $1 } }
  public static func lean_uint8_div(_ a: [LeanVal]) -> LeanVal { lift(a, UInt8.self, quot) }
  public static func lean_uint8_mod(_ a: [LeanVal]) -> LeanVal { lift(a, UInt8.self, rem) }
  public static func lean_uint8_land(_ a: [LeanVal]) -> LeanVal { lift(a, UInt8.self) { $0 & $1 } }
  public static func lean_uint8_lor(_ a: [LeanVal]) -> LeanVal { lift(a, UInt8.self) { $0 | $1 } }
  public static func lean_uint8_xor(_ a: [LeanVal]) -> LeanVal { lift(a, UInt8.self) { $0 ^ $1 } }
  public static func lean_uint8_shift_left(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt8.self) { $0 &<< $1 }
  }
  public static func lean_uint8_shift_right(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt8.self) { $0 &>> $1 }
  }
  public static func lean_uint8_neg(_ a: [LeanVal]) -> LeanVal { lift(a, UInt8.self) { 0 &- $0 } }
  public static func lean_uint8_complement(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt8.self) { ~$0 }
  }
  public static func lean_uint8_dec_eq(_ a: [LeanVal]) -> LeanVal { test(a, UInt8.self, ==) }
  public static func lean_uint8_dec_le(_ a: [LeanVal]) -> LeanVal { test(a, UInt8.self, <=) }
  public static func lean_uint8_dec_lt(_ a: [LeanVal]) -> LeanVal { test(a, UInt8.self, <) }
  public static func lean_uint8_to_float(_ a: [LeanVal]) -> LeanVal {
    LeanVal(Double(a[0].word(UInt8.self)).bitPattern)
  }
  public static func lean_uint8_to_float32(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(Float(a[0].word(UInt8.self)).bitPattern))
  }
  public static func lean_uint8_of_nat(_ a: [LeanVal]) -> LeanVal {
    word(UInt8(truncatingIfNeeded: a[0].nat.low))
  }
  public static func lean_uint8_of_nat_mk(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a[0]) }
    return lean_uint8_of_nat(a)
  }
  public static func lean_uint8_to_nat(_ a: [LeanVal]) -> LeanVal { a[0] }
}

extension RT {
  public static func lean_uint16_add(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt16.self) { $0 &+ $1 }
  }
  public static func lean_uint16_sub(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt16.self) { $0 &- $1 }
  }
  public static func lean_uint16_mul(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt16.self) { $0 &* $1 }
  }
  public static func lean_uint16_div(_ a: [LeanVal]) -> LeanVal { lift(a, UInt16.self, quot) }
  public static func lean_uint16_mod(_ a: [LeanVal]) -> LeanVal { lift(a, UInt16.self, rem) }
  public static func lean_uint16_land(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt16.self) { $0 & $1 }
  }
  public static func lean_uint16_lor(_ a: [LeanVal]) -> LeanVal { lift(a, UInt16.self) { $0 | $1 } }
  public static func lean_uint16_xor(_ a: [LeanVal]) -> LeanVal { lift(a, UInt16.self) { $0 ^ $1 } }
  public static func lean_uint16_shift_left(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt16.self) { $0 &<< $1 }
  }
  public static func lean_uint16_shift_right(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt16.self) { $0 &>> $1 }
  }
  public static func lean_uint16_neg(_ a: [LeanVal]) -> LeanVal { lift(a, UInt16.self) { 0 &- $0 } }
  public static func lean_uint16_complement(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt16.self) { ~$0 }
  }
  public static func lean_uint16_dec_eq(_ a: [LeanVal]) -> LeanVal { test(a, UInt16.self, ==) }
  public static func lean_uint16_dec_le(_ a: [LeanVal]) -> LeanVal { test(a, UInt16.self, <=) }
  public static func lean_uint16_dec_lt(_ a: [LeanVal]) -> LeanVal { test(a, UInt16.self, <) }
  public static func lean_uint16_to_float(_ a: [LeanVal]) -> LeanVal {
    LeanVal(Double(a[0].word(UInt16.self)).bitPattern)
  }
  public static func lean_uint16_to_float32(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(Float(a[0].word(UInt16.self)).bitPattern))
  }
  public static func lean_uint16_of_nat(_ a: [LeanVal]) -> LeanVal {
    word(UInt16(truncatingIfNeeded: a[0].nat.low))
  }
  public static func lean_uint16_of_nat_mk(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a[0]) }
    return lean_uint16_of_nat(a)
  }
  public static func lean_uint16_to_nat(_ a: [LeanVal]) -> LeanVal { a[0] }
}

extension RT {
  public static func lean_uint32_add(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt32.self) { $0 &+ $1 }
  }
  public static func lean_uint32_sub(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt32.self) { $0 &- $1 }
  }
  public static func lean_uint32_mul(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt32.self) { $0 &* $1 }
  }
  public static func lean_uint32_div(_ a: [LeanVal]) -> LeanVal { lift(a, UInt32.self, quot) }
  public static func lean_uint32_mod(_ a: [LeanVal]) -> LeanVal { lift(a, UInt32.self, rem) }
  public static func lean_uint32_land(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt32.self) { $0 & $1 }
  }
  public static func lean_uint32_lor(_ a: [LeanVal]) -> LeanVal { lift(a, UInt32.self) { $0 | $1 } }
  public static func lean_uint32_xor(_ a: [LeanVal]) -> LeanVal { lift(a, UInt32.self) { $0 ^ $1 } }
  public static func lean_uint32_shift_left(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt32.self) { $0 &<< $1 }
  }
  public static func lean_uint32_shift_right(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt32.self) { $0 &>> $1 }
  }
  public static func lean_uint32_neg(_ a: [LeanVal]) -> LeanVal { lift(a, UInt32.self) { 0 &- $0 } }
  public static func lean_uint32_complement(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt32.self) { ~$0 }
  }
  public static func lean_uint32_dec_eq(_ a: [LeanVal]) -> LeanVal { test(a, UInt32.self, ==) }
  public static func lean_uint32_dec_le(_ a: [LeanVal]) -> LeanVal { test(a, UInt32.self, <=) }
  public static func lean_uint32_dec_lt(_ a: [LeanVal]) -> LeanVal { test(a, UInt32.self, <) }
  public static func lean_uint32_to_float(_ a: [LeanVal]) -> LeanVal {
    LeanVal(Double(a[0].word(UInt32.self)).bitPattern)
  }
  public static func lean_uint32_to_float32(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(Float(a[0].word(UInt32.self)).bitPattern))
  }
  public static func lean_uint32_of_nat(_ a: [LeanVal]) -> LeanVal {
    word(UInt32(truncatingIfNeeded: a[0].nat.low))
  }
  public static func lean_uint32_of_nat_mk(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a[0]) }
    return lean_uint32_of_nat(a)
  }
  public static func lean_uint32_to_nat(_ a: [LeanVal]) -> LeanVal { a[0] }
}

extension RT {
  public static func lean_uint64_add(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt64.self) { $0 &+ $1 }
  }
  public static func lean_uint64_sub(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt64.self) { $0 &- $1 }
  }
  public static func lean_uint64_mul(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt64.self) { $0 &* $1 }
  }
  public static func lean_uint64_div(_ a: [LeanVal]) -> LeanVal { lift(a, UInt64.self, quot) }
  public static func lean_uint64_mod(_ a: [LeanVal]) -> LeanVal { lift(a, UInt64.self, rem) }
  public static func lean_uint64_land(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt64.self) { $0 & $1 }
  }
  public static func lean_uint64_lor(_ a: [LeanVal]) -> LeanVal { lift(a, UInt64.self) { $0 | $1 } }
  public static func lean_uint64_xor(_ a: [LeanVal]) -> LeanVal { lift(a, UInt64.self) { $0 ^ $1 } }
  public static func lean_uint64_shift_left(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt64.self) { $0 &<< $1 }
  }
  public static func lean_uint64_shift_right(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt64.self) { $0 &>> $1 }
  }
  public static func lean_uint64_neg(_ a: [LeanVal]) -> LeanVal { lift(a, UInt64.self) { 0 &- $0 } }
  public static func lean_uint64_complement(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt64.self) { ~$0 }
  }
  public static func lean_uint64_dec_eq(_ a: [LeanVal]) -> LeanVal { test(a, UInt64.self, ==) }
  public static func lean_uint64_dec_le(_ a: [LeanVal]) -> LeanVal { test(a, UInt64.self, <=) }
  public static func lean_uint64_dec_lt(_ a: [LeanVal]) -> LeanVal { test(a, UInt64.self, <) }
  public static func lean_uint64_to_float(_ a: [LeanVal]) -> LeanVal {
    LeanVal(Double(a[0].word(UInt64.self)).bitPattern)
  }
  public static func lean_uint64_to_float32(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(Float(a[0].word(UInt64.self)).bitPattern))
  }
  public static func lean_uint64_of_nat(_ a: [LeanVal]) -> LeanVal {
    word(UInt64(truncatingIfNeeded: a[0].nat.low))
  }
  public static func lean_uint64_of_nat_mk(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a[0]) }
    return lean_uint64_of_nat(a)
  }
  public static func lean_uint64_to_nat(_ a: [LeanVal]) -> LeanVal { a[0] }
}

extension RT {
  public static func lean_usize_add(_ a: [LeanVal]) -> LeanVal { lift(a, UInt.self) { $0 &+ $1 } }
  public static func lean_usize_sub(_ a: [LeanVal]) -> LeanVal { lift(a, UInt.self) { $0 &- $1 } }
  public static func lean_usize_mul(_ a: [LeanVal]) -> LeanVal { lift(a, UInt.self) { $0 &* $1 } }
  public static func lean_usize_div(_ a: [LeanVal]) -> LeanVal { lift(a, UInt.self, quot) }
  public static func lean_usize_mod(_ a: [LeanVal]) -> LeanVal { lift(a, UInt.self, rem) }
  public static func lean_usize_land(_ a: [LeanVal]) -> LeanVal { lift(a, UInt.self) { $0 & $1 } }
  public static func lean_usize_lor(_ a: [LeanVal]) -> LeanVal { lift(a, UInt.self) { $0 | $1 } }
  public static func lean_usize_xor(_ a: [LeanVal]) -> LeanVal { lift(a, UInt.self) { $0 ^ $1 } }
  public static func lean_usize_shift_left(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt.self) { $0 &<< $1 }
  }
  public static func lean_usize_shift_right(_ a: [LeanVal]) -> LeanVal {
    lift(a, UInt.self) { $0 &>> $1 }
  }
  public static func lean_usize_neg(_ a: [LeanVal]) -> LeanVal { lift(a, UInt.self) { 0 &- $0 } }
  public static func lean_usize_complement(_ a: [LeanVal]) -> LeanVal { lift(a, UInt.self) { ~$0 } }
  public static func lean_usize_dec_eq(_ a: [LeanVal]) -> LeanVal { test(a, UInt.self, ==) }
  public static func lean_usize_dec_le(_ a: [LeanVal]) -> LeanVal { test(a, UInt.self, <=) }
  public static func lean_usize_dec_lt(_ a: [LeanVal]) -> LeanVal { test(a, UInt.self, <) }
  public static func lean_usize_to_float(_ a: [LeanVal]) -> LeanVal {
    LeanVal(Double(a[0].word(UInt.self)).bitPattern)
  }
  public static func lean_usize_to_float32(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(Float(a[0].word(UInt.self)).bitPattern))
  }
  public static func lean_usize_of_nat(_ a: [LeanVal]) -> LeanVal {
    word(UInt(truncatingIfNeeded: a[0].nat.low))
  }
  public static func lean_usize_of_nat_mk(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a[0]) }
    return lean_usize_of_nat(a)
  }
  public static func lean_usize_to_nat(_ a: [LeanVal]) -> LeanVal { a[0] }
}

extension RT {
  public static func lean_int8_add(_ a: [LeanVal]) -> LeanVal { lift(a, Int8.self) { $0 &+ $1 } }
  public static func lean_int8_sub(_ a: [LeanVal]) -> LeanVal { lift(a, Int8.self) { $0 &- $1 } }
  public static func lean_int8_mul(_ a: [LeanVal]) -> LeanVal { lift(a, Int8.self) { $0 &* $1 } }
  public static func lean_int8_div(_ a: [LeanVal]) -> LeanVal { lift(a, Int8.self, quot) }
  public static func lean_int8_mod(_ a: [LeanVal]) -> LeanVal { lift(a, Int8.self, rem) }
  public static func lean_int8_land(_ a: [LeanVal]) -> LeanVal { lift(a, Int8.self) { $0 & $1 } }
  public static func lean_int8_lor(_ a: [LeanVal]) -> LeanVal { lift(a, Int8.self) { $0 | $1 } }
  public static func lean_int8_xor(_ a: [LeanVal]) -> LeanVal { lift(a, Int8.self) { $0 ^ $1 } }
  public static func lean_int8_shift_left(_ a: [LeanVal]) -> LeanVal {
    lift(a, Int8.self) { $0 &<< $1 }
  }
  public static func lean_int8_shift_right(_ a: [LeanVal]) -> LeanVal {
    lift(a, Int8.self) { $0 &>> $1 }
  }
  public static func lean_int8_neg(_ a: [LeanVal]) -> LeanVal { lift(a, Int8.self) { 0 &- $0 } }
  public static func lean_int8_complement(_ a: [LeanVal]) -> LeanVal { lift(a, Int8.self) { ~$0 } }
  public static func lean_int8_dec_eq(_ a: [LeanVal]) -> LeanVal { test(a, Int8.self, ==) }
  public static func lean_int8_dec_le(_ a: [LeanVal]) -> LeanVal { test(a, Int8.self, <=) }
  public static func lean_int8_dec_lt(_ a: [LeanVal]) -> LeanVal { test(a, Int8.self, <) }
  public static func lean_int8_to_float(_ a: [LeanVal]) -> LeanVal {
    LeanVal(Double(a[0].word(Int8.self)).bitPattern)
  }
  public static func lean_int8_to_float32(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(Float(a[0].word(Int8.self)).bitPattern))
  }
  public static func lean_int8_of_nat(_ a: [LeanVal]) -> LeanVal {
    word(Int8(truncatingIfNeeded: a[0].nat.low))
  }
  public static func lean_int8_abs(_ a: [LeanVal]) -> LeanVal {
    lift(a, Int8.self) { $0 < 0 ? 0 &- $0 : $0 }
  }
  public static func lean_int8_of_int(_ a: [LeanVal]) -> LeanVal { truncate(a[0].int, Int8.self) }
  public static func lean_int8_to_int(_ a: [LeanVal]) -> LeanVal {
    LeanInt(LeanNat(UInt64(a[0].word(Int8.self).magnitude)), a[0].word(Int8.self) < 0).value
  }
}

extension RT {
  public static func lean_int16_add(_ a: [LeanVal]) -> LeanVal { lift(a, Int16.self) { $0 &+ $1 } }
  public static func lean_int16_sub(_ a: [LeanVal]) -> LeanVal { lift(a, Int16.self) { $0 &- $1 } }
  public static func lean_int16_mul(_ a: [LeanVal]) -> LeanVal { lift(a, Int16.self) { $0 &* $1 } }
  public static func lean_int16_div(_ a: [LeanVal]) -> LeanVal { lift(a, Int16.self, quot) }
  public static func lean_int16_mod(_ a: [LeanVal]) -> LeanVal { lift(a, Int16.self, rem) }
  public static func lean_int16_land(_ a: [LeanVal]) -> LeanVal { lift(a, Int16.self) { $0 & $1 } }
  public static func lean_int16_lor(_ a: [LeanVal]) -> LeanVal { lift(a, Int16.self) { $0 | $1 } }
  public static func lean_int16_xor(_ a: [LeanVal]) -> LeanVal { lift(a, Int16.self) { $0 ^ $1 } }
  public static func lean_int16_shift_left(_ a: [LeanVal]) -> LeanVal {
    lift(a, Int16.self) { $0 &<< $1 }
  }
  public static func lean_int16_shift_right(_ a: [LeanVal]) -> LeanVal {
    lift(a, Int16.self) { $0 &>> $1 }
  }
  public static func lean_int16_neg(_ a: [LeanVal]) -> LeanVal { lift(a, Int16.self) { 0 &- $0 } }
  public static func lean_int16_complement(_ a: [LeanVal]) -> LeanVal {
    lift(a, Int16.self) { ~$0 }
  }
  public static func lean_int16_dec_eq(_ a: [LeanVal]) -> LeanVal { test(a, Int16.self, ==) }
  public static func lean_int16_dec_le(_ a: [LeanVal]) -> LeanVal { test(a, Int16.self, <=) }
  public static func lean_int16_dec_lt(_ a: [LeanVal]) -> LeanVal { test(a, Int16.self, <) }
  public static func lean_int16_to_float(_ a: [LeanVal]) -> LeanVal {
    LeanVal(Double(a[0].word(Int16.self)).bitPattern)
  }
  public static func lean_int16_to_float32(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(Float(a[0].word(Int16.self)).bitPattern))
  }
  public static func lean_int16_of_nat(_ a: [LeanVal]) -> LeanVal {
    word(Int16(truncatingIfNeeded: a[0].nat.low))
  }
  public static func lean_int16_abs(_ a: [LeanVal]) -> LeanVal {
    lift(a, Int16.self) { $0 < 0 ? 0 &- $0 : $0 }
  }
  public static func lean_int16_of_int(_ a: [LeanVal]) -> LeanVal { truncate(a[0].int, Int16.self) }
  public static func lean_int16_to_int(_ a: [LeanVal]) -> LeanVal {
    LeanInt(LeanNat(UInt64(a[0].word(Int16.self).magnitude)), a[0].word(Int16.self) < 0).value
  }
}

extension RT {
  public static func lean_int32_add(_ a: [LeanVal]) -> LeanVal { lift(a, Int32.self) { $0 &+ $1 } }
  public static func lean_int32_sub(_ a: [LeanVal]) -> LeanVal { lift(a, Int32.self) { $0 &- $1 } }
  public static func lean_int32_mul(_ a: [LeanVal]) -> LeanVal { lift(a, Int32.self) { $0 &* $1 } }
  public static func lean_int32_div(_ a: [LeanVal]) -> LeanVal { lift(a, Int32.self, quot) }
  public static func lean_int32_mod(_ a: [LeanVal]) -> LeanVal { lift(a, Int32.self, rem) }
  public static func lean_int32_land(_ a: [LeanVal]) -> LeanVal { lift(a, Int32.self) { $0 & $1 } }
  public static func lean_int32_lor(_ a: [LeanVal]) -> LeanVal { lift(a, Int32.self) { $0 | $1 } }
  public static func lean_int32_xor(_ a: [LeanVal]) -> LeanVal { lift(a, Int32.self) { $0 ^ $1 } }
  public static func lean_int32_shift_left(_ a: [LeanVal]) -> LeanVal {
    lift(a, Int32.self) { $0 &<< $1 }
  }
  public static func lean_int32_shift_right(_ a: [LeanVal]) -> LeanVal {
    lift(a, Int32.self) { $0 &>> $1 }
  }
  public static func lean_int32_neg(_ a: [LeanVal]) -> LeanVal { lift(a, Int32.self) { 0 &- $0 } }
  public static func lean_int32_complement(_ a: [LeanVal]) -> LeanVal {
    lift(a, Int32.self) { ~$0 }
  }
  public static func lean_int32_dec_eq(_ a: [LeanVal]) -> LeanVal { test(a, Int32.self, ==) }
  public static func lean_int32_dec_le(_ a: [LeanVal]) -> LeanVal { test(a, Int32.self, <=) }
  public static func lean_int32_dec_lt(_ a: [LeanVal]) -> LeanVal { test(a, Int32.self, <) }
  public static func lean_int32_to_float(_ a: [LeanVal]) -> LeanVal {
    LeanVal(Double(a[0].word(Int32.self)).bitPattern)
  }
  public static func lean_int32_to_float32(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(Float(a[0].word(Int32.self)).bitPattern))
  }
  public static func lean_int32_of_nat(_ a: [LeanVal]) -> LeanVal {
    word(Int32(truncatingIfNeeded: a[0].nat.low))
  }
  public static func lean_int32_abs(_ a: [LeanVal]) -> LeanVal {
    lift(a, Int32.self) { $0 < 0 ? 0 &- $0 : $0 }
  }
  public static func lean_int32_of_int(_ a: [LeanVal]) -> LeanVal { truncate(a[0].int, Int32.self) }
  public static func lean_int32_to_int(_ a: [LeanVal]) -> LeanVal {
    LeanInt(LeanNat(UInt64(a[0].word(Int32.self).magnitude)), a[0].word(Int32.self) < 0).value
  }
}

extension RT {
  public static func lean_int64_add(_ a: [LeanVal]) -> LeanVal { lift(a, Int64.self) { $0 &+ $1 } }
  public static func lean_int64_sub(_ a: [LeanVal]) -> LeanVal { lift(a, Int64.self) { $0 &- $1 } }
  public static func lean_int64_mul(_ a: [LeanVal]) -> LeanVal { lift(a, Int64.self) { $0 &* $1 } }
  public static func lean_int64_div(_ a: [LeanVal]) -> LeanVal { lift(a, Int64.self, quot) }
  public static func lean_int64_mod(_ a: [LeanVal]) -> LeanVal { lift(a, Int64.self, rem) }
  public static func lean_int64_land(_ a: [LeanVal]) -> LeanVal { lift(a, Int64.self) { $0 & $1 } }
  public static func lean_int64_lor(_ a: [LeanVal]) -> LeanVal { lift(a, Int64.self) { $0 | $1 } }
  public static func lean_int64_xor(_ a: [LeanVal]) -> LeanVal { lift(a, Int64.self) { $0 ^ $1 } }
  public static func lean_int64_shift_left(_ a: [LeanVal]) -> LeanVal {
    lift(a, Int64.self) { $0 &<< $1 }
  }
  public static func lean_int64_shift_right(_ a: [LeanVal]) -> LeanVal {
    lift(a, Int64.self) { $0 &>> $1 }
  }
  public static func lean_int64_neg(_ a: [LeanVal]) -> LeanVal { lift(a, Int64.self) { 0 &- $0 } }
  public static func lean_int64_complement(_ a: [LeanVal]) -> LeanVal {
    lift(a, Int64.self) { ~$0 }
  }
  public static func lean_int64_dec_eq(_ a: [LeanVal]) -> LeanVal { test(a, Int64.self, ==) }
  public static func lean_int64_dec_le(_ a: [LeanVal]) -> LeanVal { test(a, Int64.self, <=) }
  public static func lean_int64_dec_lt(_ a: [LeanVal]) -> LeanVal { test(a, Int64.self, <) }
  public static func lean_int64_to_float(_ a: [LeanVal]) -> LeanVal {
    LeanVal(Double(a[0].word(Int64.self)).bitPattern)
  }
  public static func lean_int64_to_float32(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(Float(a[0].word(Int64.self)).bitPattern))
  }
  public static func lean_int64_of_nat(_ a: [LeanVal]) -> LeanVal {
    word(Int64(truncatingIfNeeded: a[0].nat.low))
  }
  public static func lean_int64_abs(_ a: [LeanVal]) -> LeanVal {
    lift(a, Int64.self) { $0 < 0 ? 0 &- $0 : $0 }
  }
  public static func lean_int64_of_int(_ a: [LeanVal]) -> LeanVal { truncate(a[0].int, Int64.self) }
  public static func lean_int64_to_int(_ a: [LeanVal]) -> LeanVal {
    LeanInt(LeanNat(UInt64(a[0].word(Int64.self).magnitude)), a[0].word(Int64.self) < 0).value
  }
  public static func lean_int64_to_int_sint(_ a: [LeanVal]) -> LeanVal { lean_int64_to_int(a) }
}

extension RT {
  public static func lean_isize_add(_ a: [LeanVal]) -> LeanVal { lift(a, Int.self) { $0 &+ $1 } }
  public static func lean_isize_sub(_ a: [LeanVal]) -> LeanVal { lift(a, Int.self) { $0 &- $1 } }
  public static func lean_isize_mul(_ a: [LeanVal]) -> LeanVal { lift(a, Int.self) { $0 &* $1 } }
  public static func lean_isize_div(_ a: [LeanVal]) -> LeanVal { lift(a, Int.self, quot) }
  public static func lean_isize_mod(_ a: [LeanVal]) -> LeanVal { lift(a, Int.self, rem) }
  public static func lean_isize_land(_ a: [LeanVal]) -> LeanVal { lift(a, Int.self) { $0 & $1 } }
  public static func lean_isize_lor(_ a: [LeanVal]) -> LeanVal { lift(a, Int.self) { $0 | $1 } }
  public static func lean_isize_xor(_ a: [LeanVal]) -> LeanVal { lift(a, Int.self) { $0 ^ $1 } }
  public static func lean_isize_shift_left(_ a: [LeanVal]) -> LeanVal {
    lift(a, Int.self) { $0 &<< $1 }
  }
  public static func lean_isize_shift_right(_ a: [LeanVal]) -> LeanVal {
    lift(a, Int.self) { $0 &>> $1 }
  }
  public static func lean_isize_neg(_ a: [LeanVal]) -> LeanVal { lift(a, Int.self) { 0 &- $0 } }
  public static func lean_isize_complement(_ a: [LeanVal]) -> LeanVal { lift(a, Int.self) { ~$0 } }
  public static func lean_isize_dec_eq(_ a: [LeanVal]) -> LeanVal { test(a, Int.self, ==) }
  public static func lean_isize_dec_le(_ a: [LeanVal]) -> LeanVal { test(a, Int.self, <=) }
  public static func lean_isize_dec_lt(_ a: [LeanVal]) -> LeanVal { test(a, Int.self, <) }
  public static func lean_isize_to_float(_ a: [LeanVal]) -> LeanVal {
    LeanVal(Double(a[0].word(Int.self)).bitPattern)
  }
  public static func lean_isize_to_float32(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(Float(a[0].word(Int.self)).bitPattern))
  }
  public static func lean_isize_of_nat(_ a: [LeanVal]) -> LeanVal {
    word(Int(truncatingIfNeeded: a[0].nat.low))
  }
  public static func lean_isize_abs(_ a: [LeanVal]) -> LeanVal {
    lift(a, Int.self) { $0 < 0 ? 0 &- $0 : $0 }
  }
  public static func lean_isize_of_int(_ a: [LeanVal]) -> LeanVal { truncate(a[0].int, Int.self) }
  public static func lean_isize_to_int(_ a: [LeanVal]) -> LeanVal {
    LeanInt(LeanNat(UInt64(a[0].word(Int.self).magnitude)), a[0].word(Int.self) < 0).value
  }
}

// A conversion between words extends with the sign of its source, or truncates.
extension RT {
  static func cast<S: FixedWidthInteger, T: FixedWidthInteger>(
    _ a: [LeanVal], _: S.Type, _: T.Type
  ) -> LeanVal {
    word(T(truncatingIfNeeded: a[0].word(S.self)))
  }
  public static func lean_bool_to_uint8(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_bool_to_uint16(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_bool_to_uint32(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_bool_to_uint64(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_bool_to_usize(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_uint8_to_uint16(_ a: [LeanVal]) -> LeanVal {
    cast(a, UInt8.self, UInt16.self)
  }
  public static func lean_uint8_to_uint32(_ a: [LeanVal]) -> LeanVal {
    cast(a, UInt8.self, UInt32.self)
  }
  public static func lean_uint8_to_uint64(_ a: [LeanVal]) -> LeanVal {
    cast(a, UInt8.self, UInt64.self)
  }
  public static func lean_uint8_to_usize(_ a: [LeanVal]) -> LeanVal {
    cast(a, UInt8.self, UInt64.self)
  }
  public static func lean_uint16_to_uint8(_ a: [LeanVal]) -> LeanVal {
    cast(a, UInt16.self, UInt8.self)
  }
  public static func lean_uint16_to_uint32(_ a: [LeanVal]) -> LeanVal {
    cast(a, UInt16.self, UInt32.self)
  }
  public static func lean_uint16_to_uint64(_ a: [LeanVal]) -> LeanVal {
    cast(a, UInt16.self, UInt64.self)
  }
  public static func lean_uint16_to_usize(_ a: [LeanVal]) -> LeanVal {
    cast(a, UInt16.self, UInt64.self)
  }
  public static func lean_uint32_to_uint8(_ a: [LeanVal]) -> LeanVal {
    cast(a, UInt32.self, UInt8.self)
  }
  public static func lean_uint32_to_uint16(_ a: [LeanVal]) -> LeanVal {
    cast(a, UInt32.self, UInt16.self)
  }
  public static func lean_uint32_to_uint64(_ a: [LeanVal]) -> LeanVal {
    cast(a, UInt32.self, UInt64.self)
  }
  public static func lean_uint32_to_usize(_ a: [LeanVal]) -> LeanVal {
    cast(a, UInt32.self, UInt64.self)
  }
  public static func lean_uint64_to_uint8(_ a: [LeanVal]) -> LeanVal {
    cast(a, UInt64.self, UInt8.self)
  }
  public static func lean_uint64_to_uint16(_ a: [LeanVal]) -> LeanVal {
    cast(a, UInt64.self, UInt16.self)
  }
  public static func lean_uint64_to_uint32(_ a: [LeanVal]) -> LeanVal {
    cast(a, UInt64.self, UInt32.self)
  }
  public static func lean_usize_to_uint8(_ a: [LeanVal]) -> LeanVal {
    cast(a, UInt64.self, UInt8.self)
  }
  public static func lean_usize_to_uint16(_ a: [LeanVal]) -> LeanVal {
    cast(a, UInt64.self, UInt16.self)
  }
  public static func lean_usize_to_uint32(_ a: [LeanVal]) -> LeanVal {
    cast(a, UInt64.self, UInt32.self)
  }
  public static func lean_usize_to_uint64(_ a: [LeanVal]) -> LeanVal {
    cast(a, UInt64.self, UInt64.self)
  }
  public static func lean_bool_to_int8(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_bool_to_int16(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_bool_to_int32(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_bool_to_int64(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_bool_to_isize(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_int8_to_int16(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int8.self, Int16.self)
  }
  public static func lean_int8_to_int32(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int8.self, Int32.self)
  }
  public static func lean_int8_to_int64(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int8.self, Int64.self)
  }
  public static func lean_int8_to_isize(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int8.self, Int64.self)
  }
  public static func lean_int16_to_int8(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int16.self, Int8.self)
  }
  public static func lean_int16_to_int32(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int16.self, Int32.self)
  }
  public static func lean_int16_to_int64(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int16.self, Int64.self)
  }
  public static func lean_int16_to_isize(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int16.self, Int64.self)
  }
  public static func lean_int32_to_int8(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int32.self, Int8.self)
  }
  public static func lean_int32_to_int16(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int32.self, Int16.self)
  }
  public static func lean_int32_to_int64(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int32.self, Int64.self)
  }
  public static func lean_int32_to_isize(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int32.self, Int64.self)
  }
  public static func lean_int64_to_int8(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int64.self, Int8.self)
  }
  public static func lean_int64_to_int16(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int64.self, Int16.self)
  }
  public static func lean_int64_to_int32(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int64.self, Int32.self)
  }
  public static func lean_int64_to_isize(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int64.self, Int64.self)
  }
  public static func lean_isize_to_int8(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int64.self, Int8.self)
  }
  public static func lean_isize_to_int16(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int64.self, Int16.self)
  }
  public static func lean_isize_to_int32(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int64.self, Int32.self)
  }
  public static func lean_isize_to_int64(_ a: [LeanVal]) -> LeanVal {
    cast(a, Int64.self, Int64.self)
  }
}
