//! Values that pass between the modules of a project.

const std = @import("std");
const lf = @import("leanfran");
const area = @import("generated/area.zig");
const choice = @import("generated/choice.zig");
const nested = @import("generated/nested.zig");
const report = @import("generated/report.zig");
const same = @import("generated/same.zig");
const shapes = @import("generated/shape_types.zig");
const external = @import("external/choice.zig");
const settings = @import("external/settings.zig");
const deep = @import("external/deep.zig");
const inner = @import("external/inner.zig");

const expect = std.testing.expect;

fn nat(n: u64) lf.Nat {
    return .fromU64(n);
}

fn expectNat(expected: u64, actual: lf.Nat) !void {
    try expect(actual.eql(nat(expected)));
}

test "every declaration compiles" {
    inline for (.{ area, choice, nested, report, same, shapes, external, settings, deep, inner }) |module| {
        std.testing.refAllDecls(module);
    }
}

test "modules share their types" {
    const cx: lf.Call = .{ .gpa = std.testing.allocator };
    const point: shapes.Point = .{ .x = nat(1), .y = nat(2) };
    const rect = try area.place(cx, .{ .point = point });
    defer lf.free(cx.gpa, rect);
    const line: report.Line = .{ .label = "sample", .origin = point, .size = rect };

    const text = try lf.toJson(cx, line);
    defer cx.gpa.free(text);
    const read = try lf.fromJson(report.Line, cx, text);
    defer lf.free(cx.gpa, read);
    try std.testing.expectEqualDeep(line, read);

    try expectNat(24, try report.total(cx, &.{ line, line }));
    try expectNat(12, try area.area(cx, rect));
    try expect(try report.status(cx, try area.packet(cx, .ready)) == .ready);
    try expect(try report.boolean(cx, .{ .payload = true }));
    const count: shapes.Counter = try area.count(cx, .{ .value = 1 });
    try expect(count.value == 2);
    try expect(try area.shapeCount(cx, .{ .count = 1 }) == 1);
    try expect(try report.grams(cx, try area.weigh(cx, 1)) == 1);
    try expectNat(2, try same.twice(cx, nat(0)));
    try expectNat(1, try same.Same(cx, nat(0)));
}

test "bindings name the types of other directories" {
    const cx: lf.Call = .{ .gpa = std.testing.allocator };
    const flag: external.Flag = .{ .enabled = true };
    const returned: external.Flag = try report.externalFlag(cx, flag);
    try expect(returned.enabled);
    const local: choice.Flag = try area.mainFlag(cx, .{ .enabled = false });
    try expect(!local.enabled);
    comptime std.debug.assert(external.Flag != choice.Flag);

    const level: settings.Level = try report.setting(cx, .{ .value = 2 });
    try expect(level.value == 2);
    const into: inner.Point = try nested.into(cx, deep.Point{ .x = nat(1) });
    try expectNat(2, into.y);
    const out: deep.Point = try nested.out(cx, inner.Point{ .y = nat(1) });
    try expectNat(2, out.x);
}
