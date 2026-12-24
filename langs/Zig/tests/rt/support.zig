//! What the tests of the runtime share.

const std = @import("std");
const leanfran = @import("leanfran");
const rt = leanfran.rt;
const V = rt.V;
const Heap = rt.Heap;

pub const testing = std.testing;

/// A heap of the testing allocator, which reports memory that `deinit` leaves.
pub fn heap() Heap {
    return .init(.{ .gpa = testing.allocator });
}

pub fn ioHeap() Heap {
    return .initIo(.{ .gpa = testing.allocator, .io = testing.io });
}

/// The end of a successful call: no object is left.
pub fn finish(h: *Heap) !void {
    h.checkLiveZero();
    try testing.expectEqual(@as(usize, 0), h.live);
    h.deinit();
}

pub fn str(h: *Heap, text: []const u8) V {
    return rt.string.mk(h, text) catch unreachable;
}

pub fn nat(h: *Heap, text: []const u8) V {
    return rt.bigint.lean_cstr_to_nat(h, text) catch unreachable;
}

pub fn int(h: *Heap, text: []const u8) V {
    return rt.bigint.lean_cstr_to_int(h, text) catch unreachable;
}

/// Compares and drops a string.
pub fn expectStr(h: *Heap, expected: []const u8, v: V) !void {
    try testing.expectEqualStrings(expected, rt.string.bytes(v));
    h.dec(v);
}

pub fn expectNat(h: *Heap, expected: []const u8, v: V) !void {
    const s = try rt.bigint.lean_nat_to_string(h, v);
    h.dec(v);
    try expectStr(h, expected, s);
}

pub fn expectInt(h: *Heap, expected: []const u8, v: V) !void {
    const s = try rt.bigint.lean_int_to_string(h, v);
    h.dec(v);
    try expectStr(h, expected, s);
}

pub fn cons(h: *Heap, head: V, rest: V) leanfran.Error!V {
    return rt.object.ctor(h, 1, &.{ head, rest });
}
