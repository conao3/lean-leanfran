extension RT {
  public static func string(_ text: String) -> LeanVal {
    let o = LeanObj()
    o.utf8 = Array(text.utf8)
    return LeanVal(o)
  }
  public static func bytes(_ data: [UInt8]) -> LeanVal {
    let o = LeanObj()
    o.bytes = data
    return LeanVal(o)
  }

  // Swift arrays share storage until the first write to the new owner.
  static func editable(_ x: LeanVal) -> LeanObj {
    let src = x.obj!
    if src.rc == 1 { return src }
    let dst = LeanObj()
    dst.fields = src.fields
    for child in dst.fields { inc(child) }
    dst.bytes = src.bytes
    dst.utf8 = src.utf8
    dec(x)
    return dst
  }

  public static func lean_array_push(_ a: [LeanVal]) -> LeanVal {
    let o = editable(a[0])
    o.fields.append(a[1])
    return LeanVal(o)
  }
  public static func lean_array_fset(_ a: [LeanVal]) -> LeanVal {
    let o = editable(a[0])
    let i = Int(a[1].scalar)
    dec(o.fields[i])
    o.fields[i] = a[2]
    return LeanVal(o)
  }
  public static func lean_array_fget_borrowed(_ a: [LeanVal]) -> LeanVal {
    a[0].obj!.fields[Int(a[1].scalar)]
  }
  public static func lean_array_fget(_ a: [LeanVal]) -> LeanVal { inc(lean_array_fget_borrowed(a)) }
  public static func lean_array_size(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(a[0].obj!.fields.count))
  }
  public static func lean_mk_empty_array_with_capacity(_ a: [LeanVal]) -> LeanVal { ctor(0, []) }
  public static func lean_mk_empty_array(_ a: [LeanVal]) -> LeanVal { ctor(0, []) }
  public static func lean_mk_empty_byte_array(_ a: [LeanVal]) -> LeanVal { bytes([]) }
  public static func lean_byte_array_push(_ a: [LeanVal]) -> LeanVal {
    let o = editable(a[0])
    o.bytes.append(UInt8(a[1].scalar))
    return LeanVal(o)
  }
  public static func lean_byte_array_size(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(a[0].obj!.bytes.count))
  }
  public static func lean_byte_array_fget(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(a[0].obj!.bytes[Int(a[1].scalar)]))
  }
  public static func lean_string_to_utf8(_ a: [LeanVal]) -> LeanVal { bytes(a[0].obj!.utf8) }
  public static func lean_string_from_utf8_unchecked(_ a: [LeanVal]) -> LeanVal {
    let o = LeanObj()
    o.utf8 = a[0].obj!.bytes
    return LeanVal(o)
  }
  public static func lean_string_push(_ a: [LeanVal]) -> LeanVal {
    let o = editable(a[0])
    o.utf8 += Unicode.Scalar(UInt32(a[1].scalar))!.utf8
    return LeanVal(o)
  }
  public static func lean_string_append(_ a: [LeanVal]) -> LeanVal {
    let o = editable(a[0])
    o.utf8 += a[1].obj!.utf8
    return LeanVal(o)
  }
  public static func lean_string_length(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(a[0].obj!.utf8.count { $0 & 0xc0 != 0x80 }))
  }
  public static func lean_string_utf8_byte_size(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(a[0].obj!.utf8.count))
  }
  public static func lean_string_utf8_get(_ a: [LeanVal]) -> LeanVal {
    let data = a[0].obj!.utf8
    guard a[1].nat < LeanNat(UInt64(data.count)) else { return LeanVal(65) }
    let i = Int(a[1].scalar)
    if data[i] & 0xc0 == 0x80 { return LeanVal(65) }
    let s = String(decoding: data[i...].prefix(4), as: UTF8.self)
    return LeanVal(UInt64(s.unicodeScalars.first!.value))
  }
  public static func lean_string_utf8_get_fast(_ a: [LeanVal]) -> LeanVal {
    lean_string_utf8_get(a)
  }
  public static func lean_string_utf8_next(_ a: [LeanVal]) -> LeanVal {
    let data = a[0].obj!.utf8
    guard a[1].nat < LeanNat(UInt64(data.count)) else { return lean_nat_succ([a[1]]) }
    var i = Int(a[1].scalar) + 1
    while i < data.count && data[i] & 0xc0 == 0x80 { i += 1 }
    return LeanVal(UInt64(i))
  }
  public static func lean_string_utf8_next_fast(_ a: [LeanVal]) -> LeanVal {
    lean_string_utf8_next(a)
  }
  public static func lean_string_dec_eq(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].obj!.utf8 == a[1].obj!.utf8 ? 1 : 0)
  }
}
