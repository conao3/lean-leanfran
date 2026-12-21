extension LeanVal {
  var f32: Float { Float(bitPattern: UInt32(truncatingIfNeeded: scalar)) }
  var f64: Double { Double(bitPattern: scalar) }
  var usize: UInt { UInt(scalar) }
  var isize: Int { Int(bitPattern: usize) }
}

extension RT {
  public static func lean_nat_add(_ a: [LeanVal]) -> LeanVal { (a[0].nat + a[1].nat).value }
  public static func lean_nat_mul(_ a: [LeanVal]) -> LeanVal { (a[0].nat * a[1].nat).value }
  public static func lean_nat_sub(_ a: [LeanVal]) -> LeanVal { (a[0].nat - a[1].nat).value }
  public static func lean_nat_dec_eq(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].nat == a[1].nat ? 1 : 0)
  }
  public static func lean_nat_dec_le(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].nat <= a[1].nat ? 1 : 0)
  }
  public static func lean_nat_dec_lt(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].nat < a[1].nat ? 1 : 0)
  }
  public static func lean_nat_div(_ a: [LeanVal]) -> LeanVal { a[0].nat.divMod(a[1].nat).0.value }
  public static func lean_nat_mod(_ a: [LeanVal]) -> LeanVal { a[0].nat.divMod(a[1].nat).1.value }
  public static func lean_nat_repr(_ a: [LeanVal]) -> LeanVal { string(a[0].nat.description) }
  public static func lean_int_add(_ a: [LeanVal]) -> LeanVal { (a[0].int + a[1].int).value }
  public static func lean_int_mul(_ a: [LeanVal]) -> LeanVal { (a[0].int * a[1].int).value }
  public static func lean_int_sub(_ a: [LeanVal]) -> LeanVal { (a[0].int + -a[1].int).value }
  public static func lean_int_dec_eq(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].int == a[1].int ? 1 : 0)
  }
  public static func lean_int_dec_le(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].int <= a[1].int ? 1 : 0)
  }
  public static func lean_int_dec_lt(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].int < a[1].int ? 1 : 0)
  }
  public static func lean_int_div(_ a: [LeanVal]) -> LeanVal {
    a[0].int.divMod(a[1].int, euclidean: false).0.value
  }
  public static func lean_int_ediv(_ a: [LeanVal]) -> LeanVal {
    a[0].int.divMod(a[1].int, euclidean: true).0.value
  }
  public static func lean_int_mod(_ a: [LeanVal]) -> LeanVal {
    a[0].int.divMod(a[1].int, euclidean: false).1.value
  }
  public static func lean_int_emod(_ a: [LeanVal]) -> LeanVal {
    a[0].int.divMod(a[1].int, euclidean: true).1.value
  }
  public static func lean_int_repr(_ a: [LeanVal]) -> LeanVal { string(a[0].int.description) }
  public static func lean_int_neg(_ a: [LeanVal]) -> LeanVal { (-a[0].int).value }
  public static func lean_int_dec_nonneg(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].int.negative ? 0 : 1)
  }
  public static func lean_nat_abs(_ a: [LeanVal]) -> LeanVal { a[0].int.magnitude.value }
  public static func lean_int_to_nat(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a[0]) }
    return a[0].int.magnitude.value
  }
  public static func lean_nat_to_int(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a[0]) }
    return LeanInt(a[0].nat).value
  }
  public static func lean_int_neg_succ_of_nat(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a[0]) }
    return LeanInt(a[0].nat + LeanNat(1), true).value
  }
  public static func lean_nat_succ(_ a: [LeanVal]) -> LeanVal { (a[0].nat + LeanNat(1)).value }
  public static func lean_nat_pred(_ a: [LeanVal]) -> LeanVal { (a[0].nat - LeanNat(1)).value }
  public static func lean_float_add(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64((a[0].f64 + a[1].f64).bitPattern))
  }
  public static func lean_float_sub(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64((a[0].f64 - a[1].f64).bitPattern))
  }
  public static func lean_float_mul(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64((a[0].f64 * a[1].f64).bitPattern))
  }
  public static func lean_float_div(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64((a[0].f64 / a[1].f64).bitPattern))
  }
  public static func lean_float_negate(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64((-a[0].f64).bitPattern))
  }
  public static func lean_float_beq(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].f64 == a[1].f64 ? 1 : 0)
  }
  public static func lean_float_decLt(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].f64 < a[1].f64 ? 1 : 0)
  }
  public static func lean_float_decLe(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].f64 <= a[1].f64 ? 1 : 0)
  }
  public static func lean_float_to_bits(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_float_of_bits(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_float32_add(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64((a[0].f32 + a[1].f32).bitPattern))
  }
  public static func lean_float32_sub(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64((a[0].f32 - a[1].f32).bitPattern))
  }
  public static func lean_float32_mul(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64((a[0].f32 * a[1].f32).bitPattern))
  }
  public static func lean_float32_div(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64((a[0].f32 / a[1].f32).bitPattern))
  }
  public static func lean_float32_negate(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64((-a[0].f32).bitPattern))
  }
  public static func lean_float32_beq(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].f32 == a[1].f32 ? 1 : 0)
  }
  public static func lean_float32_decLt(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].f32 < a[1].f32 ? 1 : 0)
  }
  public static func lean_float32_decLe(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].f32 <= a[1].f32 ? 1 : 0)
  }
  public static func lean_float32_to_bits(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_float32_of_bits(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_float_to_float32(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(Float(a[0].f64).bitPattern))
  }
  public static func lean_float32_to_float(_ a: [LeanVal]) -> LeanVal {
    LeanVal(Double(a[0].f32).bitPattern)
  }
  public static func lean_uint8_of_nat(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: UInt8(truncatingIfNeeded: a[0].nat.low)))
  }
  public static func lean_uint8_of_nat_mk(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a[0]) }
    return lean_uint8_of_nat(a)
  }
  public static func lean_uint8_to_nat(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_uint16_of_nat(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: UInt16(truncatingIfNeeded: a[0].nat.low)))
  }
  public static func lean_uint16_of_nat_mk(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a[0]) }
    return lean_uint16_of_nat(a)
  }
  public static func lean_uint16_to_nat(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_uint32_of_nat(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: UInt32(truncatingIfNeeded: a[0].nat.low)))
  }
  public static func lean_uint32_of_nat_mk(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a[0]) }
    return lean_uint32_of_nat(a)
  }
  public static func lean_uint32_to_nat(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_uint64_of_nat(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: UInt64(truncatingIfNeeded: a[0].nat.low)))
  }
  public static func lean_uint64_of_nat_mk(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a[0]) }
    return lean_uint64_of_nat(a)
  }
  public static func lean_uint64_to_nat(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_usize_of_nat(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: UInt(truncatingIfNeeded: a[0].nat.low)))
  }
  public static func lean_usize_of_nat_mk(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a[0]) }
    return lean_usize_of_nat(a)
  }
  public static func lean_usize_to_nat(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_isize_of_nat(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: Int(truncatingIfNeeded: a[0].nat.low)))
  }
  public static func lean_isize_of_int(_ a: [LeanVal]) -> LeanVal {
    let x = a[0].int
    return LeanVal(x.negative ? 0 &- x.magnitude.low : x.magnitude.low)
  }
  public static func lean_isize_to_int(_ a: [LeanVal]) -> LeanVal {
    LeanInt(LeanNat(UInt64(a[0].isize.magnitude)), a[0].isize < 0).value
  }
  public static func lean_uint64_add(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: a[0].scalar &+ a[1].scalar))
  }
  public static func lean_uint64_sub(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: a[0].scalar &- a[1].scalar))
  }
  public static func lean_uint64_mul(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: a[0].scalar &* a[1].scalar))
  }
  public static func lean_uint64_div(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: a[1].scalar == 0 ? 0 : a[0].scalar / a[1].scalar))
  }
  public static func lean_uint64_mod(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: a[1].scalar == 0 ? a[0].scalar : a[0].scalar % a[1].scalar))
  }
  public static func lean_uint64_dec_eq(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].scalar == a[1].scalar ? 1 : 0)
  }
  public static func lean_uint64_dec_lt(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].scalar < a[1].scalar ? 1 : 0)
  }
  public static func lean_uint64_dec_le(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].scalar <= a[1].scalar ? 1 : 0)
  }
  public static func lean_usize_add(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: a[0].usize &+ a[1].usize))
  }
  public static func lean_usize_sub(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: a[0].usize &- a[1].usize))
  }
  public static func lean_usize_mul(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: a[0].usize &* a[1].usize))
  }
  public static func lean_usize_div(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: a[1].usize == 0 ? 0 : a[0].usize / a[1].usize))
  }
  public static func lean_usize_mod(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: a[1].usize == 0 ? a[0].usize : a[0].usize % a[1].usize))
  }
  public static func lean_usize_dec_eq(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].usize == a[1].usize ? 1 : 0)
  }
  public static func lean_usize_dec_lt(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].usize < a[1].usize ? 1 : 0)
  }
  public static func lean_usize_dec_le(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].usize <= a[1].usize ? 1 : 0)
  }
  public static func lean_isize_add(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: a[0].isize &+ a[1].isize))
  }
  public static func lean_isize_sub(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: a[0].isize &- a[1].isize))
  }
  public static func lean_isize_mul(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(truncatingIfNeeded: a[0].isize &* a[1].isize))
  }
  public static func lean_isize_div(_ a: [LeanVal]) -> LeanVal {
    LeanVal(
      UInt64(
        truncatingIfNeeded: a[1].isize == 0
          ? 0 : a[0].isize.dividedReportingOverflow(by: a[1].isize).partialValue))
  }
  public static func lean_isize_mod(_ a: [LeanVal]) -> LeanVal {
    LeanVal(
      UInt64(
        truncatingIfNeeded: a[1].isize == 0
          ? a[0].isize : a[0].isize.remainderReportingOverflow(dividingBy: a[1].isize).partialValue)
    )
  }
  public static func lean_isize_dec_eq(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].isize == a[1].isize ? 1 : 0)
  }
  public static func lean_isize_dec_lt(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].isize < a[1].isize ? 1 : 0)
  }
  public static func lean_isize_dec_le(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].isize <= a[1].isize ? 1 : 0)
  }
  public static func lean_uint64_mix_hash(_ a: [LeanVal]) -> LeanVal {
    let m: UInt64 = 0xc6a4_a793_5bd1_e995
    let k = a[1].scalar &* m
    return LeanVal((a[0].scalar ^ k ^ (k >> 47) ^ m) &* m)
  }
}

extension RT {
  public static func lean_nat_pow(_ a: [LeanVal]) -> LeanVal {
    var n = a[1].nat, x = a[0].nat, result: LeanNat = 1
    while n > 0 {
      if n.low & 1 == 1 { result = result * x }
      n = n.divMod(2).0
      if n > 0 { x = x * x }
    }
    return result.value
  }
  public static func lean_system_platform_nbits(_ a: [LeanVal]) -> LeanVal { LeanVal(64) }
  public static func lean_uint32_mul(_ a: [LeanVal]) -> LeanVal {
    LeanVal((a[0].scalar &* a[1].scalar) & 0xffff_ffff)
  }
  public static func lean_uint32_add(_ a: [LeanVal]) -> LeanVal {
    LeanVal((a[0].scalar &+ a[1].scalar) & 0xffff_ffff)
  }
  public static func lean_uint32_dec_le(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].scalar <= a[1].scalar ? 1 : 0)
  }
  public static func lean_uint64_to_usize(_ a: [LeanVal]) -> LeanVal { a[0] }
}

extension RT {
  public static func lean_uint32_dec_eq(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].scalar == a[1].scalar ? 1 : 0)
  }
}
