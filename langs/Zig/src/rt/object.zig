//! Object layouts of `lean.h` on 64-bit machines, reference counts and constructor objects.
//!
//! `rc > 0` counts the references of an object that one call owns. `rc == 0` marks a persistent
//! object, which is never changed or freed. Objects are not shared between threads otherwise.

const std = @import("std");
const value = @import("value.zig");
const heap = @import("heap.zig");
const lf = @import("../leanfran.zig");

const V = value.V;
const none = value.none;
const Heap = heap.Heap;
const Error = lf.Error;
const box = value.box;
const unbox = value.unbox;
const isScalar = value.isScalar;
const ptr = value.ptr;

/// `lean_object`.
pub const Header = extern struct {
    rc: i32,
    /// Byte size of a constructor object.
    cs_sz: u16,
    /// Number of object fields of a constructor object, element size of a scalar array,
    /// sign of a big number, kind of a closure, or whether a persistent thunk panicked.
    other: u8,
    tag: u8,
};

pub const tag_ctor_max: u8 = 243;
pub const tag_closure: u8 = 245;
pub const tag_array: u8 = 246;
pub const tag_struct_array: u8 = 247;
pub const tag_scalar_array: u8 = 248;
pub const tag_string: u8 = 249;
pub const tag_mpz: u8 = 250;
pub const tag_thunk: u8 = 251;
pub const tag_task: u8 = 252;
pub const tag_ref: u8 = 253;
pub const tag_external: u8 = 254;

/// Reference count of a freed object in builds with safety checks.
const freed_rc: i32 = -0x5EAD_DEAD;

pub const Obj = *align(8) Header;

pub const Array = extern struct { header: Header align(8), size: usize, capacity: usize };
pub const SArray = extern struct { header: Header align(8), size: usize, capacity: usize };
/// `size` and `capacity` count the terminating NUL, `length` counts the code points.
pub const String = extern struct { header: Header align(8), size: usize, capacity: usize, length: usize };
pub const Closure = extern struct { header: Header align(8), fun: *const anyopaque, arity: u16, num_fixed: u16 };
/// A `Nat` or an `Int` outside the scalar range: `len` normalized limbs, negative if `other` is 1.
pub const Mpz = extern struct { header: Header align(8), len: u32, capacity: u32 };
/// Holds either a value or a closure, or neither while the closure runs.
pub const Thunk = extern struct { header: Header align(8), value: V, closure: V };
pub const Ref = extern struct { header: Header align(8), value: V };
pub const External = extern struct {
    header: Header align(8),
    class: *const ExternalClass,
    data: *anyopaque,
    prev: ?*External,
    next: ?*External,
};

pub const ExternalClass = struct {
    /// Releases `data`; runs once, on the last `dec` or in `Heap.deinit`.
    finalize: *const fn (h: *Heap, data: *anyopaque) void,
};

/// The object `v` as the layout `T`.
pub inline fn as(comptime T: type, v: V) *align(8) T {
    return @ptrCast(ptr(v));
}

/// The words that follow the layout `T`.
pub inline fn tail(comptime T: type, v: V) [*]V {
    const p: [*]align(8) u8 = @ptrCast(ptr(v));
    return @ptrCast(p + @sizeOf(T));
}

pub inline fn tailBytes(comptime T: type, v: V) [*]align(8) u8 {
    const p: [*]align(8) u8 = @ptrCast(ptr(v));
    return @alignCast(p + @sizeOf(T));
}

pub inline fn setHeader(p: Obj, tag: u8, other: u8, size: u16) void {
    p.* = .{ .rc = 1, .cs_sz = size, .other = other, .tag = tag };
}

/// The byte size of the memory block of `p`.
pub fn byteSize(p: Obj) usize {
    const v = value.fromPtr(p);
    return switch (p.tag) {
        0...tag_ctor_max => p.cs_sz,
        tag_closure => @sizeOf(Closure) + 8 * @as(usize, as(Closure, v).arity),
        tag_array => @sizeOf(Array) + 8 * as(Array, v).capacity,
        tag_scalar_array => @sizeOf(SArray) + @as(usize, p.other) * as(SArray, v).capacity,
        tag_string => @sizeOf(String) + as(String, v).capacity,
        tag_mpz => @sizeOf(Mpz) + 8 * @as(usize, as(Mpz, v).capacity),
        tag_thunk => @sizeOf(Thunk),
        tag_ref => @sizeOf(Ref),
        tag_external => @sizeOf(External),
        else => unreachable,
    };
}

/// The object fields of `p` that hold a reference. A thunk keeps its only one in the first slot
/// after this call.
pub fn children(p: Obj) []V {
    const v = value.fromPtr(p);
    switch (p.tag) {
        0...tag_ctor_max => return tail(Header, v)[0..p.other],
        tag_closure => return tail(Closure, v)[0..as(Closure, v).num_fixed],
        tag_array => return tail(Array, v)[0..as(Array, v).size],
        tag_thunk, tag_ref => {
            const slots = tail(Header, v);
            return slots[0..@intFromBool(slots[0] != none)];
        },
        else => return &.{},
    }
}

pub fn markFreed(p: Obj) void {
    p.rc = freed_rc;
}

// Reference counts

pub inline fn lean_inc(v: V) void {
    lean_inc_n(v, 1);
}

/// Adds `n` references. A count that would overflow makes the object persistent for its heap.
pub inline fn lean_inc_n(v: V, n: usize) void {
    if (isScalar(v)) return;
    const p = ptr(v);
    std.debug.assert(p.rc >= 0);
    if (p.rc == 0) return;
    const sum = @addWithOverflow(p.rc, std.math.cast(i32, n) orelse std.math.maxInt(i32));
    p.rc = if (sum[1] == 0) sum[0] else 0;
}

pub inline fn lean_dec(h: *Heap, v: V) void {
    h.dec(v);
}

pub inline fn isExclusive(v: V) bool {
    return !isScalar(v) and ptr(v).rc == 1;
}

pub inline fn lean_is_exclusive_obj(v: V) u8 {
    return @intFromBool(isExclusive(v));
}

pub inline fn lean_is_scalar(v: V) u8 {
    return @intFromBool(isScalar(v));
}

pub inline fn lean_ptr_addr(v: V) usize {
    return @backingInt(v);
}

pub inline fn lean_box(n: usize) V {
    return box(n);
}

pub inline fn lean_unbox(v: V) usize {
    return unbox(v);
}

pub inline fn lean_obj_tag(v: V) u32 {
    return if (isScalar(v)) @truncate(unbox(v)) else ptr(v).tag;
}

pub inline fn lean_obj_tag_nat(v: V) V {
    return box(lean_obj_tag(v));
}

// Constructor objects

/// A constructor object with `num_objs` object fields, which the caller must set before the next
/// allocation or `dec`, and a zeroed scalar area.
pub fn lean_alloc_ctor(h: *Heap, tag: u8, num_objs: u8, scalar_sz: usize) Error!V {
    std.debug.assert(tag <= tag_ctor_max);
    const objs_end = @sizeOf(Header) + 8 * @as(usize, num_objs);
    const size = @max(heap.min_object, std.mem.alignForward(usize, objs_end + scalar_sz, 8));
    const p = try h.alloc(size);
    setHeader(p, tag, num_objs, std.math.cast(u16, size) orelse return h.internalPanic("constructor object is too big"));
    const bytes: [*]u8 = @ptrCast(p);
    @memset(bytes[objs_end..size], 0);
    return value.fromPtr(p);
}

/// A constructor object with the owned `fields` and no scalars.
pub fn ctor(h: *Heap, tag: u8, fields: []const V) Error!V {
    const v = try lean_alloc_ctor(h, tag, @intCast(fields.len), 0);
    @memcpy(tail(Header, v)[0..fields.len], fields);
    return v;
}

pub inline fn lean_ctor_num_objs(v: V) usize {
    return ptr(v).other;
}

pub inline fn lean_ctor_get(v: V, i: usize) V {
    std.debug.assert(i < ptr(v).other);
    return tail(Header, v)[i];
}

pub inline fn lean_ctor_set(v: V, i: usize, x: V) void {
    std.debug.assert(i < ptr(v).other);
    tail(Header, v)[i] = x;
}

pub inline fn lean_ctor_set_tag(v: V, tag: u8) void {
    ptr(v).tag = tag;
}

/// Drops the field `i` and leaves a scalar in it.
pub inline fn lean_ctor_release(h: *Heap, v: V, i: usize) void {
    const slot = &tail(Header, v)[i];
    const old = slot.*;
    slot.* = box(0);
    h.dec(old);
}

/// Reads the scalar field `offset` bytes after the start of the object fields.
pub inline fn getScalar(comptime T: type, v: V, offset: usize) T {
    var x: T = undefined;
    @memcpy(std.mem.asBytes(&x), tailBytes(Header, v)[offset..][0..@sizeOf(T)]);
    return x;
}

pub inline fn setScalar(comptime T: type, v: V, offset: usize, x: T) void {
    @memcpy(tailBytes(Header, v)[offset..][0..@sizeOf(T)], std.mem.asBytes(&x));
}

pub inline fn lean_ctor_get_usize(v: V, i: usize) usize {
    return getScalar(usize, v, 8 * i);
}
pub inline fn lean_ctor_set_usize(v: V, i: usize, x: usize) void {
    setScalar(usize, v, 8 * i, x);
}
pub inline fn lean_ctor_get_uint8(v: V, offset: usize) u8 {
    return getScalar(u8, v, offset);
}
pub inline fn lean_ctor_set_uint8(v: V, offset: usize, x: u8) void {
    setScalar(u8, v, offset, x);
}
pub inline fn lean_ctor_get_uint16(v: V, offset: usize) u16 {
    return getScalar(u16, v, offset);
}
pub inline fn lean_ctor_set_uint16(v: V, offset: usize, x: u16) void {
    setScalar(u16, v, offset, x);
}
pub inline fn lean_ctor_get_uint32(v: V, offset: usize) u32 {
    return getScalar(u32, v, offset);
}
pub inline fn lean_ctor_set_uint32(v: V, offset: usize, x: u32) void {
    setScalar(u32, v, offset, x);
}
pub inline fn lean_ctor_get_uint64(v: V, offset: usize) u64 {
    return getScalar(u64, v, offset);
}
pub inline fn lean_ctor_set_uint64(v: V, offset: usize, x: u64) void {
    setScalar(u64, v, offset, x);
}
pub inline fn lean_ctor_get_float(v: V, offset: usize) f64 {
    return getScalar(f64, v, offset);
}
pub inline fn lean_ctor_set_float(v: V, offset: usize, x: f64) void {
    setScalar(f64, v, offset, x);
}
pub inline fn lean_ctor_get_float32(v: V, offset: usize) f32 {
    return getScalar(f32, v, offset);
}
pub inline fn lean_ctor_set_float32(v: V, offset: usize, x: f32) void {
    setScalar(f32, v, offset, x);
}

/// `reset` of the IR: the memory of `v` with its fields dropped when `v` is exclusive, otherwise
/// a scalar. Pass the result to `reuse` or to `lean_dec`.
pub fn reset(h: *Heap, v: V) V {
    if (isExclusive(v)) {
        for (0..lean_ctor_num_objs(v)) |i| lean_ctor_release(h, v, i);
        return v;
    }
    h.dec(v);
    return box(0);
}

/// `reuse` of the IR: the memory `mem` of a constructor of the same size, or a new object.
pub fn reuse(h: *Heap, mem: V, tag: u8, num_objs: u8, scalar_sz: usize) Error!V {
    if (isScalar(mem)) return lean_alloc_ctor(h, tag, num_objs, scalar_sz);
    std.debug.assert(ptr(mem).other == num_objs);
    ptr(mem).tag = tag;
    return mem;
}

// Boxed scalars that do not fit a tagged word

fn boxScalar(h: *Heap, comptime T: type, x: T) Error!V {
    const v = try lean_alloc_ctor(h, 0, 0, @sizeOf(T));
    setScalar(T, v, 0, x);
    return v;
}

pub inline fn lean_box_uint32(x: u32) V {
    return box(x);
}
pub inline fn lean_unbox_uint32(v: V) u32 {
    return @truncate(unbox(v));
}
pub fn lean_box_uint64(h: *Heap, x: u64) Error!V {
    return boxScalar(h, u64, x);
}
pub inline fn lean_unbox_uint64(v: V) u64 {
    return getScalar(u64, v, 0);
}
pub fn lean_box_usize(h: *Heap, x: usize) Error!V {
    return boxScalar(h, usize, x);
}
pub inline fn lean_unbox_usize(v: V) usize {
    return getScalar(usize, v, 0);
}
pub fn lean_box_float(h: *Heap, x: f64) Error!V {
    return boxScalar(h, f64, x);
}
pub inline fn lean_unbox_float(v: V) f64 {
    return getScalar(f64, v, 0);
}
pub fn lean_box_float32(h: *Heap, x: f32) Error!V {
    return boxScalar(h, f32, x);
}
pub inline fn lean_unbox_float32(v: V) f32 {
    return getScalar(f32, v, 0);
}

// External objects

/// An object that owns `data`. When the allocation fails, `data` still belongs to the caller.
pub fn allocExternal(h: *Heap, class: *const ExternalClass, data: *anyopaque) Error!V {
    const p = try h.alloc(@sizeOf(External));
    setHeader(p, tag_external, 0, 0);
    const v = value.fromPtr(p);
    const e = as(External, v);
    e.class = class;
    e.data = data;
    h.linkExternal(e);
    return v;
}

pub inline fn externalData(comptime T: type, v: V) *T {
    return @ptrCast(@alignCast(as(External, v).data));
}

// Small functions of the core library

pub inline fn lean_strict_or(a: u8, b: u8) u8 {
    return a | b;
}
pub inline fn lean_strict_and(a: u8, b: u8) u8 {
    return a & b;
}

/// `Lean.Name.beq`: `anonymous`, `str prefix s` (tag 1) and `num prefix n` (tag 2), each with its
/// hash as a scalar field.
pub fn lean_name_eq(a: V, b: V) u8 {
    var x = a;
    var y = b;
    while (x != y) {
        if (isScalar(x) or isScalar(y)) return 0;
        if (ptr(x).tag != ptr(y).tag) return 0;
        if (lean_ctor_get_uint64(x, 16) != lean_ctor_get_uint64(y, 16)) return 0;
        const same = if (ptr(x).tag == 1)
            @import("string.zig").lean_string_dec_eq(lean_ctor_get(x, 1), lean_ctor_get(y, 1))
        else
            @import("bigint.zig").lean_nat_dec_eq(lean_ctor_get(x, 1), lean_ctor_get(y, 1));
        if (same == 0) return 0;
        x = lean_ctor_get(x, 0);
        y = lean_ctor_get(y, 0);
    }
    return 1;
}

pub inline fn lean_system_platform_nbits(unit: V) V {
    _ = unit;
    return box(64);
}

test {
    std.testing.refAllDecls(@This());
    try std.testing.expectEqual(8, @sizeOf(Header));
    try std.testing.expectEqual(24, @sizeOf(Array));
    try std.testing.expectEqual(32, @sizeOf(String));
    try std.testing.expectEqual(24, @sizeOf(Closure));
    try std.testing.expectEqual(16, @sizeOf(Mpz));
}
