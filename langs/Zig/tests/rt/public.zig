const std = @import("std");
const leanfran = @import("leanfran");
const testing = std.testing;
const Nat = leanfran.Nat;
const Int = leanfran.Int;

test "Diagnostics cuts long texts between code points" {
    var d: leanfran.Diagnostics = .{};
    d.set("a.b", "wrong");
    try testing.expectEqualStrings("a.b", d.path());
    try testing.expectEqualStrings("wrong", d.message());

    const exact: [256]u8 = @splat('p');
    d.set(&exact, "");
    try testing.expectEqualStrings(&exact, d.path());

    // 171 characters of 3 bytes. 509 bytes are left for the text, and 169 characters fit.
    var long: [513]u8 = undefined;
    for (0..171) |i| @memcpy(long[3 * i ..][0..3], "あ");
    d.set("", &long);
    try testing.expectEqual(169 * 3 + 3, d.message().len);
    try testing.expect(std.mem.endsWith(u8, d.message(), "あ..."));
    try testing.expect(std.unicode.utf8ValidateSlice(d.message()));
    d.clear();
    try testing.expectEqualStrings("", d.message());
}

test "Char, Fin and Except" {
    try testing.expectError(error.Invalid, leanfran.Char.init(0xD800));
    try testing.expectError(error.Invalid, leanfran.Char.init(0xDFFF));
    try testing.expectError(error.Invalid, leanfran.Char.init(0x110000));
    try testing.expectEqual(0xD7FF, @backingInt(try leanfran.Char.init(0xD7FF)));
    try testing.expectEqual(0x10FFFF, @backingInt(try leanfran.Char.init(0x10FFFF)));
    try testing.expectEqual(4, (try leanfran.Fin(5).init(4)).value);
    try testing.expectError(error.Invalid, leanfran.Fin(5).init(5));
    try testing.expectError(error.Invalid, leanfran.Fin(0).init(0));
    const e: leanfran.Except([]const u8, u8) = .{ .ok = 3 };
    try testing.expectEqual(3, e.ok);
}

fn roundTrip(comptime T: type, gpa: std.mem.Allocator, text: []const u8, big: bool) !void {
    var n = try T.parseDecimal(gpa, text);
    defer n.deinit(gpa);
    try testing.expectEqual(big, n.big_limbs != null);
    const s = try n.formatDecimal(gpa);
    defer gpa.free(s);
    try testing.expectEqualStrings(text, s);
    // The same number through the values of the runtime.
    var h: leanfran.rt.Heap = .init(.{ .gpa = gpa });
    defer h.deinit();
    const b = leanfran.rt.bigint;
    const v = try if (T == Nat) b.natFromPublic(&h, n) else b.intFromPublic(&h, n);
    var back = try if (T == Nat) b.natToPublic(gpa, v) else b.intToPublic(gpa, v);
    defer back.deinit(gpa);
    try testing.expect(n.eql(back));
    try testing.expectEqual(big, back.big_limbs != null);
    h.dec(v);
    try testing.expectEqual(0, h.live);
}

test "Nat and Int in decimal" {
    const gpa = testing.allocator;
    for ([_][]const u8{ "0", "9223372036854775807", "9223372036854775808", "18446744073709551615" }) |t| try roundTrip(Nat, gpa, t, false);
    for ([_][]const u8{ "18446744073709551616", "340282366920938463463374607431768211456" }) |t| {
        try roundTrip(Nat, gpa, t, true);
        try testing.checkAllAllocationFailures(gpa, natFailure, .{t});
    }
    for ([_][]const u8{ "0", "-1", "2147483648", "-2147483649", "9223372036854775807", "-9223372036854775808" }) |t| try roundTrip(Int, gpa, t, false);
    for ([_][]const u8{ "9223372036854775808", "-9223372036854775809", "-340282366920938463463374607431768211456" }) |t| try roundTrip(Int, gpa, t, true);
    for ([_][]const u8{ "", "-", "+1", "1_0", " 1", "0x1" }) |t| {
        try testing.expectError(error.Invalid, Nat.parseDecimal(gpa, t));
        try testing.expectError(error.Invalid, Int.parseDecimal(gpa, t));
    }
    var zero = try Int.parseDecimal(gpa, "-0");
    defer zero.deinit(gpa);
    try testing.expectEqual(0, zero.toI64());
    try testing.expectEqual(.lt, Int.fromI64(-3).order(.fromI64(2)));
    try testing.expectEqual(.gt, Nat.fromU64(3).order(.fromU64(2)));
}

fn natFailure(gpa: std.mem.Allocator, text: []const u8) !void {
    return roundTrip(Nat, gpa, text, true);
}

test "leanWith accepts a current block" {
    const Gen = struct {
        pub const leanfran_block: leanfran.Block = .{ .name = "Main", .uses = &.{"Base"}, .source = "def x := 1\n" };
        pub const x = 1;
    };
    try testing.expectEqual(1, leanfran.leanWith(Gen, .{ .uses = &.{"Base"} }, "def x := 1\n").x);
}
