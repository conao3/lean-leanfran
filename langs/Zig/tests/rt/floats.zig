//! `Float` and `Float32`. The texts are those of C `snprintf("%.6f")`, and the other values those of
//! Lean's C runtime.

const std = @import("std");
const leanfran = @import("leanfran");
const support = @import("support.zig");
const rt = leanfran.rt;
const f = rt.float;
const object = rt.object;
const testing = std.testing;
const inf = std.math.inf(f64);
const nan = std.math.nan(f64);

fn expectText(expected: []const u8, x: f64) !void {
    var h = support.heap();
    try support.expectStr(&h, expected, try f.lean_float_to_string(&h, x));
    try support.finish(&h);
}

test "toString rounds the exact value to even like C" {
    try expectText("0.000000", 5e-7);
    try expectText("0.000002", 1.5e-6);
    try expectText("0.000003", 2.5e-6);
    try expectText("0.007812", 0.0078125);
    try expectText("0.023438", 0.0234375);
    try expectText("1.000000", 0.9999995);
    try expectText("10000000000000000905969664.000000", 1e25);
    try expectText("123456789.123457", 123456789.123456789);
    try expectText("0.000000", 0.0);
    try expectText("-0.000000", -0.0);
    try expectText("NaN", nan);
    try expectText("NaN", -nan);
    try expectText("inf", inf);
    try expectText("-inf", -inf);
    try expectText("0.000000", 5e-324);
    try expectText("-0.000000", -2.2250738585072014e-308);
    try expectText("179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000", std.math.floatMax(f64));
    var h = support.heap();
    try support.expectStr(&h, "0.100000", try f.lean_float32_to_string(&h, 0.1));
    try support.expectStr(&h, "340282346638528859811704183484516925440.000000", try f.lean_float32_to_string(&h, std.math.floatMax(f32)));
    try support.finish(&h);
}

fn expectBits(expected: f64, x: f64) !void {
    try testing.expectEqual(f.lean_float_to_bits(expected), f.lean_float_to_bits(x));
}

test "frexp" {
    var h = support.heap();
    for ([_]struct { f64, f64, i64 }{
        .{ 0.0, 0.0, 0 },
        .{ -0.0, -0.0, 0 },
        .{ nan, nan, 0 },
        .{ inf, inf, 0 },
        .{ -inf, -inf, 0 },
        .{ 8.0, 0.5, 4 },
        .{ -3.0, -0.75, 2 },
        .{ 5e-324, 0.5, -1073 },
        .{ std.math.floatMax(f64), 0.99999999999999989, 1024 },
    }) |c| {
        const r = try f.lean_float_frexp(&h, c[0]);
        try expectBits(c[1], object.lean_unbox_float(object.lean_ctor_get(r, 0)));
        try testing.expectEqual(rt.bigint.boxSmallInt(@intCast(c[2])), object.lean_ctor_get(r, 1));
        h.dec(r);
    }
    try support.finish(&h);
}

test "scaleb with exponents outside i32" {
    var h = support.heap();
    // Exponents within `i32` keep the zeros, NaN and the infinities.
    for ([_]i32{ 100, 5000, -5000, std.math.minInt(i32), std.math.maxInt(i32) }) |e| {
        for ([_]f64{ 0.0, -0.0, nan, inf, -inf }) |x| try expectBits(x, f.lean_float_scaleb(x, rt.bigint.boxSmallInt(e)));
        for ([_]f32{ 0.0, -0.0, std.math.inf(f32) }) |x| {
            try testing.expectEqual(@as(u32, @bitCast(x)), f.lean_float32_to_bits(f.lean_float32_scaleb(x, rt.bigint.boxSmallInt(e))));
        }
    }
    // For the others the C runtime returns 0 or multiplies by the infinity.
    for ([_][]const u8{ "-2147483649", "-1267650600228229401496703205376" }) |text| {
        const e = support.int(&h, text);
        for ([_]f64{ 0.0, -0.0, nan, inf, -inf, 1.0, -3.0 }) |x| try expectBits(0.0, f.lean_float_scaleb(x, e));
        try testing.expectEqual(0, f.lean_float32_to_bits(f.lean_float32_scaleb(-3.0, e)));
        h.dec(e);
    }
    for ([_][]const u8{ "2147483649", "1267650600228229401496703205376" }) |text| {
        const e = support.int(&h, text);
        for ([_][2]f64{ .{ 0.0, 0.0 }, .{ -0.0, 0.0 }, .{ nan, nan }, .{ inf, inf }, .{ -inf, -inf }, .{ 1.0, inf }, .{ -3.0, -inf } }) |c| {
            try expectBits(c[1], f.lean_float_scaleb(c[0], e));
        }
        h.dec(e);
    }
    for ([_]struct { f64, i32, u64 }{
        .{ 1.0, 100, 5057542381537067008 },
        .{ -3.0, 100, 14287669817832898560 },
        .{ 1.0, -1074, 1 },
        .{ 1.0, -1075, 0 },
        .{ 3.0, -1075, 2 },
        .{ 1.0, 1023, 9214364837600034816 },
        .{ 1.0, 1024, 9218868437227405312 },
        .{ 5e-324, 2097, 9214364837600034816 },
        .{ 1.0, 5000, 9218868437227405312 },
        .{ -3.0, 5000, 18442240474082181120 },
    }) |c| try testing.expectEqual(c[2], f.lean_float_to_bits(f.lean_float_scaleb(c[0], rt.bigint.boxSmallInt(c[1]))));
    try support.finish(&h);
}

test "bits have one NaN" {
    try testing.expectEqual(0x7ff8000000000000, f.lean_float_to_bits(f.lean_float_of_bits(0xfff0000000000001)));
    try testing.expectEqual(0x7fc00000, f.lean_float32_to_bits(f.lean_float32_of_bits(0xffffffff)));
    try testing.expectEqual(1 << 63, f.lean_float_to_bits(-0.0));
}

test "conversions of numbers round once" {
    var h = support.heap();
    const n = support.nat(&h, "9007199254740993");
    try testing.expectEqual(4845873199050653696, f.lean_float_to_bits(f.lean_float_of_nat(n)));
    // Just above the middle of two neighbours, by a bit far below.
    const m = support.nat(&h, "166153499473114502559719956244594689");
    try testing.expectEqual(166153499473114521006464029954146304.0, f.lean_float_of_nat(m));
    h.dec(m);
    const i = support.int(&h, "-340282366920938463463374607431768211456");
    try testing.expectEqual(-0x1p128, f.lean_float_of_int(i));
    try testing.expectEqual(-std.math.inf(f32), f.lean_float32_of_int(i));
    h.dec(i);
    try support.finish(&h);
}

fn scientific(gpa: std.mem.Allocator, m: []const u8, negative: bool, e: []const u8, expected: f64) !void {
    var h: rt.Heap = .init(.{ .gpa = gpa });
    defer h.deinit();
    const x = try rt.bigint.lean_cstr_to_nat(&h, m);
    const y = try rt.bigint.lean_cstr_to_nat(&h, e);
    try expectBits(expected, try f.lean_float_of_scientific(&h, x, @intFromBool(negative), y));
}

test "ofScientific" {
    const cases = .{
        .{ "1", true, "1", 0.1 },
        .{ "123456789", true, "3", 123456.789 },
        .{ "17976931348623157", false, "292", 1.7976931348623157e308 },
        .{ "1", false, "309", inf },
        .{ "5", true, "324", 5e-324 },
        .{ "2", true, "324", 0.0 },
        .{ "0", false, "100000000", 0.0 },
        .{ "1", false, "1000000000000000000000000", inf },
        .{ "1", true, "1000000000000000000000000", 0.0 },
        .{ "100000000000000000000000000000000000000000", true, "41", 1.0 },
    };
    inline for (cases) |c| {
        try scientific(testing.allocator, c[0], c[1], c[2], c[3]);
        try testing.checkAllAllocationFailures(testing.allocator, scientific, .{ c[0], c[1], c[2], @as(f64, c[3]) });
    }
}

test "math functions" {
    const m = rt.cmath;
    try testing.expectEqual(1024.0, m.pow(2.0, 10.0));
    try testing.expectEqual(1.0, m.pow(nan, 0.0));
    try testing.expect(std.math.isNan(m.pow(-8.0, 1.0 / 3.0)));
    try testing.expectEqual(-3.0, m.round(-2.5));
    try testing.expectEqual(-0.0, m.ceil(-0.5));
    try testing.expect(std.math.isNan(m.acosh(-1e300)));
    try testing.expect(std.math.isNan(m.acoshf(-1e30)));
    try testing.expect(std.math.isNan(m.sqrt(-1.0)));
    try testing.expectEqual(-inf, m.log(0.0));
    try testing.expectEqual(3.0, m.cbrt(27.0));
    try testing.expectEqual(7.0, m.fma(2.0, 3.0, 1.0));
    try testing.expectApproxEqRel(0.8414709848078965, m.sin(1.0), 1e-15);
    try testing.expectApproxEqRel(-2.356194490192345, m.atan2(-1.0, -1.0), 1e-15);
}
