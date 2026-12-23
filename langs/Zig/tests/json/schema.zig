const std = @import("std");
const lf = @import("leanfran");
const types = @import("types.zig");
const support = @import("support.zig");
const testing = std.testing;

fn expectSchema(expected: []const u8, comptime desc: lf.Desc, target: lf.SchemaTarget) !void {
    const text = try lf.jsonSchemaWith(desc, testing.allocator, target);
    defer testing.allocator.free(text);
    try testing.expectEqualStrings(expected, text);
}

test "a record with limits" {
    const label = "\"label\":{\"maxLength\":3,\"type\":\"string\"}},\"required\":[\"count\",\"label\"],\"type\":\"object\"}";
    const start = "{\"$schema\":\"https://json-schema.org/draft/2020-12/schema\",\"additionalProperties\":false,\"properties\":{\"count\":";
    try expectSchema(start ++ "{\"exclusiveMinimum\":0,\"maximum\":7,\"minimum\":0,\"type\":\"integer\"}," ++ label, types.Ticket.leanfran_desc, .draft_2020_12);
    try expectSchema("{\"additionalProperties\":false,\"properties\":{\"count\":" ++
        "{\"exclusiveMinimum\":true,\"maximum\":7,\"minimum\":0,\"type\":\"integer\"}," ++ label, types.Ticket.leanfran_desc, .openapi_3_0);
}

test "the stricter limit counts" {
    const S = struct {
        fn within(comptime inner: *const lf.Desc, comptime bounds: lf.Bounds) lf.Desc {
            return .{ .subtype = .{ .inner = inner, .bounds = bounds } };
        }
    };
    const a = comptime S.within(&.uint8, .{ .exclusive_min = "2", .max = "300" });
    try expectSchema("{\"exclusiveMinimum\":true,\"maximum\":255,\"minimum\":2,\"type\":\"integer\"}", a, .openapi_3_0);
    try expectSchema("{\"maximum\":255,\"minimum\":3,\"type\":\"integer\"}", comptime S.within(&a, .{ .min = "3" }), .openapi_3_0);
    try expectSchema("{\"exclusiveMinimum\":true,\"maximum\":255,\"minimum\":2,\"type\":\"integer\"}", comptime S.within(&a, .{ .min = "2" }), .openapi_3_0);
    try expectSchema("{\"exclusiveMinimum\":true,\"maximum\":255,\"minimum\":2,\"type\":\"integer\"}", comptime S.within(&a, .{ .exclusive_min = "1" }), .openapi_3_0);
    try expectSchema("{\"$schema\":\"http://json-schema.org/draft-07/schema#\",\"exclusiveMinimum\":2,\"maximum\":255,\"minimum\":0,\"type\":\"integer\"}", a, .draft_07);
}

test "scalars" {
    try expectSchema("{\"maximum\":127,\"minimum\":-128,\"type\":\"integer\"}", .int8, .openapi_3_0);
    try expectSchema("{\"maximum\":18446744073709551615,\"minimum\":0,\"type\":\"integer\"}", .usize_, .openapi_3_0);
    try expectSchema("{\"maximum\":255,\"minimum\":0,\"type\":\"integer\"}", .{ .fin = .{ .bound = 256 } }, .openapi_3_0);
    try expectSchema("{\"maximum\":-1,\"minimum\":0,\"type\":\"integer\"}", .{ .fin = .{ .bound = 0 } }, .openapi_3_0);
    try expectSchema("{\"enum\":[null],\"nullable\":true,\"type\":\"string\"}", .unit, .openapi_3_0);
    try expectSchema("{\"$schema\":\"http://json-schema.org/draft-07/schema#\",\"type\":\"null\"}", .unit, .draft_07);
    try expectSchema("{\"maxLength\":1,\"minLength\":1,\"type\":\"string\"}", .char, .openapi_3_0);
    try expectSchema("{\"maximum\":3.4028234663852886e38,\"minimum\":-3.4028234663852886e38,\"type\":\"number\"}", .float32, .openapi_3_0);
}

test "recursive types have definitions" {
    const gpa = testing.allocator;
    for ([_]lf.SchemaTarget{ .draft_2020_12, .draft_07, .openapi_3_0 }) |target| {
        const text = try lf.jsonSchema(types.Forest, gpa, target);
        defer gpa.free(text);
        const json = try std.json.parseFromSlice(std.json.Value, gpa, text, .{});
        defer json.deinit();
        const latest = target == .draft_2020_12;
        const defs = json.value.object.get(if (latest) "$defs" else "definitions").?.object;
        // `Grove` needs no definition, because only `Forest` contains it.
        try testing.expectEqual(1, defs.count());
        try testing.expect(defs.get("Boundaries.Forest").? == .object);
        try testing.expectEqual(latest, json.value.object.get("$ref") != null);
        try testing.expectEqual(!latest, json.value.object.get("allOf") != null);
    }
}

fn render(args: struct { std.mem.Allocator, lf.SchemaTarget }, comptime T: type, comptime desc: lf.Desc, value: T) !void {
    _ = value;
    const Run = struct {
        fn run(gpa: std.mem.Allocator, target: lf.SchemaTarget) !void {
            const text = try lf.jsonSchemaFor(desc, gpa, target);
            defer lf.free(gpa, text);
            try testing.expect(try std.json.validate(testing.allocator, text));
        }
    };
    try testing.checkAllAllocationFailures(args[0], Run.run, .{args[1]});
}

test "schemas free everything when memory runs out" {
    for ([_]lf.SchemaTarget{ .draft_2020_12, .draft_07, .openapi_3_0 }) |target| {
        try support.forAll(render, .{ testing.allocator, target });
    }
}
