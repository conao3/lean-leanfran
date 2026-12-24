//! Prints, for `check_schema.py`, lines of a name, a dialect or `value`, and a JSON text.

const std = @import("std");
const lf = @import("leanfran");
const types = @import("types.zig");
const support = @import("support.zig");

const limits: types.Limits = .{
    .json_schema = 3,
    .to_json = "\u{732B}",
    .from_json = &.{ .fromU64(1), .fromU64(2) },
    .xs = &.{true},
    .big = .{ .big_limbs = &.{ 0, 1 } },
    .inline_value = .fromU64(3),
};

const samples = .{
    .{ "Packet", support.packet },
    .{ "Limits", limits },
    .{ "Row", support.row },
    .{ "Choice", types.Choice{ .row = .{ .value = support.row } } },
    .{ "Ticket", types.Ticket{ .count = .fromU64(2), .label = "\u{E9}\u{732B}\u{1F331}" } },
    .{ "Patch", types.Patch{ .value = @as(?u64, null) } },
    .{ "Expr", support.expr },
    .{ "Forest", types.Forest{ .more = .{ .grove = &.{ .trees = .fromU64(1), .next = .empty } } } },
    .{ "Mixed", support.mixed },
    .{ "Floats", @as([]const f32, &.{
        std.math.floatMax(f32),
        -std.math.floatMax(f32),
        std.math.nextAfter(f32, std.math.floatMax(f32), 0),
        std.math.nextAfter(f32, -std.math.floatMax(f32), 0),
        std.math.nextAfter(f32, 0, 1),
        std.math.nextAfter(f32, 1, 2),
    }) },
    .{ "Doubles", @as([]const f64, &.{ std.math.floatMax(f64), -std.math.floatMax(f64) }) },
    .{ "Fin", lf.Fin(256){ .value = 255 } },
    .{ "Pair", @as(struct { u8, i8, u64, i64 }, .{ 255, -128, 3, std.math.minInt(i64) }) },
};

pub fn main(init: std.process.Init) !void {
    const gpa = init.gpa;
    var out: std.ArrayList(u8) = .empty;
    defer out.deinit(gpa);
    inline for (samples) |sample| {
        const name, const value = sample;
        const text = try lf.toJson(.{ .gpa = gpa }, value);
        defer lf.free(gpa, text);
        try out.print(gpa, "{s}\tvalue\t{s}\n", .{ name, text });
        for ([_]lf.SchemaTarget{ .draft_2020_12, .draft_07, .openapi_3_0 }) |target| {
            const schema = try lf.jsonSchema(@TypeOf(value), gpa, target);
            defer lf.free(gpa, schema);
            try out.print(gpa, "{s}\t{t}\t{s}\n", .{ name, target, schema });
        }
    }
    try std.Io.File.stdout().writeStreamingAll(init.io, out.items);
}
