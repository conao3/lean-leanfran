/// The runtime that generated code calls. Its functions with the names of C symbols follow the
/// conventions of `lean.h`. Handwritten code has no reason to import this library.
library;

export 'src/codec.dart';
export 'src/embed.dart';
export 'src/rt/buffer.dart';
export 'src/rt/floating.dart';
export 'src/rt/integer.dart';
export 'src/rt/io.dart';
export 'src/rt/object.dart';
export 'src/rt/panic.dart';
export 'src/rt/text.dart';
export 'src/rt/vm_guard.dart';
export 'src/rt/word.dart';
export 'src/types.dart' show LeanData;
