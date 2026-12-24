const std = @import("std");
const lf = @import("leanfran");
const types = @import("types.zig");
const support = @import("support.zig");
const testing = std.testing;
const expectInvalidJson = support.expectInvalidJson;
const expectJson = support.expectJson;

fn roundTrip(gpa: std.mem.Allocator, comptime T: type, comptime desc: lf.Desc, value: T) !void {
    const cx: lf.Call = .{ .gpa = gpa };
    const text = try lf.toJsonWith(cx, desc, value);
    defer lf.free(gpa, text);
    const back = try lf.fromJsonWith(T, desc, cx, text);
    defer lf.free(gpa, back);
    try support.expectSame(T, value, back);
}

test "values come back from JSON" {
    try support.forAll(roundTrip, testing.allocator);
}

fn failures(gpa: std.mem.Allocator, comptime T: type, comptime desc: lf.Desc, value: T) !void {
    const Run = struct {
        fn run(failing: std.mem.Allocator, x: *const T) !void {
            return roundTrip(failing, T, desc, x.*);
        }
    };
    try testing.checkAllAllocationFailures(gpa, Run.run, .{&value});
}

test "JSON frees everything when memory runs out" {
    try support.forAll(failures, testing.allocator);
}

fn parseTicket(gpa: std.mem.Allocator, text: []const u8, expected: ?lf.Error) !void {
    const x = lf.fromJson(types.Ticket, .{ .gpa = gpa }, text) catch |err| {
        return if (err == expected orelse return err) {} else err;
    };
    lf.free(gpa, x);
    try testing.expectEqual(null, expected);
}

test "invalid JSON frees everything when memory runs out" {
    for ([_][]const u8{ "{\"count\":1,\"label\":\"\\u0061\\u0062\"", "{\"count\":4,\"label\":\"\\u0061\"}", "{\"count\":1,\"label\":[[1,2],{\"a\":1}]}" }) |text| {
        try testing.checkAllAllocationFailures(testing.allocator, parseTicket, .{ text, @as(?lf.Error, error.Invalid) });
    }
    try testing.checkAllAllocationFailures(testing.allocator, parseTicket, .{ "{ \"label\" : \"\\u0061b\" , \"count\" : 1 }", @as(?lf.Error, null) });
}

fn expectText(expected: []const u8, comptime desc: lf.Desc, value: anytype) !void {
    const text = try lf.toJsonWith(.{ .gpa = testing.allocator }, desc, value);
    defer testing.allocator.free(text);
    try testing.expectEqualStrings(expected, text);
}

test "the format" {
    try expectText("null", .unit, {});
    try expectJson(?void, "{}", " { } ");
    try expectJson(?void, "{\"value\":null}", "{\"value\":null}");
    try expectJson(??u64, "{}", "{}");
    try expectJson(??u64, "{\"value\":{}}", "{\"value\":{}}");
    try expectJson(??u64, "{\"value\":{\"value\":0}}", "\t{\"value\":\r\n{\"value\":-0}}");
    try expectJson(types.Patch, "{\"value\":{\"value\":{}}}", "{\"value\":{\"value\":{}}}");
    try expectJson(struct { u8, bool }, "{\"fst\":1,\"snd\":true}", "{\"snd\":true,\"fst\":1}");
    try expectJson(struct { u8, bool, u8 }, "{\"fst\":1,\"snd\":{\"fst\":true,\"snd\":2}}", "{\"fst\":1,\"snd\":{\"fst\":true,\"snd\":2}}");
    try expectJson(lf.Except(u8, u8), "{\"error\":1}", "{\"error\":1}");
    try expectJson(lf.Except(u8, u8), "{\"value\":1}", "{\"value\":1}");
    try expectJson(types.Color, "\"green\"", "\"gr\\u0065en\"");
    try expectJson(types.Choice, "{\"ctor\":\"empty\",\"fields\":{}}", "{\"fields\":{},\"ctor\":\"empty\"}");
    try expectJson(types.DirectChoice, "{\"ctor\":\"empty\",\"fields\":{}}", "{\"fields\":{},\"ctor\":\"empty\"}");
    try expectJson(types.Row, "{\"label\":\"\\u0000\\\"\\\\/\\u000a\u{1F34E}\\u001f\u{7f}\",\"active\":false,\"count\":18446744073709551616,\"delta\":0}", "{\"count\":18446744073709551616,\"delta\":-0,\"active\":false," ++
        "\"label\":\"\\u0000\\\"\\\\\\/\\n\\ud83c\\udf4e\\u001F\u{7f}\"}");
    try expectJson(lf.Bytes, "\"AP8=\"", "\"AP8=\"");
    try expectJson(lf.Bytes, "\"\"", "\"\"");
    try expectJson(lf.Char, "\"\u{1F34E}\"", "\"\\uD83C\\uDF4E\"");
    try expectJson([]const u8, "\"a\u{732B}\"", "\"\\u0061\u{732B}\"");
    try expectText("[97,98]", .{ .array = &.uint8 }, @as([]const u8, "ab"));
    try expectText("[]", .{ .list = &.uint8 }, @as([]const u8, ""));
}

test "integers" {
    @setEvalBranchQuota(20_000);
    inline for (.{ lf.Nat, lf.Int, u8, i8, u16, i32, u64, i64, usize, isize, lf.Fin(9) }) |T| {
        try expectJson(T, "0", "-0");
        try expectJson(T, "7", " 7 ");
        for ([_][]const u8{ "1.0", "1e0", "1E0", "\"7\"", "null", "true", "[7]", "{}", "1.5", "0e0", "-0.0" }) |text|
            try expectInvalidJson(T, "$", text);
        for ([_][]const u8{ "01", "+1", "-", "1.", ".5", "0x1", "1_0", "--1", "NaN" }) |text| try expectInvalidJson(T, "$", text);
    }
    try expectInvalidJson(lf.Nat, "$", "-1");
    try expectInvalidJson(lf.Nat, "$", "-18446744073709551616");
    try expectJson(lf.Int, "-9223372036854775809", "-9223372036854775809");
    inline for (.{ u8, u16, u32, u64, usize, i8, i16, i32, i64, isize }) |I| {
        const above = std.fmt.comptimePrint("{d}", .{std.math.maxInt(I) + 1});
        const below = std.fmt.comptimePrint("{d}", .{std.math.minInt(I) - 1});
        try expectInvalidJson(I, "$", above);
        try expectInvalidJson(I, "$", below);
    }
    try expectInvalidJson(lf.Fin(256), "$", "256");
    try expectInvalidJson(lf.Fin(256), "$", "-1");
    try expectInvalidJson(lf.Fin(256), "$", "18446744073709551616");
    try expectInvalidJson(lf.Fin(0), "$", "0");
    try support.expectInvalidJsonWith(lf.Nat, types.small, "$", "5");
}

test "floats" {
    try expectJson(f64, "1.0", "1");
    try expectJson(f64, "-0.0", "-0");
    try expectJson(f64, "-0.0", "-0.0");
    try expectJson(f64, "0.1", "1e-1");
    try expectJson(f64, "1e300", "1E+300");
    try expectJson(f64, "0.0", "1e-999");
    // Above the middle of two `f32`, but the nearest `f64` is the middle.
    try expectJson(f32, "1.0000001192092896", "1.00000005960464477539062500000000000001");
    // The maximum and the minimum of the schema.
    try expectJson(f32, "3.4028234663852886e38", "3.4028235e38");
    try expectJson(f32, "-3.4028234663852886e38", "-3.4028234663852886e38");
    try expectJson(f32, "3.4028232635611926e38", "3.402823263561193e38");
    for ([_]f32{ std.math.floatMax(f32), std.math.nextAfter(f32, std.math.floatMax(f32), 0) }) |x| {
        try roundTrip(testing.allocator, f32, .float32, x);
        try roundTrip(testing.allocator, f32, .float32, -x);
    }
    inline for (.{ f64, f32 }) |F| {
        for ([_][]const u8{ "1e999", "-1e999", "NaN", "Infinity", "-Infinity", "inf", "nan", "\"1\"", "null", "1.", "0x1p1" }) |text|
            try expectInvalidJson(F, "$", text);
        var d: lf.Diagnostics = .{};
        for ([_]F{ std.math.nan(F), std.math.inf(F), -std.math.inf(F) }) |x| {
            const list: []const F = &.{ 0, x };
            try testing.expectError(error.Invalid, lf.toJson(.{ .gpa = testing.allocator, .diag = &d }, list));
            try testing.expectEqualStrings("$[1]", d.path());
            // Lean itself has these values.
            try lf.validate(.{ .gpa = testing.allocator }, x);
        }
    }
    try expectInvalidJson(f32, "$", "3.4028235677973367e38");
    var random: std.Random.DefaultPrng = .init(1);
    for (0..2000) |_| {
        const bits = random.random().int(u64);
        const x: f64 = @bitCast(bits);
        if (std.math.isFinite(x)) try roundTrip(testing.allocator, f64, .float, x);
        const y: f32 = @bitCast(@as(u32, @truncate(bits)));
        if (std.math.isFinite(y)) try roundTrip(testing.allocator, f32, .float32, y);
    }
}

test "text and bytes" {
    for ([_][]const u8{ "\"\"", "\"ab\"", "\"e\\u0301\"", "1", "null", "\"\\ud83c\"" }) |text| try expectInvalidJson(lf.Char, "$", text);
    for ([_][]const u8{
        "\"\\ud800\"",  "\"\\udc00\"", "\"\\ud800\\u0041\"", "\"\\ud800x\"", "\"\xff\"", "\"\xed\xa0\x80\"",
        "\"\xc0\x80\"", "\"a\nb\"",    "\"\\x41\"",          "\"\\u12\"",    "\"a",      "'a'",
        "1",            "\"\x00\"",
    }) |text| try expectInvalidJson([]const u8, "$", text);
    for ([_][]const u8{
        "/x==", "AP9=", "_w==", "-w==", "/w", "/w=", "AP8", "AP8=\\n", "\\nAP8=", "AA=A", "====", "=", "A", "AP8==", "AP 8=", "/w==/w==", "/w==AAAA",
    }) |text| {
        var buf: [32]u8 = undefined;
        try expectInvalidJson(lf.Bytes, "$", try std.fmt.bufPrint(&buf, "\"{s}\"", .{text}));
    }
    try expectInvalidJson(lf.Bytes, "$", "[255]");
}

test "documents" {
    for ([_][]const u8{
        "",   " ",  "\xef\xbb\xbf1", "1 2", "1,",    "1]",    "1}",    "1x",    "[1",   "[1,]",      "[,1]", "[1 2]",
        "{}", "tr", "nul",           "//1", "/**/1", "\x0b1", "1\x00", "[1]//", "\xff", "undefined",
    }) |text| {
        var d: lf.Diagnostics = .{};
        const cx: lf.Call = .{ .gpa = testing.allocator, .diag = &d };
        try testing.expectError(error.Invalid, lf.fromJson([]const u8, cx, text));
        try testing.expectError(error.Invalid, lf.fromJson(u8, cx, text));
        try testing.expectError(error.Invalid, lf.fromJson([]const f64, cx, text));
        try testing.expect(d.path().len > 0);
    }
    try expectInvalidJson([]const f64, "$[1]", "[1,x]");
}

test "objects" {
    const Ticket = types.Ticket;
    try expectInvalidJson(Ticket, "$.count", "{\"count\":1,\"co\\u0075nt\":2}");
    try expectInvalidJson(Ticket, "$.count", "{\"count\":1,\"co\\u0075nt\":2,\"label\":\"\"}");
    try expectInvalidJson(Ticket, "$.x.a", "{\"x\":{\"a\":1,\"a\":1}}");
    try expectInvalidJson(Ticket, "$.count", "{\"count\":1e0,\"label\":\"\"}");
    try expectInvalidJson(Ticket, "$.label", "{\"count\":1,\"label\":\"\\ud800\"}");
    try expectInvalidJson(Ticket, "$.extra", "{\"count\":1,\"label\":\"\",\"zoo\":0,\"extra\":0}");
    try expectInvalidJson(Ticket, "$.label", "{\"count\":1,\"extra\":0}");
    try expectInvalidJson(Ticket, "$.allowed", "{\"count\":4,\"label\":\"ok\"}");
    try expectInvalidJson(Ticket, "$.positive", "{\"count\":0,\"label\":\"ok\"}");
    try expectInvalidJson(Ticket, "$.short", "{\"count\":1,\"label\":\"abcd\"}");
    try expectInvalidJson(Ticket, "$", "[1,\"\"]");
    try expectInvalidJson(types.Patch, "$.value", "{}");
    try expectInvalidJson(types.Patch, "$.value", "{\"value\":null}");
    try expectInvalidJson(?u8, "$", "null");
    try expectInvalidJson(?u8, "$.value", "{\"other\":1}");
    try expectInvalidJson(?u8, "$.other", "{\"value\":1,\"other\":1}");
    try expectInvalidJson(struct { u8, u8 }, "$.snd", "{\"fst\":1}");
    try expectInvalidJson(struct { u8, u8 }, "$", "[1,2]");
    try expectInvalidJson(lf.Except(u8, u8), "$.value", "{}");
    try expectInvalidJson(lf.Except(u8, u8), "$.value", "{\"error\":1,\"value\":1}");
    try expectInvalidJson(lf.Except(u8, u8), "$.error", "{\"error\":256}");
    try expectInvalidJson(types.Color, "$", "\"blue\"");
    try expectInvalidJson(types.Color, "$", "0");
    try expectInvalidJson(types.Choice, "$.ctor", "{\"ctor\":\"other\",\"fields\":{}}");
    try expectInvalidJson(types.Choice, "$.fields", "{\"ctor\":\"empty\"}");
    try expectInvalidJson(types.Choice, "$.fields.x", "{\"ctor\":\"empty\",\"fields\":{\"x\":1}}");
    try expectInvalidJson(types.Choice, "$.fields.value", "{\"ctor\":\"row\",\"fields\":{}}");
    try expectInvalidJson(types.Expr, "$.fields.args[1].fields.n", "{\"fields\":{\"name\":\"f\",\"args\":[" ++
        "{\"ctor\":\"lit\",\"fields\":{\"n\":1}},{\"ctor\":\"lit\",\"fields\":{\"n\":1.0}}]},\"ctor\":\"call\"}");
    try expectInvalidJson([]const Ticket, "$[1].allowed", "[{\"count\":1,\"label\":\"\"},{\"count\":4,\"label\":\"\"}]");
}

/// `n` arrays, or `n` objects, around `inner`.
fn nested(gpa: std.mem.Allocator, n: usize, objects: bool, inner: []const u8) ![]const u8 {
    var out: std.ArrayList(u8) = .empty;
    for (0..n) |i| try out.appendSlice(gpa, if (!objects) "[" else if (i + 1 == n and inner.len == 0) "{" else "{\"a\":");
    try out.appendSlice(gpa, inner);
    try out.appendNTimes(gpa, if (objects) '}' else ']', n);
    return out.toOwnedSlice(gpa);
}

test "limits" {
    const gpa = testing.allocator;
    const cx: lf.Call = .{ .gpa = gpa };

    // Only arrays and objects count, with or without a value in the innermost one. The type is
    // never read: a value at the wrong place gets a message of its own.
    var d: lf.Diagnostics = .{};
    for ([_]usize{ 127, 128, 129 }) |n| for ([_]bool{ false, true }) |objects| for ([_][]const u8{ "", "0", "\"x\"" }) |inner| {
        const text = try nested(gpa, n, objects, inner);
        defer gpa.free(text);
        try testing.expectError(error.Invalid, lf.fromJson([]const u8, .{ .gpa = gpa, .diag = &d }, text));
        if (n <= 128) {
            try testing.expectEqualStrings("expected a string", d.message());
            try testing.expectEqualStrings("$", d.path());
        } else {
            try testing.expectEqualStrings("nesting limit", d.message());
            try testing.expect(std.mem.startsWith(u8, d.path(), if (objects) "$.a.a" else "$[0][0]"));
        }
    };
    // 63 negations are 126 objects around the two objects of the number.
    for ([_]usize{ 63, 64 }) |n| {
        var text: std.ArrayList(u8) = .empty;
        defer text.deinit(gpa);
        for (0..n) |_| try text.appendSlice(gpa, "{\"ctor\":\"neg\",\"fields\":{\"e\":");
        try text.appendSlice(gpa, "{\"ctor\":\"lit\",\"fields\":{\"n\":7}}");
        for (0..n) |_| try text.appendSlice(gpa, "}}");
        if (n == 63) {
            const x = try lf.fromJson(types.Expr, cx, text.items);
            defer lf.free(gpa, x);
            // The other direction also fits the default stack.
            try roundTrip(gpa, types.Expr, types.Expr.leanfran_desc, x);
            const tiny: lf.Call = .{ .gpa = gpa, .stack_bytes = 4096 };
            try testing.expectError(error.StackOverflow, lf.fromJson(types.Expr, tiny, text.items));
        } else {
            try testing.expectError(error.Invalid, lf.fromJson(types.Expr, cx, text.items));
        }
    }

    var digits: [4097]u8 = @splat('9');
    inline for (.{ lf.Nat, lf.Int }) |T| {
        try expectJson(T, digits[0..4096], digits[0..4096]);
        try support.expectInvalidJson(T, "$", &digits);
    }
    try testing.expectError(error.Invalid, lf.fromJson(lf.Nat, .{ .gpa = gpa, .diag = &d }, &digits));
    try testing.expectEqualStrings("number too long", d.message());
    digits[0] = '0';
    digits[1] = '.';
    lf.free(gpa, try lf.fromJson(f64, cx, digits[0..4096]));
    try support.expectInvalidJson(f64, "$", &digits);

    // A string has no limit, with and without escapes.
    for ([_][]const u8{ "a", "\\u0061" }) |start| for ([_]usize{ 4096, 5 << 20 }) |n| {
        var text: std.ArrayList(u8) = .empty;
        defer text.deinit(gpa);
        try text.append(gpa, '"');
        try text.appendSlice(gpa, start);
        try text.appendNTimes(gpa, 'a', n);
        try text.append(gpa, '"');
        const x = try lf.fromJson([]const u8, cx, text.items);
        defer lf.free(gpa, x);
        try testing.expectEqual(n + 1, x.len);
    };
}

test "random changes of a document do not crash" {
    const gpa = testing.allocator;
    const text = try lf.toJson(.{ .gpa = gpa }, support.packet);
    defer gpa.free(text);
    var random: std.Random.DefaultPrng = .init(7);
    const r = random.random();
    const copy = try gpa.dupe(u8, text);
    defer gpa.free(copy);
    const junk = "{}[]\",:0123\\u\xff eE.-+a";
    for (0..3000) |_| {
        @memcpy(copy, text);
        for (0..r.intRangeAtMost(usize, 1, 3)) |_| copy[r.uintLessThan(usize, copy.len)] = junk[r.uintLessThan(usize, junk.len)];
        const x = lf.fromJson(types.Packet, .{ .gpa = gpa }, copy) catch |err| {
            try testing.expectEqual(error.Invalid, err);
            continue;
        };
        defer lf.free(gpa, x);
        try roundTrip(gpa, types.Packet, types.Packet.leanfran_desc, x);
    }
}
