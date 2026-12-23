//! The one-word Lean value: a tagged scalar `(n << 1) | 1` or a pointer to an object.

const std = @import("std");
const object = @import("object.zig");

/// A Lean value. Only the functions of this file convert it to or from an integer or a pointer.
pub const V = enum(usize) { _ };

/// The null word of an empty slot (an unevaluated thunk, a taken reference). It is no Lean value.
pub const none: V = @fromBackingInt(@intCast(0));

/// The scalar `n`; its top bit is lost, as in `lean_box`.
pub inline fn box(n: usize) V {
    return @fromBackingInt(@intCast((n << 1) | 1));
}

pub inline fn unbox(v: V) usize {
    return @backingInt(v) >> 1;
}

pub inline fn isScalar(v: V) bool {
    return @backingInt(v) & 1 == 1;
}

pub inline fn fromPtr(p: *align(8) object.Header) V {
    return @fromBackingInt(@intCast(@intFromPtr(p)));
}

pub inline fn ptr(v: V) *align(8) object.Header {
    std.debug.assert(!isScalar(v) and v != none);
    return @ptrFromInt(@backingInt(v));
}

test "box and unbox" {
    try std.testing.expectEqual(@as(usize, 42), unbox(box(42)));
    try std.testing.expect(isScalar(box(0)));
    try std.testing.expect(!isScalar(none));
    const max = std.math.maxInt(usize) >> 1;
    try std.testing.expectEqual(max, unbox(box(max)));
}
