/// The files, streams, clocks and environment of `IO`. Each call blocks.
library;

import 'dart:io';
import 'dart:typed_data';

import '../utf8.dart';
import 'buffer.dart';
import 'object.dart';
import 'text.dart';

/// The files that the running public function opened and did not close, or `null` outside of one.
Set<LeanHandle>? _open;

/// Runs [action], the body of a public function in `IO`, and closes the files that it leaves open,
/// the last one first. A function that another one calls leaves them to the outer one.
T ioScope<T>(T Function() action) {
  if (_open != null) return action();
  final handles = <LeanHandle>{};
  _open = handles;
  try {
    return action();
  } finally {
    _open = null;
    for (final handle in handles.toList().reversed) {
      handle.close();
    }
  }
}

/// An open file. The last [dec] closes it, or the end of the [ioScope] that opened it.
final class LeanHandle extends LeanObj {
  LeanHandle(this.file, {this.append = false}) {
    _open?.add(this);
  }

  final RandomAccessFile file;

  /// Whether each write goes to the end of the file, as with `O_APPEND`.
  final bool append;
  bool _closed = false;

  /// Lean has no way to report an error of the last `dec`.
  void close() {
    if (_closed) return;
    _closed = true;
    _open?.remove(this);
    try {
      file.closeSync();
    } on FileSystemException {
      return;
    }
  }

  @override
  void clear() => close();
}

Object? _some(Object? x) => LeanCtor(1, [x]);

/// The error of an operation that has no error number.
final class _UserError implements Exception {
  const _UserError(this.message);

  final String message;
}

// The constructors of IO.Error that Lean code matches on. The others become a userError.
Object? _error(String text, OSError? osError, String? path) {
  final message = osError?.message ?? text;
  final code = osError?.errorCode ?? 0;
  final (tag, file) = switch (code) {
    2 => (11, path == null ? null : leanString(path)),
    13 => (13, path == null ? 0 : _some(leanString(path))),
    17 => (0, path == null ? 0 : _some(leanString(path))),
    21 => (15, path == null ? 0 : _some(leanString(path))),
    _ => (18, null),
  };
  if (file == null) {
    return LeanCtor(18, [
      leanString(path == null ? message : '$path: $message'),
    ]);
  }
  final error = LeanCtor(tag, [file, leanString(message)], 4);
  setUint32(error, 16, code);
  return error;
}

/// The result of an `EIO` action, whose constructors are `ok` and `error`.
Object? _try(Object? Function() action, [String? path]) {
  try {
    return LeanCtor(0, [action()]);
  } on FileSystemException catch (e) {
    return LeanCtor(1, [_error(e.message, e.osError, path)]);
  } on StdinException catch (e) {
    return LeanCtor(1, [_error(e.message, e.osError, path)]);
  } on StdoutException catch (e) {
    return LeanCtor(1, [_error(e.message, e.osError, path)]);
  } on IOException catch (e) {
    return LeanCtor(1, [_error('$e', null, path)]);
  } on _UserError catch (e) {
    return LeanCtor(1, [
      LeanCtor(18, [leanString(e.message)]),
    ]);
  }
}

final Stopwatch _clock = Stopwatch()..start();

Object? lean_io_mono_ms_now() => _clock.elapsedMilliseconds;
Object? lean_io_mono_nanos_now() => _clock.elapsedMicroseconds * 1000;

Object? lean_io_getenv(Object? name) {
  final value = Platform.environment[dartString(name)];
  return value == null ? 0 : _some(leanString(value));
}

Object? _time(DateTime time) {
  final micros = time.microsecondsSinceEpoch;
  final rest = micros % 1000000;
  final result = LeanCtor(0, [(micros - rest) ~/ 1000000], 4);
  setUint32(result, 8, rest * 1000);
  return result;
}

Object? lean_io_metadata(Object? name) {
  final path = dartString(name);
  return _try(() {
    final stat = FileStat.statSync(path);
    final type = stat.type;
    if (type == FileSystemEntityType.notFound) {
      throw FileSystemException(
        '',
        path,
        const OSError('No such file or directory', 2),
      );
    }
    final result = LeanCtor(0, [
      _time(stat.accessed),
      _time(stat.modified),
    ], 17);
    setUint64(result, 16, stat.size);
    // Dart does not report the number of links.
    setUint64(result, 24, 1);
    // The order of IO.FS.FileType: dir, file, symlink and other.
    setUint8(result, 32, switch (type) {
      FileSystemEntityType.directory => 0,
      FileSystemEntityType.file => 1,
      FileSystemEntityType.link => 2,
      _ => 3,
    });
    return result;
  }, path);
}

RandomAccessFile _openFile(String path, int mode) {
  final file = File(path);
  // The order of IO.FS.Mode: read, write, writeNew, readWrite and append.
  switch (mode) {
    case 0:
      return file.openSync();
    case 1:
      return file.openSync(mode: FileMode.writeOnly);
    case 2:
      file.createSync(exclusive: true);
      return file.openSync(mode: FileMode.writeOnly);
    case 3:
      // The mode append creates a missing file, so this call reports it first.
      file.openSync().closeSync();
      return file.openSync(mode: FileMode.append)..setPositionSync(0);
    default:
      return file.openSync(mode: FileMode.writeOnlyAppend);
  }
}

Object? lean_io_prim_handle_mk(Object? name, int mode) {
  final path = dartString(name);
  return _try(
    // The mode readWrite also opens the file with FileMode.append, but writes at its position.
    () => LeanHandle(_openFile(path, mode), append: mode == 4),
    path,
  );
}

RandomAccessFile _file(Object? handle) => (handle as LeanHandle).file;

/// Reads until [size] bytes or the end of the file, as `fread` does.
Object? _read(int size, Uint8List Function(int count) next) {
  if (size == 0) throw const _UserError('the size must be positive');
  final result = LeanByteArray(Uint8List(0));
  // A size of 2^63 or more is negative here, and no file ends after it.
  while (size < 0 || result.size < size) {
    final rest = size - result.size;
    final chunk = next(size < 0 || rest > 65536 ? 65536 : rest);
    if (chunk.isEmpty) break;
    final at = result.extend(chunk.length);
    result.data.setRange(at, at + chunk.length, chunk);
  }
  return result;
}

/// Reads bytes until a line feed or the end of the file, where [next] returns -1.
Object? _line(int Function() next) {
  final line = LeanByteArray(Uint8List(0));
  while (true) {
    final byte = next();
    if (byte < 0) break;
    final at = line.extend(1);
    line.data[at] = byte;
    if (byte == 0x0A) break;
  }
  final bytes = Uint8List.fromList(line.bytes);
  if (invalidUtf8Offset(bytes) >= 0) throw const _UserError('invalid UTF-8');
  return stringFromUtf8(bytes);
}

Object? _write(Object? handle, LeanBytes data) {
  final LeanHandle(:file, :append) = handle as LeanHandle;
  // A rewind or another handle can have left the position before the end.
  if (append) file.setPositionSync(file.lengthSync());
  file.writeFromSync(data.data, 0, data.size);
  return 0;
}

Object? lean_io_prim_handle_flush(Object? h) => _try(() {
  _file(h).flushSync();
  return 0;
});
Object? lean_io_prim_handle_read(Object? h, int size) =>
    _try(() => _read(size, _file(h).readSync));
Object? lean_io_prim_handle_get_line(Object? h) =>
    _try(() => _line(_file(h).readByteSync));
Object? lean_io_prim_handle_write(Object? h, Object? data) =>
    _try(() => _write(h, data as LeanByteArray));
Object? lean_io_prim_handle_put_str(Object? h, Object? s) =>
    _try(() => _write(h, s as LeanString));
Object? lean_io_prim_handle_rewind(Object? h) => _try(() {
  _file(h).setPositionSync(0);
  return 0;
});
Object? lean_io_prim_handle_truncate(Object? h) => _try(() {
  final file = _file(h);
  file.truncateSync(file.positionSync());
  return 0;
});

// The captured argument of a method of a stream is 0 for stdin, 1 for stdout and 2 for stderr.
Object? _streamFlush(List<Object?> args) => _try(() => 0);

Object? _streamRead(List<Object?> args) => _try(() {
  if (args[0] != 0) throw const _UserError('the stream is not readable');
  return _read(args[1] as int, (count) {
    final bytes = <int>[];
    while (bytes.length < count) {
      final byte = stdin.readByteSync();
      if (byte < 0) break;
      bytes.add(byte);
    }
    return Uint8List.fromList(bytes);
  });
});

Object? _streamGetLine(List<Object?> args) => _try(() {
  if (args[0] != 0) throw const _UserError('the stream is not readable');
  return _line(stdin.readByteSync);
});

/// The methods `write` and `putStr`.
Object? _streamWrite(List<Object?> args) {
  final result = _try(() {
    if (args[0] == 0) throw const _UserError('the stream is not writable');
    // The bytes can change after the call.
    final bytes = Uint8List.fromList((args[1] as LeanBytes).bytes);
    (args[0] == 1 ? stdout : stderr).add(bytes);
    return 0;
  });
  dec(args[1]);
  return result;
}

Object? _streamIsTty(List<Object?> args) =>
    switch (args[0]) {
      0 => stdin.hasTerminal,
      1 => stdout.hasTerminal,
      _ => stderr.hasTerminal,
    }
    ? 1
    : 0;

// The fields of IO.FS.Stream: flush, read, write, getLine, putStr and isTty. The last argument of
// each method is the state of the world.
Object? _stream(int which) => LeanCtor(0, [
  LeanClosure(_streamFlush, 2, [which]),
  LeanClosure(_streamRead, 3, [which]),
  LeanClosure(_streamWrite, 3, [which]),
  LeanClosure(_streamGetLine, 2, [which]),
  LeanClosure(_streamWrite, 3, [which]),
  LeanClosure(_streamIsTty, 2, [which]),
]);

Object? lean_get_stdin() => _stream(0);
Object? lean_get_stdout() => _stream(1);
Object? lean_get_stderr() => _stream(2);
