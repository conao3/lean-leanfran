/// The check that the program runs on the 64-bit Dart VM, whose `int` wraps at 64 bits.
library;

import 'dart:ffi' as $ffi;

/// Reading this value throws an [UnsupportedError] outside the 64-bit Dart VM.
/// The public entry points read it once before they call generated code.
final bool vm64Ready = _checkVm64();

bool _checkVm64() {
  if ($ffi.sizeOf<$ffi.IntPtr>() != 8 ||
      identical(1, 1.0) ||
      (1 << 63) >= 0 ||
      (-1 >>> 63) != 1) {
    throw UnsupportedError('leanfran needs the 64-bit Dart VM');
  }
  return true;
}
