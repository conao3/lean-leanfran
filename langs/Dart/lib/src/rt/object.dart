/// Lean objects, their reference counts, and closures.
///
/// A value of the IR type `object` is an `Object?`: a Dart `int` for a small number, a constructor
/// without fields or a boxed word, a `BigInt` for a large number, a `double` for a boxed float, or a
/// [LeanObj].
library;

import 'dart:typed_data';

import 'panic.dart';

/// A heap object. Dart's collector owns the memory. [rc] is Lean's reference count, which decides
/// when an object can be updated in place. An object with count 0 is persistent, and its graph is
/// immutable. A released object has the count -1, which the assertions of [inc] and [dec] report.
abstract class LeanObj {
  int rc = 1;

  /// Adds the objects that this object owns to [out].
  void children(List<Object?> out) {}

  /// Drops the owned values after the last [dec].
  void clear() {}
}

final List<Object?> _noFields = List<Object?>.empty();

/// A constructor with [fields] and the bytes of its scalar fields.
final class LeanCtor extends LeanObj {
  LeanCtor(this.tag, this.fields, [int scalarSize = 0])
    : scalars = scalarSize == 0 ? null : ByteData(scalarSize);

  int tag;
  List<Object?> fields;
  ByteData? scalars;

  @override
  void children(List<Object?> out) => out.addAll(fields);

  @override
  void clear() => fields = _noFields;
}

/// The code of a function that takes its arguments in a list. It returns a value or a [TailCall].
typedef LeanCode = Object? Function(List<Object?> args);

/// A function and the first of its [arity] arguments.
final class LeanClosure extends LeanObj {
  LeanClosure(this.code, this.arity, this.captured);

  final LeanCode code;
  final int arity;
  List<Object?> captured;

  @override
  void children(List<Object?> out) => out.addAll(captured);

  @override
  void clear() => captured = _noFields;
}

/// The call that replaces the frame of the function that returns it. [run] makes the call.
final class TailCall {
  TailCall(this.code, this.args);

  final LeanCode code;
  final List<Object?> args;
}

/// The mutable cell of an `ST.Ref`.
final class LeanRef extends LeanObj {
  LeanRef(this._value);

  Object? _value;
  bool _taken = false;

  Object? get value {
    if (_taken) throw const LeanPanicException('the reference has no value');
    return _value;
  }

  /// Stores [next], which the cell then owns, and returns the old value.
  Object? exchange(Object? next) {
    final old = _value;
    _value = rc == 0 ? persistent(next) : next;
    _taken = false;
    return old;
  }

  /// Moves the value out of the cell until the next [exchange].
  Object? take() {
    final old = value;
    _value = 0;
    _taken = true;
    return old;
  }

  @override
  void children(List<Object?> out) => out.add(_value);

  @override
  void clear() => _value = 0;
}

/// A thunk holds its closure until the first read, and the result after it.
final class LeanThunk extends LeanObj {
  LeanThunk(this._content, {required bool forced}) : _forced = forced;

  Object? _content;
  bool _forced;

  /// The result, which the thunk owns. An exception leaves the thunk unevaluated.
  Object? force() {
    if (_forced) return _content;
    final code = inc(_content);
    final result = apply(code, [0]);
    dec(_content);
    _content = rc == 0 ? persistent(result) : result;
    _forced = true;
    return _content;
  }

  @override
  void children(List<Object?> out) => out.add(_content);

  @override
  void clear() => _content = 0;
}

/// Adds [n] references to [x] and returns it.
@pragma('vm:prefer-inline')
Object? inc(Object? x, [int n = 1]) {
  if (x is LeanObj) {
    assert(x.rc >= 0, 'inc of a released object');
    if (x.rc != 0) x.rc += n;
  }
  return x;
}

/// Drops [n] references to [x]. The last one releases the object.
@pragma('vm:prefer-inline')
void dec(Object? x, [int n = 1]) {
  if (x is LeanObj) {
    assert(x.rc == 0 || x.rc >= n, 'dec of a released object');
    if (x.rc != 0 && (x.rc -= n) == 0) _release(x);
  }
}

/// Releases a graph with a worklist, so that a long list does not use the stack.
void _release(LeanObj root) {
  final pending = <Object?>[];
  var o = root;
  while (true) {
    o.rc = -1;
    o.children(pending);
    o.clear();
    LeanObj? next;
    while (next == null) {
      if (pending.isEmpty) return;
      final x = pending.removeLast();
      if (x is LeanObj) {
        assert(x.rc >= 0, 'an object owns a released object');
        if (x.rc != 0 && --x.rc == 0) next = x;
      }
    }
    o = next;
  }
}

/// Makes the graph of [x] immutable, for the value of a constant.
Object? persistent(Object? x) {
  final pending = <Object?>[x];
  while (pending.isNotEmpty) {
    final o = pending.removeLast();
    if (o is LeanObj && o.rc != 0) {
      assert(o.rc > 0, 'a persistent graph has a released object');
      o.rc = 0;
      o.children(pending);
    }
  }
  return x;
}

/// 1 unless [x] is an object with one reference.
@pragma('vm:prefer-inline')
int isShared(Object? x) => x is LeanObj && x.rc == 1 ? 0 : 1;

/// The constructor index of [x].
@pragma('vm:prefer-inline')
int tag(Object? x) => x is int ? x : (x as LeanCtor).tag;

Object? lean_obj_tag_nat(Object? x) => tag(x);

@pragma('vm:prefer-inline')
Object? proj(Object? x, int i) => (x as LeanCtor).fields[i];

@pragma('vm:prefer-inline')
void setField(Object? x, int i, Object? value) =>
    (x as LeanCtor).fields[i] = value;

void setTag(Object? x, int tag) => (x as LeanCtor).tag = tag;

/// Releases the [n] fields of an exclusive object and returns it for [reuse], or returns 0.
Object? reset(Object? x, int n) {
  if (x is! LeanCtor || x.rc != 1) {
    dec(x);
    return 0;
  }
  final fields = x.fields;
  for (var i = 0; i < n; i++) {
    dec(fields[i]);
  }
  x.fields = _noFields;
  return x;
}

/// A constructor in the memory of [token], which [reset] returned.
Object? reuse(
  Object? token,
  int tag,
  List<Object?> fields, [
  int scalarSize = 0,
]) {
  if (token is! LeanCtor) return LeanCtor(tag, fields, scalarSize);
  token.tag = tag;
  token.fields = fields;
  token.scalars = scalarSize == 0 ? null : ByteData(scalarSize);
  return token;
}

// The offset of a scalar field counts from the first field, and each object field takes 8 bytes.
int _at(LeanCtor x, int offset) => offset - 8 * x.fields.length;

int getUint8(Object? x, int offset) =>
    (x as LeanCtor).scalars!.getUint8(_at(x, offset));
int getUint16(Object? x, int offset) =>
    (x as LeanCtor).scalars!.getUint16(_at(x, offset), Endian.little);
int getUint32(Object? x, int offset) =>
    (x as LeanCtor).scalars!.getUint32(_at(x, offset), Endian.little);
int getUint64(Object? x, int offset) =>
    (x as LeanCtor).scalars!.getInt64(_at(x, offset), Endian.little);
double getFloat64(Object? x, int offset) =>
    (x as LeanCtor).scalars!.getFloat64(_at(x, offset), Endian.little);
double getFloat32(Object? x, int offset) =>
    (x as LeanCtor).scalars!.getFloat32(_at(x, offset), Endian.little);

void setUint8(Object? x, int offset, int value) =>
    (x as LeanCtor).scalars!.setUint8(_at(x, offset), value);
void setUint16(Object? x, int offset, int value) =>
    (x as LeanCtor).scalars!.setUint16(_at(x, offset), value, Endian.little);
void setUint32(Object? x, int offset, int value) =>
    (x as LeanCtor).scalars!.setUint32(_at(x, offset), value, Endian.little);
void setUint64(Object? x, int offset, int value) =>
    (x as LeanCtor).scalars!.setInt64(_at(x, offset), value, Endian.little);
void setFloat64(Object? x, int offset, double value) =>
    (x as LeanCtor).scalars!.setFloat64(_at(x, offset), value, Endian.little);
void setFloat32(Object? x, int offset, double value) =>
    (x as LeanCtor).scalars!.setFloat32(_at(x, offset), value, Endian.little);

/// Makes the tail calls that [step] asks for, in a loop, and returns the last value.
@pragma('vm:prefer-inline')
Object? run(Object? step) => step is TailCall ? _loop(step) : step;

Object? _loop(TailCall first) {
  Object? step = first;
  while (step is TailCall) {
    step = step.code(step.args);
  }
  return step;
}

/// Applies a closure and returns the last call instead of making it. Consumes [f] and [args].
Object? tailApply(Object? f, List<Object?> args) {
  var closure = f as LeanClosure;
  var rest = args;
  while (true) {
    final captured = closure.captured;
    final missing = closure.arity - captured.length;
    final taken = rest.length < missing ? rest.length : missing;
    if (closure.rc == 1) {
      // The arguments move out of the closure.
      closure.captured = _noFields;
    } else {
      for (final x in captured) {
        inc(x);
      }
    }
    final all = List<Object?>.filled(captured.length + taken, 0);
    all.setRange(0, captured.length, captured);
    all.setRange(captured.length, all.length, rest);
    final code = closure.code;
    final arity = closure.arity;
    dec(closure);
    if (taken < missing) return LeanClosure(code, arity, all);
    if (taken == rest.length) return TailCall(code, all);
    closure = run(code(all)) as LeanClosure;
    rest = rest.sublist(taken);
  }
}

/// Applies a closure. Consumes [f] and [args].
Object? apply(Object? f, List<Object?> args) => run(tailApply(f, args));

Object? lean_st_mk_ref(Object? value) => LeanRef(value);
Object? lean_st_ref_get(Object? r) => inc((r as LeanRef).value);
Object? lean_st_ref_swap(Object? r, Object? value) {
  final old = (r as LeanRef).value;
  r.exchange(value);
  return old;
}

Object? lean_st_ref_take(Object? r) => (r as LeanRef).take();
Object? lean_st_ref_put(Object? r, Object? value) {
  dec((r as LeanRef).exchange(value));
  return 0;
}

int lean_st_ref_ptr_eq(Object? a, Object? b) => identical(a, b) ? 1 : 0;

Object? lean_mk_thunk(Object? code) => LeanThunk(code, forced: false);
Object? lean_thunk_pure(Object? value) => LeanThunk(value, forced: true);
Object? lean_thunk_get_own(Object? t) => inc((t as LeanThunk).force());

Object? lean_void_mk(Object? x) => 0;
Object? lean_runtime_mark_persistent(Object? x) => persistent(x);
Object? lean_system_platform_nbits(Object? unit) => 64;
int lean_strict_and(int a, int b) => a & b;
int lean_strict_or(int a, int b) => a | b;
