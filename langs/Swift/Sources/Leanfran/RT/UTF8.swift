// Unicode.Scalar.utf8 and String(validating:as:) need macOS 10.15 and 15.
// These encode and validate with the standard library of every target.
func utf8Bytes(_ value: UInt32) -> [UInt8] {
  switch value {
  case 0..<0x80: return [UInt8(value)]
  case 0x80..<0x800: return [UInt8(0xc0 | value >> 6), UInt8(0x80 | value & 0x3f)]
  case 0x800..<0x10000:
    return [
      UInt8(0xe0 | value >> 12), UInt8(0x80 | value >> 6 & 0x3f), UInt8(0x80 | value & 0x3f),
    ]
  default:
    return [
      UInt8(0xf0 | value >> 18), UInt8(0x80 | value >> 12 & 0x3f),
      UInt8(0x80 | value >> 6 & 0x3f), UInt8(0x80 | value & 0x3f),
    ]
  }
}

// RFC 3629: reject overlong forms, surrogates, values above U+10FFFF and
// truncated or invalid continuation bytes, as Lean's validate_utf8 does.
func isValidUTF8(_ bytes: [UInt8]) -> Bool {
  var i = 0
  while i < bytes.count {
    let c = UInt32(bytes[i])
    let count: Int, minimum: UInt32
    var value: UInt32
    switch c {
    case 0..<0x80: i += 1; continue
    case 0xc0..<0xe0: (count, minimum, value) = (2, 0x80, c & 0x1f)
    case 0xe0..<0xf0: (count, minimum, value) = (3, 0x800, c & 0x0f)
    case 0xf0..<0xf8: (count, minimum, value) = (4, 0x10000, c & 0x07)
    default: return false
    }
    guard i + count <= bytes.count else { return false }
    for k in 1..<count {
      let b = UInt32(bytes[i + k])
      guard b & 0xc0 == 0x80 else { return false }
      value = value << 6 | b & 0x3f
    }
    guard value >= minimum, value <= 0x10ffff, !(0xd800...0xdfff).contains(value) else {
      return false
    }
    i += count
  }
  return true
}
