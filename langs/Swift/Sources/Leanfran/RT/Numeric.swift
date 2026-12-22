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
  public static func lean_float_to_bits(_ a: [LeanVal]) -> LeanVal {
    a[0].f64.isNaN ? LeanVal(0x7ff8_0000_0000_0000) : a[0]
  }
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
  public static func lean_float32_to_bits(_ a: [LeanVal]) -> LeanVal {
    a[0].f32.isNaN ? LeanVal(0x7fc0_0000) : a[0]
  }
  public static func lean_float32_of_bits(_ a: [LeanVal]) -> LeanVal { a[0] }
  public static func lean_float_to_float32(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(Float(a[0].f64).bitPattern))
  }
  public static func lean_float32_to_float(_ a: [LeanVal]) -> LeanVal {
    LeanVal(Double(a[0].f32).bitPattern)
  }
  public static func lean_uint64_mix_hash(_ a: [LeanVal]) -> LeanVal {
    let m: UInt64 = 0xc6a4_a793_5bd1_e995
    let k = a[1].scalar &* m
    return LeanVal((a[0].scalar ^ k ^ (k >> 47) ^ m) &* m)
  }
}

extension RT {
  public static func lean_nat_pow(_ a: [LeanVal]) -> LeanVal { a[0].nat.power(a[1].nat).value }
  public static func lean_int_pow(_ a: [LeanVal]) -> LeanVal {
    let x = a[0].int
    return LeanInt(x.magnitude.power(a[1].nat), x.negative && a[1].nat.low & 1 == 1).value
  }
  public static func lean_nat_gcd(_ a: [LeanVal]) -> LeanVal {
    if a[0].obj == nil && a[1].obj == nil {
      var (x, y) = (a[0].scalar, a[1].scalar)
      while y != 0 { (x, y) = (y, x % y) }
      return LeanVal(x)
    }
    return LeanNat.gcd(a[0].nat, a[1].nat).value
  }
  public static func lean_nat_land(_ a: [LeanVal]) -> LeanVal {
    LeanNat.bitwise(a[0].nat, a[1].nat, &).value
  }
  public static func lean_nat_lor(_ a: [LeanVal]) -> LeanVal {
    LeanNat.bitwise(a[0].nat, a[1].nat, |).value
  }
  public static func lean_nat_lxor(_ a: [LeanVal]) -> LeanVal {
    LeanNat.bitwise(a[0].nat, a[1].nat, ^).value
  }
  public static func lean_nat_log2(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(max(a[0].nat.bitWidth - 1, 0)))
  }
  public static func lean_nat_shiftl(_ a: [LeanVal]) -> LeanVal {
    let x = a[0].nat
    return x == 0 ? x.value : x.shiftedLeft(Int(a[1].nat.low)).value
  }
  public static func lean_nat_shiftr(_ a: [LeanVal]) -> LeanVal {
    let x = a[0].nat
    let n = a[1].nat
    return n >= LeanNat(UInt64(x.bitWidth)) ? LeanVal(0) : x.shiftedRight(Int(n.low)).value
  }
  public static func lean_int_land(_ a: [LeanVal]) -> LeanVal {
    LeanInt.land(a[0].int, a[1].int).value
  }
  public static func lean_int_lor(_ a: [LeanVal]) -> LeanVal {
    LeanInt.lor(a[0].int, a[1].int).value
  }
  public static func lean_int_xor(_ a: [LeanVal]) -> LeanVal {
    LeanInt.xor(a[0].int, a[1].int).value
  }
  public static func lean_system_platform_nbits(_ a: [LeanVal]) -> LeanVal { LeanVal(64) }
  public static func lean_uint64_to_usize(_ a: [LeanVal]) -> LeanVal { a[0] }
}
