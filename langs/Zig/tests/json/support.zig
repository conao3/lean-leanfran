//! What the tests of conversions and JSON share.

const std = @import("std");
const lf = @import("leanfran");
const types = @import("types.zig");
const testing = std.testing;
const Desc = lf.Desc;

pub const big_nat: lf.Nat = .{ .big_limbs = &.{ 0, 0, 5 } };
pub const big_int: lf.Int = .{ .negative = true, .big_limbs = &.{1 << 63 | 1} };
pub const row: types.Row = .{ .label = "\u{1F34E}\x00\"\\\n", .active = true, .count = big_nat, .delta = big_int };

const one: types.Expr = .{ .lit = .{ .n = .fromI64(1) } };
const neg: types.Expr = .{ .neg = .{ .e = &one } };
/// Two fields point to the same value, which is no cycle.
pub const expr: types.Expr = .{ .call = .{ .name = "f", .args = &.{
    .{ .add = .{ .l = &neg, .r = &neg } },
    .{ .call = .{ .name = "", .args = &.{} } },
    one,
} } };

pub const packet: types.Packet = .{
    .data = .{ .data = &.{ 0, 255 } },
    .tree = .{ .branch = .{ .children = &.{ .{ .leaf = .{ .data = .{ .data = &.{255} } } }, .{ .branch = .{ .children = &.{} } } } } },
    .color = .green,
    .nested = &.{ null, @as(?lf.Bytes, null), @as(?lf.Bytes, .{ .data = "x" }) },
    .unit = {},
    .pair = .{ .{ .data = "" }, .{ .ok = .{ .data = "ok" } } },
    .small = .{ .value = .fromU64(1) },
};

pub const mixed: types.Mixed = .{
    .obj = .fromU64(5),
    .size = std.math.maxInt(usize),
    .idx = std.math.minInt(isize),
    .f = -0.0,
    .f32_ = 0.1,
    .flag = true,
    .cp = @fromBackingInt(0x1F34E),
    .signed = -128,
};

/// Calls `f` with a type, a descriptor and a value of every shape.
pub fn forAll(comptime f: anytype, args: anytype) !void {
    try one_(f, args, types.Row, row);
    try one_(f, args, types.Choice, .empty);
    try one_(f, args, types.Choice, .{ .row = .{ .value = row } });
    try one_(f, args, types.DirectChoice, .{ .row = row });
    try one_(f, args, types.Ticket, .{ .count = .fromU64(2), .label = "\u{E9}\u{732B}\u{1F331}" });
    for ([_]??u64{ null, @as(?u64, null), 0, std.math.maxInt(u64) }) |x| {
        try one_(f, args, types.Patch, .{ .value = x });
        try one_(f, args, ??u64, x);
    }
    try one_(f, args, ?void, null);
    try one_(f, args, ?void, {});
    try one_(f, args, void, {});
    try one_(f, args, lf.Fin(256), .{ .value = 255 });
    try one_(f, args, lf.Fin(std.math.maxInt(u64)), .{ .value = std.math.maxInt(u64) - 1 });
    try one_(f, args, lf.Bytes, .{ .data = &.{ 0, 255, 1, 2 } });
    try one_(f, args, lf.Bytes, .{ .data = "" });
    for ([_]u21{ 0, 'a', 0xD7FF, 0xE000, 0x10FFFF }) |c| try one_(f, args, lf.Char, try .init(c));
    for ([_]lf.Nat{ .{}, .fromU64(std.math.maxInt(u64)), big_nat }) |n| try one_(f, args, lf.Nat, n);
    for ([_]lf.Int{ .{}, .fromI64(std.math.minInt(i64)), .fromI64(std.math.maxInt(i64)), big_int, .{ .big_limbs = &.{1 << 63} } }) |n|
        try one_(f, args, lf.Int, n);
    inline for (.{ u8, u16, u32, u64, usize, i8, i16, i32, i64, isize }) |I| {
        try one_(f, args, I, std.math.minInt(I));
        try one_(f, args, I, std.math.maxInt(I));
    }
    try one_(f, args, bool, true);
    try one_(f, args, bool, false);
    try one_(f, args, struct { u8, u64 }, .{ 1, 2 });
    // A longer tuple is `UInt8 × Int8 × UInt64 × Int64`.
    try one_(f, args, struct { u8, i8, u64, i64 }, .{ 255, -128, 3, std.math.minInt(i64) });
    try one_(f, args, lf.Except([]const u8, u64), .{ .err = "e" });
    try one_(f, args, lf.Except([]const u8, u64), .{ .ok = 1 << 63 });
    try one_(f, args, []const []const u8, &.{ "", "a", "\u{732B}" });
    try one_(f, args, types.Expr, expr);
    try one_(f, args, types.Forest, .{ .more = .{ .grove = &.{
        .trees = .fromU64(3),
        .next = .{ .more = .{ .grove = &.{ .trees = .{}, .next = .empty } } },
    } } });
    try one_(f, args, types.Packet, packet);
    try one_(f, args, types.Color, .red);
    try one_(f, args, types.Mixed, mixed);
    try one_(f, args, types.Limits, .{
        .json_schema = 3,
        .to_json = "\u{732B}",
        .from_json = &.{ .fromU64(1), .fromU64(2) },
        .xs = &.{true},
        .big = .{ .big_limbs = &.{ 0, 1 } },
        .inline_value = .fromU64(3),
    });
    for ([_]f64{ 0, -0.0, 1, 0.1, 1e15, 1e16, 1e-5, 9.99e-6, std.math.floatMax(f64), -std.math.floatTrueMin(f64) }) |x| try one_(f, args, f64, x);
    for ([_]f32{ 0, -0.0, 1, 0.1, 16777216, std.math.floatMax(f32), std.math.floatTrueMin(f32) }) |x| try one_(f, args, f32, x);
    // The same Zig type with other descriptors.
    try f(args, []const u8, Desc{ .array = &.uint8 }, @as([]const u8, "\xff\x00"));
    try f(args, []const u8, Desc{ .list = &.uint8 }, @as([]const u8, "\xff\x00"));
    try f(args, []const ?u8, Desc{ .list = &.{ .option = &.uint8 } }, @as([]const ?u8, &.{ null, 255 }));
    try f(args, []const u64, Desc{ .list = &.uint64 }, @as([]const u64, &.{ 1 << 63, 0 }));
    try f(args, lf.Nat, types.small, lf.Nat.fromU64(4));
}

fn one_(comptime f: anytype, args: anytype, comptime T: type, value: T) !void {
    try f(args, T, comptime lf.defaultDesc(T), value);
}

/// Compares two values by what they point to.
pub fn expectSame(comptime T: type, a: T, b: T) error{ TestExpectedEqual, TestUnexpectedResult }!void {
    if (T == lf.Nat or T == lf.Int) {
        try testing.expect(a.eql(b));
        return testing.expectEqual(a.big_limbs == null, b.big_limbs == null);
    }
    switch (@typeInfo(T)) {
        .float => |x| {
            const I = @Int(.unsigned, x.bits);
            try testing.expectEqual(@as(I, @bitCast(a)), @as(I, @bitCast(b)));
        },
        .pointer => |p| if (p.size == .one) try expectSame(p.child, a.*, b.*) else {
            try testing.expectEqual(a.len, b.len);
            for (a, b) |x, y| try expectSame(p.child, x, y);
        },
        .optional => |o| {
            try testing.expectEqual(a == null, b == null);
            if (a) |x| try expectSame(o.child, x, b.?);
        },
        .@"struct" => |s| inline for (s.field_names, s.field_types) |name, F| {
            try expectSame(F, @field(a, name), @field(b, name));
        },
        .@"union" => |u| {
            try testing.expectEqual(std.meta.activeTag(a), std.meta.activeTag(b));
            inline for (u.field_names, u.field_types) |name, F| {
                if (a == @field(std.meta.Tag(T), name)) try expectSame(F, @field(a, name), @field(b, name));
            }
        },
        else => try testing.expectEqual(a, b),
    }
}

/// Every way into Lean rejects `value` at `path`.
pub fn expectInvalid(path: []const u8, comptime desc: Desc, value: anytype) !void {
    var d: lf.Diagnostics = .{};
    const cx: lf.Call = .{ .gpa = testing.allocator, .diag = &d };
    try testing.expectError(error.Invalid, lf.validateWith(cx, desc, value));
    try testing.expectEqualStrings(path, d.path());
    try testing.expect(d.message().len > 0);
    d.clear();
    try testing.expectError(error.Invalid, lf.toJsonWith(cx, desc, value));
    try testing.expectEqualStrings(path, d.path());
    d.clear();
    var h: lf.rt.Heap = .init(cx);
    defer h.deinit();
    var p: lf.PathBuf = .init();
    try testing.expectError(error.Invalid, lf.toLean(&h, desc, value, &p));
    try testing.expectEqualStrings(path, d.path());
}

pub fn expectInvalidJson(comptime T: type, path: []const u8, text: []const u8) !void {
    return expectInvalidJsonWith(T, comptime lf.defaultDesc(T), path, text);
}

pub fn expectInvalidJsonWith(comptime T: type, comptime desc: Desc, path: []const u8, text: []const u8) !void {
    var d: lf.Diagnostics = .{};
    const cx: lf.Call = .{ .gpa = testing.allocator, .diag = &d };
    if (lf.fromJsonWith(T, desc, cx, text)) |x| {
        lf.free(testing.allocator, x);
        std.debug.print("accepted {s}\n", .{text[0..@min(text.len, 200)]});
        return error.TestExpectedError;
    } else |err| try testing.expectEqual(error.Invalid, err);
    try testing.expectEqualStrings(path, d.path());
    try testing.expect(d.message().len > 0);
}

/// Reads and writes `text` and compares the result with `expected`.
pub fn expectJson(comptime T: type, expected: []const u8, text: []const u8) !void {
    const cx: lf.Call = .{ .gpa = testing.allocator };
    const x = try lf.fromJson(T, cx, text);
    defer lf.free(testing.allocator, x);
    const out = try lf.toJson(cx, x);
    defer lf.free(testing.allocator, out);
    try testing.expectEqualStrings(expected, out);
}
