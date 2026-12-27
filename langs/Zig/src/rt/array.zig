//! `Array`, `ByteArray` and `FloatArray`. An array with one reference is changed in place. The
//! functions that return a changed array consume it.

const std = @import("std");
const lf = @import("../leanfran.zig");
const value = @import("value.zig");
const object = @import("object.zig");
const bigint = @import("bigint.zig");
const string = @import("string.zig");
const Heap = @import("heap.zig").Heap;

const Error = lf.Error;
const V = value.V;
const Array = object.Array;
const SArray = object.SArray;
const box = value.box;
const unbox = value.unbox;
const isScalar = value.isScalar;
const isExclusive = object.isExclusive;

const out_of_bounds = "Error: index out of bounds";

// Arrays of objects

inline fn arr(v: V) *align(8) Array {
    std.debug.assert(value.ptr(v).tag == object.tag_array);
    return object.as(Array, v);
}

inline fn data(v: V) [*]V {
    return object.tail(Array, v);
}

/// The elements of `v`.
pub inline fn items(v: V) []V {
    return data(v)[0..arr(v).size];
}

/// An array whose `size` elements the caller must set before the next allocation or `dec`.
pub fn lean_alloc_array(h: *Heap, size: usize, capacity: usize) Error!V {
    const words = std.math.mul(usize, capacity, 8) catch return error.OutOfMemory;
    const p = try h.alloc(std.math.add(usize, words, @sizeOf(Array)) catch return error.OutOfMemory);
    object.setHeader(p, object.tag_array, 0, 0);
    const v = value.fromPtr(p);
    arr(v).size = size;
    arr(v).capacity = capacity;
    return v;
}

/// An array of the owned `elems`.
pub fn mkArray(h: *Heap, elems: []const V) Error!V {
    const r = try lean_alloc_array(h, elems.len, elems.len);
    @memcpy(data(r)[0..elems.len], elems);
    return r;
}

pub fn lean_mk_empty_array(h: *Heap) Error!V {
    return lean_alloc_array(h, 0, 0);
}

/// Borrows `capacity`.
pub fn lean_mk_empty_array_with_capacity(h: *Heap, capacity: V) Error!V {
    return lean_alloc_array(h, 0, bigint.natToUsize(capacity) orelse return error.OutOfMemory);
}

/// `Array.replicate`; consumes both arguments.
pub fn lean_mk_array(h: *Heap, n: V, v: V) Error!V {
    const size = bigint.natToUsize(n) orelse return error.OutOfMemory;
    const r = try lean_alloc_array(h, size, size);
    @memset(items(r), v);
    if (size == 0) h.dec(v) else object.lean_inc_n(v, size - 1);
    h.dec(n);
    return r;
}

/// A copy of the owned `a` with one reference and room for `capacity` elements.
fn copyTo(h: *Heap, a: V, capacity: usize) Error!V {
    const old = items(a);
    const r = try lean_alloc_array(h, old.len, capacity);
    @memcpy(data(r)[0..old.len], old);
    if (isExclusive(a)) {
        h.free(value.ptr(a));
    } else {
        for (old) |x| object.lean_inc(x);
        h.dec(a);
    }
    return r;
}

/// `a` itself if nothing else refers to it, or a copy.
pub fn lean_ensure_exclusive_array(h: *Heap, a: V) Error!V {
    return if (isExclusive(a)) a else copyTo(h, a, arr(a).capacity);
}

pub fn lean_array_push(h: *Heap, a: V, v: V) Error!V {
    const size = arr(a).size;
    const capacity = arr(a).capacity;
    const r = if (size == capacity)
        try copyTo(h, a, std.math.mul(usize, capacity + 1, 2) catch return error.OutOfMemory)
    else
        try lean_ensure_exclusive_array(h, a);
    data(r)[size] = v;
    arr(r).size = size + 1;
    return r;
}

pub fn lean_array_pop(h: *Heap, a: V) Error!V {
    const r = try lean_ensure_exclusive_array(h, a);
    const size = arr(r).size;
    if (size == 0) return r;
    arr(r).size = size - 1;
    h.dec(data(r)[size - 1]);
    return r;
}

pub inline fn lean_array_size(a: V) usize {
    return arr(a).size;
}

pub inline fn lean_array_get_size(a: V) V {
    return box(arr(a).size);
}

/// `Array.size` of an owned array.
pub fn lean_array_sz(h: *Heap, a: V) V {
    const n = box(arr(a).size);
    h.dec(a);
    return n;
}

/// The element `i` as a new reference.
pub inline fn lean_array_uget(a: V, i: usize) V {
    const v = items(a)[i];
    object.lean_inc(v);
    return v;
}

pub inline fn lean_array_uget_borrowed(a: V, i: usize) V {
    return items(a)[i];
}

pub inline fn lean_array_fget(a: V, i: V) V {
    return lean_array_uget(a, unbox(i));
}

pub inline fn lean_array_fget_borrowed(a: V, i: V) V {
    return items(a)[unbox(i)];
}

inline fn inBounds(a: V, i: V) bool {
    return isScalar(i) and unbox(i) < arr(a).size;
}

/// `a[i]!`; borrows its arguments and returns a new reference.
pub fn lean_array_get(h: *Heap, default: V, a: V, i: V) Error!V {
    const v = try lean_array_get_borrowed(h, default, a, i);
    object.lean_inc(v);
    return v;
}

pub fn lean_array_get_borrowed(h: *Heap, default: V, a: V, i: V) Error!V {
    if (inBounds(a, i)) return items(a)[unbox(i)];
    h.recordPanic(out_of_bounds);
    return if (h.on_panic == .fail) error.LeanPanic else default;
}

pub fn lean_array_uset(h: *Heap, a: V, i: usize, v: V) Error!V {
    const r = try lean_ensure_exclusive_array(h, a);
    const old = items(r)[i];
    items(r)[i] = v;
    h.dec(old);
    return r;
}

/// Borrows `i`.
pub fn lean_array_fset(h: *Heap, a: V, i: V, v: V) Error!V {
    return lean_array_uset(h, a, unbox(i), v);
}

/// `Array.set!`; borrows `i`.
pub fn lean_array_set(h: *Heap, a: V, i: V, v: V) Error!V {
    if (inBounds(a, i)) return lean_array_uset(h, a, unbox(i), v);
    h.recordPanic(out_of_bounds);
    if (h.on_panic == .fail) return error.LeanPanic;
    h.dec(v);
    return a;
}

pub fn lean_array_uswap(h: *Heap, a: V, i: usize, j: usize) Error!V {
    const r = try lean_ensure_exclusive_array(h, a);
    std.mem.swap(V, &items(r)[i], &items(r)[j]);
    return r;
}

/// Borrows the indices.
pub fn lean_array_fswap(h: *Heap, a: V, i: V, j: V) Error!V {
    return lean_array_uswap(h, a, unbox(i), unbox(j));
}

/// Leaves the array alone if an index is out of bounds. Borrows the indices.
pub fn lean_array_swap(h: *Heap, a: V, i: V, j: V) Error!V {
    return if (inBounds(a, i) and inBounds(a, j)) lean_array_fswap(h, a, i, j) else a;
}

/// `List.toArray`; consumes the list.
pub fn lean_array_mk(h: *Heap, list: V) Error!V {
    var n: usize = 0;
    var l = list;
    while (!isScalar(l)) : (l = object.lean_ctor_get(l, 1)) n += 1;
    const r = try lean_alloc_array(h, n, n);
    l = list;
    for (items(r)) |*slot| {
        slot.* = object.lean_ctor_get(l, 0);
        object.lean_inc(slot.*);
        l = object.lean_ctor_get(l, 1);
    }
    h.dec(list);
    return r;
}

/// `Array.toList`; consumes the array.
pub fn lean_array_to_list(h: *Heap, a: V) Error!V {
    var list = box(0);
    var i = arr(a).size;
    while (i > 0) {
        i -= 1;
        const x = lean_array_uget(a, i);
        list = try object.ctor(h, 1, &.{ x, list });
    }
    h.dec(a);
    return list;
}

// Scalar arrays

inline fn sarr(v: V) *align(8) SArray {
    std.debug.assert(value.ptr(v).tag == object.tag_scalar_array);
    return object.as(SArray, v);
}

inline fn sdata(v: V) [*]align(8) u8 {
    return object.tailBytes(SArray, v);
}

/// The bytes of all elements of `v`.
pub inline fn sarrayBytes(v: V) []u8 {
    return sdata(v)[0 .. sarr(v).size * value.ptr(v).other];
}

/// A scalar array whose elements are not set.
pub fn lean_alloc_sarray(h: *Heap, elem_size: u8, size: usize, capacity: usize) Error!V {
    const len = std.math.mul(usize, capacity, elem_size) catch return error.OutOfMemory;
    const p = try h.alloc(std.math.add(usize, len, @sizeOf(SArray)) catch return error.OutOfMemory);
    object.setHeader(p, object.tag_scalar_array, elem_size, 0);
    const v = value.fromPtr(p);
    sarr(v).size = size;
    sarr(v).capacity = capacity;
    return v;
}

/// A `ByteArray` with a copy of `text`.
pub fn mkBytes(h: *Heap, text: []const u8) Error!V {
    const r = try lean_alloc_sarray(h, 1, text.len, text.len);
    @memcpy(sarrayBytes(r), text);
    return r;
}

/// Sets the size of an array with one reference, within its capacity.
pub fn setSize(a: V, size: usize) void {
    std.debug.assert(size <= sarr(a).capacity);
    sarr(a).size = size;
}

/// The owned `a`, or a copy, with one reference and room for `capacity` elements.
fn scalarRoom(h: *Heap, a: V, capacity: usize, exact: bool) Error!V {
    const old = sarr(a);
    if (isExclusive(a) and capacity <= old.capacity) return a;
    const grown = if (capacity <= old.capacity) old.capacity else if (exact) capacity else @max(capacity, 2 * old.capacity);
    const r = try lean_alloc_sarray(h, old.header.other, old.size, grown);
    @memcpy(sarrayBytes(r), sarrayBytes(a));
    h.dec(a);
    return r;
}

fn scalarPush(h: *Heap, comptime T: type, a: V, x: T) Error!V {
    const size = sarr(a).size;
    const r = try scalarRoom(h, a, size + 1, false);
    sarr(r).size = size + 1;
    scalars(T, r)[size] = x;
    return r;
}

inline fn scalars(comptime T: type, a: V) []T {
    std.debug.assert(value.ptr(a).other == @sizeOf(T));
    const p: [*]T = @ptrCast(@alignCast(sdata(a)));
    return p[0..sarr(a).size];
}

fn scalarGet(comptime T: type, a: V, i: V) T {
    return if (isScalar(i) and unbox(i) < sarr(a).size) scalars(T, a)[unbox(i)] else 0;
}

fn scalarSet(h: *Heap, comptime T: type, a: V, i: usize, x: T) Error!V {
    const r = try scalarRoom(h, a, sarr(a).size, false);
    scalars(T, r)[i] = x;
    return r;
}

fn scalarSetChecked(h: *Heap, comptime T: type, a: V, i: V, x: T) Error!V {
    return if (isScalar(i) and unbox(i) < sarr(a).size) scalarSet(h, T, a, unbox(i), x) else a;
}

fn scalarEmpty(h: *Heap, comptime T: type, capacity: V) Error!V {
    return lean_alloc_sarray(h, @sizeOf(T), 0, bigint.natToUsize(capacity) orelse return error.OutOfMemory);
}

pub inline fn lean_sarray_size(a: V) usize {
    return sarr(a).size;
}

pub fn lean_sarray_dec_eq(a: V, b: V) u8 {
    return @intFromBool(a == b or std.mem.eql(u8, sarrayBytes(a), sarrayBytes(b)));
}

// ByteArray

/// `ByteArray.mk`; consumes the array of bytes.
pub fn lean_byte_array_mk(h: *Heap, a: V) Error!V {
    const r = try lean_alloc_sarray(h, 1, arr(a).size, arr(a).size);
    for (sarrayBytes(r), items(a)) |*b, x| b.* = @truncate(unbox(x));
    h.dec(a);
    return r;
}

/// `ByteArray.data`; consumes the byte array.
pub fn lean_byte_array_data(h: *Heap, a: V) Error!V {
    const r = try lean_alloc_array(h, sarr(a).size, sarr(a).size);
    for (items(r), sarrayBytes(a)) |*x, b| x.* = box(b);
    h.dec(a);
    return r;
}

/// Borrows `capacity`.
pub fn lean_mk_empty_byte_array(h: *Heap, capacity: V) Error!V {
    return scalarEmpty(h, u8, capacity);
}
/// `compare` as the index of the constructor of `Ordering`.
pub fn lean_byte_array_compare(a: V, b: V) u8 {
    return string.ordering(sarrayBytes(a), sarrayBytes(b));
}
pub fn lean_byte_array_dec_lt(a: V, b: V) u8 {
    return @intFromBool(lean_byte_array_compare(a, b) == 0);
}
pub inline fn lean_byte_array_size(a: V) V {
    return box(sarr(a).size);
}
pub inline fn lean_byte_array_uget(a: V, i: usize) u8 {
    return scalars(u8, a)[i];
}
pub inline fn lean_byte_array_fget(a: V, i: V) u8 {
    return scalars(u8, a)[unbox(i)];
}
/// `ByteArray.get!`: 0 out of bounds.
pub fn lean_byte_array_get(a: V, i: V) u8 {
    return scalarGet(u8, a, i);
}
pub fn lean_byte_array_push(h: *Heap, a: V, x: u8) Error!V {
    return scalarPush(h, u8, a, x);
}
pub fn lean_byte_array_uset(h: *Heap, a: V, i: usize, x: u8) Error!V {
    return scalarSet(h, u8, a, i, x);
}
pub fn lean_byte_array_fset(h: *Heap, a: V, i: V, x: u8) Error!V {
    return scalarSet(h, u8, a, unbox(i), x);
}
/// `ByteArray.set!`: no change out of bounds.
pub fn lean_byte_array_set(h: *Heap, a: V, i: V, x: u8) Error!V {
    return scalarSetChecked(h, u8, a, i, x);
}
pub fn lean_byte_array_hash(a: V) u64 {
    return string.hashBytes(sarrayBytes(a), 11);
}

/// `ByteArray.copySlice src srcOff dest destOff len exact`; borrows `src` and consumes the rest.
pub fn lean_byte_array_copy_slice(h: *Heap, src: V, src_off: V, dest: V, dest_off: V, len: V, exact: u8) Error!V {
    const max = std.math.maxInt(usize);
    const from = bigint.natToUsize(src_off) orelse max;
    const wanted = bigint.natToUsize(len) orelse max;
    const old_size = sarr(dest).size;
    const to = @min(bigint.natToUsize(dest_off) orelse max, old_size);
    h.dec(src_off);
    h.dec(dest_off);
    h.dec(len);
    const src_size = sarr(src).size;
    if (from > src_size) return dest;
    const n = @min(wanted, src_size - from);
    const size = @max(old_size, to + n);
    // A `dest` that is `src` keeps its memory here unless `src` is still referenced elsewhere.
    const same = src == dest;
    const r = try scalarRoom(h, dest, size, exact != 0);
    sarr(r).size = size;
    const source = if (same) r else src;
    @memmove(sdata(r)[to..][0..n], sdata(source)[from..][0..n]);
    return r;
}

// FloatArray

/// `FloatArray.mk`; consumes the array of boxed floats.
pub fn lean_float_array_mk(h: *Heap, a: V) Error!V {
    const r = try lean_alloc_sarray(h, 8, arr(a).size, arr(a).size);
    for (scalars(f64, r), items(a)) |*x, v| x.* = object.lean_unbox_float(v);
    h.dec(a);
    return r;
}

/// `FloatArray.data`; consumes the float array.
pub fn lean_float_array_data(h: *Heap, a: V) Error!V {
    const r = try lean_alloc_array(h, 0, sarr(a).size);
    for (scalars(f64, a), 0..) |x, i| {
        data(r)[i] = try object.lean_box_float(h, x);
        arr(r).size = i + 1;
    }
    h.dec(a);
    return r;
}

/// Borrows `capacity`.
pub fn lean_mk_empty_float_array(h: *Heap, capacity: V) Error!V {
    return scalarEmpty(h, f64, capacity);
}
pub inline fn lean_float_array_size(a: V) V {
    return box(sarr(a).size);
}
pub inline fn lean_float_array_uget(a: V, i: usize) f64 {
    return scalars(f64, a)[i];
}
pub inline fn lean_float_array_fget(a: V, i: V) f64 {
    return scalars(f64, a)[unbox(i)];
}
pub fn lean_float_array_get(a: V, i: V) f64 {
    return scalarGet(f64, a, i);
}
pub fn lean_float_array_push(h: *Heap, a: V, x: f64) Error!V {
    return scalarPush(h, f64, a, x);
}
pub fn lean_float_array_uset(h: *Heap, a: V, i: usize, x: f64) Error!V {
    return scalarSet(h, f64, a, i, x);
}
pub fn lean_float_array_fset(h: *Heap, a: V, i: V, x: f64) Error!V {
    return scalarSet(h, f64, a, unbox(i), x);
}
pub fn lean_float_array_set(h: *Heap, a: V, i: V, x: f64) Error!V {
    return scalarSetChecked(h, f64, a, i, x);
}

test {
    std.testing.refAllDecls(@This());
}
