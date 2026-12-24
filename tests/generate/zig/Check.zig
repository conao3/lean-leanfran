//! Calls the functions of `Contract.lean`, and prints the JSON Schema of `Ticket`.

const std = @import("std");
const lf = @import("leanfran");
const Contract = @import("contract.zig");

fn check(ok: bool) !void {
    if (!ok) return error.CheckFailed;
}

const zeros = @as([400]u8, @splat('0'));

const Checker = struct {
    gpa: std.mem.Allocator,
    diag: lf.Diagnostics = .{},

    fn call(c: *Checker) lf.Call {
        c.diag.clear();
        return .{ .gpa = c.gpa, .diag = &c.diag };
    }

    /// Checks that `result` is `error.Invalid` at `path`.
    fn invalid(c: *Checker, path: []const u8, result: anytype) !void {
        if (result) |value| {
            lf.free(c.gpa, value);
            std.debug.print("accepted an invalid value at {s}\n", .{path});
            return error.CheckFailed;
        } else |err| {
            if (err == error.Invalid and std.mem.eql(u8, c.diag.path(), path)) return;
            std.debug.print("expected {s}, found {t} at {s}: {s}\n", .{ path, err, c.diag.path(), c.diag.message() });
            return error.CheckFailed;
        }
    }

    fn parse(c: *Checker, comptime T: type, text: []const u8) lf.Error!T {
        return lf.fromJson(T, c.call(), text);
    }

    /// Checks that `function` returns its argument, also after a way through JSON.
    fn identity(c: *Checker, comptime function: anytype, value: anytype) !void {
        const T = @TypeOf(value);
        const same = try function(c.call(), value);
        defer lf.free(c.gpa, same);
        try std.testing.expectEqualDeep(value, @as(T, same));
        const text = try lf.toJson(c.call(), value);
        defer c.gpa.free(text);
        const read = try c.parse(T, text);
        defer lf.free(c.gpa, read);
        try std.testing.expectEqualDeep(value, read);
    }
};

pub fn main(init: std.process.Init) !void {
    var debug: std.heap.DebugAllocator(.{}) = .init;
    defer if (debug.deinit() != .ok) @panic("a leak");
    const gpa = debug.allocator();
    var c: Checker = .{ .gpa = gpa };
    @setEvalBranchQuota(10_000);
    std.testing.refAllDecls(Contract);

    var huge = try lf.Nat.parseDecimal(gpa, "1" ++ zeros);
    defer huge.deinit(gpa);
    var negative = try lf.Int.parseDecimal(gpa, "-1" ++ zeros);
    defer negative.deinit(gpa);
    const row: Contract.Row = .{ .label = "🍎\x00", .active = true, .count = huge, .delta = negative };
    try c.identity(Contract.record, row);
    try c.identity(Contract.variant, @as(Contract.Choice, .{ .row = .{ .value = row } }));
    try c.identity(Contract.variant, @as(Contract.Choice, .empty));

    const containers = try Contract.containers(c.call(), &.{&.{ null, 255 }});
    defer lf.free(gpa, containers);
    try std.testing.expectEqualDeep(@as([]const []const ?u8, &.{&.{ null, 255 }}), containers);

    try c.invalid("$.x", Contract.finite(c.call(), .{ .value = 256 }));
    try check((try Contract.finite(c.call(), try .init(255))).value == 255);

    const widths = try Contract.widths(c.call(), 255, -128, std.math.maxInt(u64), std.math.minInt(i64));
    try check(widths[0] == 255 and widths[1][0] == -128);
    try check(widths[1][1][0] == std.math.maxInt(u64) and widths[1][1][1] == std.math.minInt(i64));

    const alias: ??lf.Nat = try Contract.aliasResult(c.call(), .fromU64(3));
    try check(alias.?.?.eql(.fromU64(3)));
    const some: ?void = {};
    try check(try Contract.optionalUnit(c.call(), some) != null);
    try check(try Contract.optionalUnit(c.call(), null) == null);

    const values = [_]??lf.Nat{ null, @as(?lf.Nat, null), .fromU64(0) };
    const texts = [_][]const u8{ "{}", "{\"value\":{}}", "{\"value\":{\"value\":0}}" };
    for (values, texts) |value, expected| {
        try std.testing.expectEqualDeep(value, try Contract.nested(c.call(), value));
        const patch: Contract.Patch = .{ .value = value };
        try c.identity(Contract.patchValue, patch);
        const text = try lf.toJson(c.call(), patch);
        defer gpa.free(text);
        const whole = try gpa.print("{{\"value\":{s}}}", .{expected});
        defer gpa.free(whole);
        try std.testing.expectEqualStrings(whole, text);
    }
    try c.invalid("$.value", c.parse(Contract.Patch, "{}"));
    try c.invalid("$.value", c.parse(Contract.Patch, "{\"value\":null}"));

    try c.invalid("$.x", Contract.refined(c.call(), .fromU64(5)));
    try check((try Contract.refined(c.call(), .fromU64(4))).eql(.fromU64(4)));

    const Ticket = Contract.Ticket;
    const ticket: Ticket = .{ .count = .fromU64(2), .label = "é猫🌱" };
    try lf.validate(c.call(), ticket);
    try c.identity(Contract.checked, ticket);
    try c.invalid("$.allowed", c.parse(Ticket, "{\"count\":4,\"label\":\"ok\"}"));
    try c.invalid("$.short", lf.validate(c.call(), Ticket{ .count = .fromU64(2), .label = "abcd" }));
    try c.invalid("$.count", c.parse(Ticket, "{\"count\":1,\"co\\u0075nt\":2,\"label\":\"\"}"));
    try c.invalid("$.label", c.parse(Ticket, "{\"count\":1,\"label\":\"\\ud800\"}"));
    try c.invalid("$.count", c.parse(Ticket, "{\"count\":1e0,\"label\":\"\"}"));
    try c.invalid("$.extra", c.parse(Ticket, "{\"count\":1,\"label\":\"\",\"extra\":0}"));

    // A literal skips every check until a function takes it.
    const invalid = [_]struct { []const u8, Ticket }{
        .{ "positive", .{ .count = .{}, .label = "" } },
        .{ "limited", .{ .count = .fromU64(8), .label = "" } },
        .{ "allowed", .{ .count = .fromU64(4), .label = "" } },
        .{ "short", .{ .count = .fromU64(1), .label = "four" } },
        .{ "label", .{ .count = .fromU64(1), .label = "\xff" } },
    };
    for (invalid) |case| {
        var buffer: [64]u8 = undefined;
        const field, const value = case;
        try c.invalid(try std.mem.print(&buffer, "$.x.{s}", .{field}), Contract.checked(c.call(), value));
        try c.invalid(try std.mem.print(&buffer, "$.{s}", .{field}), lf.toJson(c.call(), value));
    }

    const io: lf.IoCall = .{ .gpa = gpa, .io = init.io, .diag = &c.diag };
    const bytes = try Contract.binary(io, .{ .data = &.{ 0, 255 } });
    defer lf.free(gpa, bytes);
    try check(std.mem.eql(u8, bytes.data, &.{ 0, 255 }));
    var basic = try Contract.basic(io, huge);
    defer basic.deinit(gpa);
    try check(basic.eql(huge));

    const schema = try lf.jsonSchema(Ticket, gpa, .draft_2020_12);
    defer gpa.free(schema);
    try std.Io.File.stdout().writeStreamingAll(init.io, schema);
    try std.Io.File.stdout().writeStreamingAll(init.io, "\n");
}
