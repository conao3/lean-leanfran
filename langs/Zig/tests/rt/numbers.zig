//! Fixed-width integers, `Nat` and `Int`. The expected values are those of Lean's C runtime.

const std = @import("std");
const leanfran = @import("leanfran");
const support = @import("support.zig");
const rt = leanfran.rt;
const b = rt.bigint;
const testing = std.testing;
const V = rt.V;
const box = rt.box;
const nat = support.nat;
const int = support.int;

fn name(comptime signed: bool, comptime bits: ?u16, comptime op: []const u8) []const u8 {
    const width = if (bits) |n| switch (n) {
        8 => "8",
        16 => "16",
        32 => "32",
        else => "64",
    } else "";
    const kind = if (bits == null) (if (signed) "isize" else "usize") else (if (signed) "int" else "uint") ++ width;
    return "lean_" ++ kind ++ "_" ++ op;
}

fn signedEdges(comptime bits: ?u16) !void {
    const n = bits orelse 64;
    const S = @Int(.signed, n);
    const U = if (bits == null) usize else @Int(.unsigned, n);
    const min: S = std.math.minInt(S);
    const max: S = std.math.maxInt(S);
    const Case = struct { op: []const u8, a: S, b: S, r: S };
    const cases = [_]Case{
        .{ .op = "div", .a = min, .b = -1, .r = min },
        .{ .op = "mod", .a = min, .b = -1, .r = 0 },
        .{ .op = "div", .a = min, .b = 0, .r = 0 },
        .{ .op = "mod", .a = min, .b = 0, .r = min },
        .{ .op = "div", .a = -7, .b = 2, .r = -3 },
        .{ .op = "mod", .a = -7, .b = 2, .r = -1 },
        .{ .op = "mod", .a = 7, .b = -2, .r = 1 },
        .{ .op = "add", .a = max, .b = 1, .r = min },
        .{ .op = "sub", .a = min, .b = 1, .r = max },
        .{ .op = "mul", .a = min, .b = -1, .r = min },
        // The shift count is taken modulo the width.
        .{ .op = "shift_left", .a = 1, .b = n, .r = 1 },
        .{ .op = "shift_left", .a = 1, .b = n + 1, .r = 2 },
        .{ .op = "shift_left", .a = 1, .b = -1, .r = min },
        .{ .op = "shift_right", .a = min, .b = n + 1, .r = @divExact(min, 2) },
        .{ .op = "shift_right", .a = min, .b = n - 1, .r = -1 },
        .{ .op = "shift_right", .a = min, .b = -1, .r = -1 },
    };
    inline for (cases) |c| {
        const f = rt.ext(name(true, bits, c.op));
        const r = f(@as(U, @bitCast(c.a)), @as(U, @bitCast(c.b)));
        try testing.expectEqual(c.r, @as(S, @bitCast(r)));
    }
    try testing.expectEqual(min, @as(S, @bitCast(rt.ext(name(true, bits, "neg"))(@as(U, @bitCast(min))))));
    try testing.expectEqual(min, @as(S, @bitCast(rt.ext(name(true, bits, "abs"))(@as(U, @bitCast(min))))));
    try testing.expectEqual(1, rt.ext(name(true, bits, "dec_lt"))(@as(U, @bitCast(min)), @as(U, @bitCast(max))));

    inline for (.{ f64, f32 }, .{ "of_float", "of_float32" }) |F, op| {
        const f = rt.ext(name(true, bits, op));
        for ([_]F{ 1e30, std.math.inf(F) }) |x| try testing.expectEqual(max, @as(S, @bitCast(f(x))));
        for ([_]F{ -1e30, -std.math.inf(F), min }) |x| try testing.expectEqual(min, @as(S, @bitCast(f(x))));
        try testing.expectEqual(0, f(std.math.nan(F)));
        try testing.expectEqual(-2, @as(S, @bitCast(f(-2.9))));
    }
}

fn unsignedEdges(comptime bits: ?u16) !void {
    const n = bits orelse 64;
    const U = if (bits == null) usize else @Int(.unsigned, n);
    const max: U = std.math.maxInt(U);
    const Case = struct { op: []const u8, a: U, b: U, r: U };
    const cases = [_]Case{
        .{ .op = "div", .a = 7, .b = 0, .r = 0 },
        .{ .op = "mod", .a = 7, .b = 0, .r = 7 },
        .{ .op = "add", .a = max, .b = 1, .r = 0 },
        .{ .op = "sub", .a = 0, .b = 1, .r = max },
        .{ .op = "mul", .a = max, .b = max, .r = 1 },
        .{ .op = "shift_left", .a = 1, .b = n, .r = 1 },
        .{ .op = "shift_left", .a = 1, .b = max, .r = 1 << (n - 1) },
        .{ .op = "shift_right", .a = max, .b = n + 1, .r = max >> 1 },
        .{ .op = "shift_right", .a = max, .b = n - 1, .r = 1 },
    };
    inline for (cases) |c| try testing.expectEqual(c.r, rt.ext(name(false, bits, c.op))(c.a, c.b));
    try testing.expectEqual(1, rt.ext(name(false, bits, "neg"))(max));
    try testing.expectEqual(0, rt.ext(name(false, bits, "log2"))(0));
    try testing.expectEqual(n - 1, rt.ext(name(false, bits, "log2"))(max));

    inline for (.{ f64, f32 }, .{ "of_float", "of_float32" }) |F, op| {
        const f = rt.ext(name(false, bits, op));
        for ([_]F{ 1e30, std.math.inf(F) }) |x| try testing.expectEqual(max, f(x));
        for ([_]F{ -1, -std.math.inf(F), std.math.nan(F), -0.5, 0.9 }) |x| try testing.expectEqual(0, f(x));
        try testing.expectEqual(127, f(127.99));
    }
}

test "edges of the fixed-width integers" {
    inline for (.{ 8, 16, 32, 64, null }) |bits| {
        try signedEdges(bits);
        try unsignedEdges(bits);
    }
}

test "conversions between fixed-width integers, Nat and Int" {
    var h = support.heap();
    const big = nat(&h, "36893488147419103239"); // 2^65 + 7
    const negative = int(&h, "-36893488147419103239");
    try testing.expectEqual(7, rt.int.lean_uint8_of_nat(big));
    try testing.expectEqual(7, rt.int.lean_uint64_of_nat(big));
    try testing.expectEqual(0xF9, rt.int.lean_int8_of_int(negative));
    try testing.expectEqual(@as(u64, @bitCast(@as(i64, -7))), rt.int.lean_int64_of_int(negative));
    h.dec(big);
    h.dec(negative);
    try support.expectNat(&h, "18446744073709551615", try rt.int.lean_uint64_to_nat(&h, std.math.maxInt(u64)));
    try support.expectInt(&h, "-9223372036854775808", try rt.int.lean_int64_to_int_sint(&h, @as(u64, 1) << 63));
    try testing.expectEqual(0xFF, rt.int.lean_uint32_to_uint8(0xFFFF_FFFF));
    try testing.expectEqual(0xFFFF_FFFF, rt.int.lean_int8_to_int32(0xFF));
    try support.finish(&h);
}

const Binary = struct { []const u8, []const u8, []const u8, []const u8 };

fn natCase(gpa: std.mem.Allocator, c: Binary) !void {
    var h: rt.Heap = .init(.{ .gpa = gpa });
    defer h.deinit();
    const x = try b.lean_cstr_to_nat(&h, c[1]);
    const y = try b.lean_cstr_to_nat(&h, c[2]);
    const r = try inline for (.{ "add", "sub", "mul", "div", "mod", "gcd", "land", "lor", "lxor", "shiftl", "shiftr", "pow" }) |op| {
        if (std.mem.eql(u8, op, c[0])) break rt.ext("lean_nat_" ++ op)(&h, x, y);
    } else unreachable;
    h.dec(x);
    h.dec(y);
    try support.expectNat(&h, c[3], r);
    try testing.expectEqual(0, h.live);
}

fn intCase(gpa: std.mem.Allocator, c: Binary) !void {
    var h: rt.Heap = .init(.{ .gpa = gpa });
    defer h.deinit();
    const x = try b.lean_cstr_to_int(&h, c[1]);
    const y = try b.lean_cstr_to_int(&h, c[2]);
    const r = try inline for (.{ "add", "sub", "mul", "div", "mod", "ediv", "emod" }) |op| {
        if (std.mem.eql(u8, op, c[0])) break rt.ext("lean_int_" ++ op)(&h, x, y);
    } else unreachable;
    h.dec(x);
    h.dec(y);
    try support.expectInt(&h, c[3], r);
    try testing.expectEqual(0, h.live);
}

test "Nat operations at the limits of the small values" {
    for ([_]Binary{
        .{ "add", "9223372036854775807", "1", "9223372036854775808" },
        .{ "add", "18446744073709551615", "18446744073709551615", "36893488147419103230" },
        .{ "sub", "9223372036854775808", "1", "9223372036854775807" },
        .{ "sub", "5", "18446744073709551616", "0" },
        .{ "sub", "18446744073709551616", "18446744073709551616", "0" },
        .{ "mul", "4294967296", "4294967296", "18446744073709551616" },
        .{ "mul", "340282366920938463463374607431768211456", "0", "0" },
        .{ "div", "340282366920938463463374607431768211456", "18446744073709551616", "18446744073709551616" },
        .{ "div", "340282366920938463463374607431768211456", "0", "0" },
        .{ "mod", "340282366920938463463374607431768211457", "0", "340282366920938463463374607431768211457" },
        .{ "mod", "340282366920938463463374607431768211457", "18446744073709551616", "1" },
        .{ "gcd", "55340232221128654848", "36893488147419103232", "18446744073709551616" },
        .{ "gcd", "0", "18446744073709551616", "18446744073709551616" },
        .{ "land", "36893488147419103239", "18446744073709551615", "7" },
        .{ "lor", "18446744073709551616", "1", "18446744073709551617" },
        .{ "lxor", "18446744073709551617", "18446744073709551616", "1" },
        .{ "shiftl", "1", "128", "340282366920938463463374607431768211456" },
        .{ "shiftl", "0", "1180591620717411303424", "0" },
        .{ "shiftr", "340282366920938463463374607431768211456", "127", "2" },
        .{ "shiftr", "340282366920938463463374607431768211456", "1180591620717411303424", "0" },
        .{ "pow", "10", "40", "10000000000000000000000000000000000000000" },
        .{ "pow", "0", "0", "1" },
    }) |c| {
        try natCase(testing.allocator, c);
        try testing.checkAllAllocationFailures(testing.allocator, natCase, .{c});
    }
}

fn powMod(gpa: std.mem.Allocator, x: []const u8, e: []const u8, m: []const u8, expected: []const u8) !void {
    var h: rt.Heap = .init(.{ .gpa = gpa });
    defer h.deinit();
    const args = [3]V{ try b.lean_cstr_to_nat(&h, x), try b.lean_cstr_to_nat(&h, e), try b.lean_cstr_to_nat(&h, m) };
    const r = try b.lean_nat_powmod(&h, args[0], args[1], args[2]);
    for (args) |v| h.dec(v);
    try support.expectNat(&h, expected, r);
    try testing.expectEqual(0, h.live);
}

test "Nat.powMod" {
    const p = "170141183460469231731687303715884105727"; // 2^127 - 1, a prime
    for ([_][4][]const u8{
        .{ "3", "170141183460469231731687303715884105726", p, "1" },
        .{ "3", "170141183460469231731687303715884105728", p, "9" },
        .{ "7", "0", "1", "0" },
        .{ "0", "0", "5", "1" },
        .{ "2", "70", "0", "1180591620717411303424" },
        .{ "10", "3", "7", "6" },
    }) |c| {
        try powMod(testing.allocator, c[0], c[1], c[2], c[3]);
        try testing.checkAllAllocationFailures(testing.allocator, powMod, .{ c[0], c[1], c[2], c[3] });
    }
}

test "Int division toward zero and Euclidean division" {
    for ([_]Binary{
        .{ "div", "-7", "2", "-3" },
        .{ "mod", "-7", "2", "-1" },
        .{ "ediv", "-7", "2", "-4" },
        .{ "emod", "-7", "2", "1" },
        .{ "div", "-7", "-2", "3" },
        .{ "ediv", "-7", "-2", "4" },
        .{ "emod", "-7", "-2", "1" },
        .{ "ediv", "7", "-2", "-3" },
        .{ "emod", "7", "-2", "1" },
        .{ "div", "-7", "0", "0" },
        .{ "mod", "-7", "0", "-7" },
        .{ "ediv", "-7", "0", "0" },
        .{ "emod", "-7", "0", "-7" },
        .{ "div", "-2147483648", "-1", "2147483648" },
        .{ "div", "-18446744073709551617", "18446744073709551616", "-1" },
        .{ "mod", "-18446744073709551617", "18446744073709551616", "-1" },
        .{ "ediv", "-18446744073709551617", "18446744073709551616", "-2" },
        .{ "emod", "-18446744073709551617", "18446744073709551616", "18446744073709551615" },
        .{ "ediv", "-18446744073709551616", "-18446744073709551616", "1" },
        .{ "emod", "-18446744073709551616", "-18446744073709551616", "0" },
        .{ "add", "2147483647", "1", "2147483648" },
        .{ "sub", "-2147483648", "1", "-2147483649" },
        .{ "add", "2147483648", "-1", "2147483647" },
        .{ "mul", "-2147483648", "-2147483648", "4611686018427387904" },
        .{ "mul", "-18446744073709551616", "18446744073709551616", "-340282366920938463463374607431768211456" },
    }) |c| {
        try intCase(testing.allocator, c);
        try testing.checkAllAllocationFailures(testing.allocator, intCase, .{c});
    }
}

test "values have one representation" {
    var h = support.heap();
    // Nat keeps 2^63 - 1 in the word, and Int the range of i32.
    for ([_]struct { V, bool }{
        .{ nat(&h, "9223372036854775807"), true },
        .{ nat(&h, "9223372036854775808"), false },
        .{ int(&h, "2147483647"), true },
        .{ int(&h, "2147483648"), false },
        .{ int(&h, "-2147483648"), true },
        .{ int(&h, "-2147483649"), false },
    }) |c| {
        try testing.expectEqual(c[1], rt.isScalar(c[0]));
        h.dec(c[0]);
    }
    const x = nat(&h, "18446744073709551616");
    const y = nat(&h, "18446744073709551616");
    try testing.expectEqual(1, b.lean_nat_dec_eq(x, y));
    try testing.expectEqual(0, b.lean_nat_dec_lt(x, y));
    try testing.expectEqual(1, b.lean_nat_dec_le(x, y));
    try testing.expectEqual(1, b.lean_nat_dec_lt(box(5), y));
    try testing.expectEqual(box(64), b.lean_nat_log2(x));
    h.dec(y);
    // The conversion moves the number.
    const i = try b.lean_nat_to_int(&h, x);
    const n = try b.lean_int_neg(&h, i);
    h.dec(i);
    try testing.expectEqual(1, b.lean_int_dec_lt(n, b.boxSmallInt(-1)));
    try support.expectNat(&h, "18446744073709551616", try b.lean_nat_abs(&h, n));
    h.dec(n);
    try support.expectInt(&h, "-18446744073709551617", try b.lean_int_neg_succ_of_nat(&h, nat(&h, "18446744073709551616")));
    try support.finish(&h);
}
