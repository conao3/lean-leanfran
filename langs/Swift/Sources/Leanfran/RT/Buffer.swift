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
  // The index of the constructor of `Ordering`.
  static func ordering<T: Sequence<UInt8>>(_ x: T, _ y: T) -> LeanVal {
    LeanVal(x.lexicographicallyPrecedes(y) ? 0 : y.lexicographicallyPrecedes(x) ? 2 : 1)
  }
  public static func lean_byte_array_compare(_ a: [LeanVal]) -> LeanVal {
    ordering(a[0].obj!.bytes, a[1].obj!.bytes)
  }
  public static func lean_byte_array_dec_lt(_ a: [LeanVal]) -> LeanVal {
    LeanVal(lean_byte_array_compare(a).scalar == 0 ? 1 : 0)
  }
  public static func lean_byte_array_size(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(a[0].obj!.bytes.count))
  }
  public static func lean_byte_array_fget(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(a[0].obj!.bytes[Int(a[1].scalar)]))
  }
  public static func lean_string_to_utf8(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a[0]) }
    return bytes(a[0].obj!.utf8)
  }
  public static func lean_string_from_utf8_unchecked(_ a: [LeanVal]) -> LeanVal {
    let o = LeanObj()
    o.utf8 = a[0].obj!.bytes
    return LeanVal(o)
  }
  public static func lean_string_push(_ a: [LeanVal]) -> LeanVal {
    let o = editable(a[0])
    o.utf8 += utf8Bytes(Unicode.Scalar(UInt32(a[1].scalar))!.value)
    return LeanVal(o)
  }
  public static func lean_string_append(_ a: [LeanVal]) -> LeanVal {
    let o = editable(a[0])
    o.utf8 += a[1].obj!.utf8
    return LeanVal(o)
  }
  // Lean hashes the borrowed UTF-8 buffer with MurmurHash64A, seed 11.
  public static func lean_string_hash(_ a: [LeanVal]) -> LeanVal {
    let bytes = a[0].obj!.utf8
    let m: UInt64 = 0xc6a4a7935bd1e995
    var h = 11 ^ (UInt64(bytes.count) &* m)
    for start in stride(from: 0, to: bytes.count, by: 8) {
      let end = min(start + 8, bytes.count)
      var k = bytes[start..<end].reversed().reduce(UInt64(0)) { ($0 << 8) | UInt64($1) }
      if end - start == 8 {
        k = k &* m
        k = (k ^ (k >> 47)) &* m
      }
      h = (h ^ k) &* m
    }
    h = (h ^ (h >> 47)) &* m
    return LeanVal(h ^ (h >> 47))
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
    let start = Int(a[1].scalar)
    if data[start] & 0xc0 == 0x80 { return lean_nat_succ([a[1]]) }
    var i = start + 1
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

extension RT {
  public static func lean_array_get_size(_ a: [LeanVal]) -> LeanVal { lean_array_size(a) }
  public static func lean_array_mk(_ a: [LeanVal]) -> LeanVal {
    let fields = LeanShape.elements(a[0], true).map { inc($0) }
    dec(a[0])
    return ctor(0, fields)
  }
  public static func lean_string_mk(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a[0]) }
    let chars = LeanShape.elements(a[0], true).map { Unicode.Scalar(UInt32($0.scalar))! }
    return string(String(String.UnicodeScalarView(chars)))
  }
  public static func lean_string_of_usize(_ a: [LeanVal]) -> LeanVal { string(String(a[0].scalar)) }
  public static func lean_string_validate_utf8(_ a: [LeanVal]) -> LeanVal {
    LeanVal(isValidUTF8(a[0].obj!.bytes) ? 1 : 0)
  }
  public static func lean_string_utf8_set(_ a: [LeanVal]) -> LeanVal {
    guard a[1].nat < LeanNat(UInt64(a[0].obj!.utf8.count)) else { return a[0] }
    let start = Int(a[1].scalar)
    if a[0].obj!.utf8[start] & 0xc0 == 0x80 { return a[0] }
    let end = Int(lean_string_utf8_next(a).scalar)
    let o = editable(a[0])
    o.utf8.replaceSubrange(start..<end, with: utf8Bytes(Unicode.Scalar(UInt32(a[2].scalar))!.value))
    return LeanVal(o)
  }
  public static func lean_byte_array_copy_slice(_ a: [LeanVal]) -> LeanVal {
    let src = a[0].obj!.bytes
    guard a[1].nat < LeanNat(UInt64(src.count)) else { return a[2] }
    let slice = src.dropFirst(Int(a[1].scalar)).prefix(
      Int(min(a[4].nat, LeanNat(UInt64(src.count))).low))
    let o = editable(a[2])
    let i = Int(min(a[3].nat, LeanNat(UInt64(o.bytes.count))).low)
    o.bytes.replaceSubrange(i..<min(i + slice.count, o.bytes.count), with: slice)
    return LeanVal(o)
  }
}

extension RT {
  public static func lean_array_sz(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a[0]) }
    return lean_array_size(a)
  }
  public static func lean_array_uget(_ a: [LeanVal]) -> LeanVal { lean_array_fget(a) }
  public static func lean_array_uget_borrowed(_ a: [LeanVal]) -> LeanVal {
    lean_array_fget_borrowed(a)
  }
  public static func lean_array_uset(_ a: [LeanVal]) -> LeanVal { lean_array_fset(a) }
  public static func lean_array_to_list(_ a: [LeanVal]) -> LeanVal {
    defer { dec(a[0]) }
    return a[0].obj!.fields.reversed().reduce(LeanVal()) { ctor(1, [inc($1), $0]) }
  }
  public static func lean_byte_array_uget(_ a: [LeanVal]) -> LeanVal { lean_byte_array_fget(a) }

  static func boundary(_ data: [UInt8], _ i: LeanNat) -> Bool {
    let size = LeanNat(UInt64(data.count))
    return i == size || (i < size && data[Int(i.low)] & 0xc0 != 0x80)
  }
  public static func lean_string_get_byte_fast(_ a: [LeanVal]) -> LeanVal {
    LeanVal(UInt64(a[0].obj!.utf8[Int(a[1].scalar)]))
  }
  public static func lean_string_uget_byte_fast(_ a: [LeanVal]) -> LeanVal {
    lean_string_get_byte_fast(a)
  }
  public static func lean_string_utf8_at_end(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[1].nat >= LeanNat(UInt64(a[0].obj!.utf8.count)) ? 1 : 0)
  }
  public static func lean_string_is_valid_pos(_ a: [LeanVal]) -> LeanVal {
    LeanVal(boundary(a[0].obj!.utf8, a[1].nat) ? 1 : 0)
  }
  // A start inside a character gives "". An end inside a character or past the
  // string extends the result to the end.
  public static func lean_string_utf8_extract(_ a: [LeanVal]) -> LeanVal {
    let data = a[0].obj!.utf8
    let (b, e) = (a[1].nat, a[2].nat)
    guard b < e, b < LeanNat(UInt64(data.count)), boundary(data, b) else { return string("") }
    let end = boundary(data, e) ? Int(e.low) : data.count
    let o = LeanObj()
    o.utf8 = Array(data[Int(b.low)..<end])
    return LeanVal(o)
  }
  public static func lean_string_utf8_extract_fast(_ a: [LeanVal]) -> LeanVal {
    let data = a[0].obj!.utf8
    let (b, e) = (Int(a[1].scalar), Int(a[2].scalar))
    let o = LeanObj()
    o.utf8 = b < e ? Array(data[b..<e]) : []
    return LeanVal(o)
  }
  // Past the end steps back one byte; inside a character returns its start.
  public static func lean_string_utf8_prev(_ a: [LeanVal]) -> LeanVal {
    let data = a[0].obj!.utf8
    let p = a[1].nat
    if p == 0 { return LeanVal(0) }
    if p > LeanNat(UInt64(data.count)) { return (p - 1).value }
    var i = Int(p.low) - 1
    while i > 0 && data[i] & 0xc0 == 0x80 { i -= 1 }
    return LeanVal(UInt64(i))
  }
  public static func lean_string_dec_lt(_ a: [LeanVal]) -> LeanVal {
    LeanVal(a[0].obj!.utf8.lexicographicallyPrecedes(a[1].obj!.utf8) ? 1 : 0)
  }
  public static func lean_string_memcmp_compare(_ a: [LeanVal]) -> LeanVal {
    let (i, j, n) = (Int(a[2].scalar), Int(a[3].scalar), Int(a[4].scalar))
    return ordering(a[0].obj!.utf8[i..<i + n], a[1].obj!.utf8[j..<j + n])
  }
  public static func lean_string_memcmp_lt(_ a: [LeanVal]) -> LeanVal {
    LeanVal(lean_string_memcmp_compare(a).scalar == 0 ? 1 : 0)
  }
}
