//! JSON Schemas of descriptors, with the keys of every object sorted.

const std = @import("std");
const lf = @import("leanfran.zig");
const marshal = @import("marshal.zig");
const json = @import("json.zig");

const Allocator = std.mem.Allocator;
const Desc = marshal.Desc;
const Target = lf.SchemaTarget;

pub fn jsonSchema(comptime T: type, gpa: Allocator, target: Target) Allocator.Error![]u8 {
    return jsonSchemaWith(comptime marshal.defaultDesc(T), gpa, target);
}

/// The text of the schema, in memory of `gpa`. It accepts what `fromJson` accepts, except for
/// propositions that no keyword expresses.
pub fn jsonSchemaWith(comptime desc: Desc, gpa: Allocator, target: Target) Allocator.Error![]u8 {
    return render(&desc, gpa, target);
}

fn render(desc: *const Desc, gpa: Allocator, target: Target) Allocator.Error![]u8 {
    var arena: std.heap.ArenaAllocator = .init(gpa);
    defer arena.deinit();
    var s: Schema = .{
        .arena = arena.allocator(),
        .key = if (target == .draft_2020_12) "$defs" else "definitions",
        .openapi = target == .openapi_3_0,
    };
    var root = try s.describe(desc.*);
    // Before Draft 2019-09, the keys next to a $ref have no effect.
    if (target != .draft_2020_12 and root.contains("$ref")) {
        root = try s.object(&.{.{ "allOf", try s.array(&.{.{ .object = root }}) }});
    }
    switch (target) {
        .draft_2020_12 => try root.put(s.arena, "$schema", .{ .string = "https://json-schema.org/draft/2020-12/schema" }),
        .draft_07 => try root.put(s.arena, "$schema", .{ .string = "http://json-schema.org/draft-07/schema#" }),
        .openapi_3_0 => {},
    }
    if (s.definitions.count() > 0) try root.put(s.arena, s.key, .{ .object = s.definitions });

    var out: std.ArrayList(u8) = .empty;
    errdefer out.deinit(gpa);
    try write(&out, gpa, .{ .object = root });
    return out.toOwnedSlice(gpa);
}

const Node = union(enum) {
    null,
    true,
    false,
    /// The text of the number.
    number: []const u8,
    string: []const u8,
    array: []const Node,
    object: Object,
};

const Object = std.array_hash_map.String(Node);

fn write(out: *std.ArrayList(u8), gpa: Allocator, node: Node) Allocator.Error!void {
    switch (node) {
        .null, .true, .false => try out.appendSlice(gpa, @tagName(node)),
        .number => |text| try out.appendSlice(gpa, text),
        .string => |text| try json.writeString(out, gpa, text),
        .array => |items| {
            try out.append(gpa, '[');
            for (items, 0..) |x, i| {
                if (i > 0) try out.append(gpa, ',');
                try write(out, gpa, x);
            }
            try out.append(gpa, ']');
        },
        .object => |fields| {
            const keys = try sortedKeys(gpa, fields);
            defer gpa.free(keys);
            try out.append(gpa, '{');
            for (keys, 0..) |key, i| {
                if (i > 0) try out.append(gpa, ',');
                try json.writeString(out, gpa, key);
                try out.append(gpa, ':');
                try write(out, gpa, fields.get(key).?);
            }
            try out.append(gpa, '}');
        },
    }
}

fn sortedKeys(gpa: Allocator, fields: Object) Allocator.Error![][]const u8 {
    const keys = try gpa.dupe([]const u8, fields.keys());
    std.mem.sort([]const u8, keys, {}, struct {
        fn less(_: void, a: []const u8, b: []const u8) bool {
            return std.mem.lessThan(u8, a, b);
        }
    }.less);
    return keys;
}

/// Exactly the strings that `fromJson` reads as bytes.
const base64_pattern =
    \\^(?:[A-Za-z0-9+/]{4})*(?:[A-Za-z0-9+/][AQgw]==|[A-Za-z0-9+/]{2}[AEIMQUYcgkosw048]=)?(?![\s\S])
;

const Entry = struct { []const u8, Node };

const Schema = struct {
    arena: Allocator,
    /// The key of the definitions.
    key: []const u8,
    openapi: bool,
    /// The names of the types around the current one.
    open: std.array_hash_map.String(void) = .empty,
    /// The types that a reference names; `null` until such a type is complete.
    definitions: Object = .empty,

    fn object(s: *Schema, entries: []const Entry) Allocator.Error!Object {
        var o: Object = .empty;
        for (entries) |e| try o.put(s.arena, e[0], e[1]);
        return o;
    }

    fn array(s: *Schema, items: []const Node) Allocator.Error!Node {
        return .{ .array = try s.arena.dupe(Node, items) };
    }

    fn oneOf(s: *Schema, items: []const Node) Allocator.Error!Object {
        return s.object(&.{.{ "oneOf", try s.array(items) }});
    }

    /// An object with exactly the keys of `properties`.
    fn closed(s: *Schema, properties: Object) Allocator.Error!Node {
        var o = try s.object(&.{
            .{ "type", .{ .string = "object" } },
            .{ "properties", .{ .object = properties } },
            .{ "additionalProperties", .false },
        });
        // Draft 4, the base of OpenAPI 3.0, has no empty "required".
        if (properties.count() > 0) {
            const required = try s.arena.alloc(Node, properties.count());
            for (try sortedKeys(s.arena, properties), required) |key, *x| x.* = .{ .string = key };
            try o.put(s.arena, "required", .{ .array = required });
        }
        return .{ .object = o };
    }

    fn integer(s: *Schema, min: ?[]const u8, max: ?[]const u8) Allocator.Error!Object {
        var o = try s.object(&.{.{ "type", .{ .string = "integer" } }});
        if (min) |x| try o.put(s.arena, "minimum", .{ .number = x });
        if (max) |x| try o.put(s.arena, "maximum", .{ .number = x });
        return o;
    }

    fn fixed(s: *Schema, comptime I: type) Allocator.Error!Object {
        return s.integer(
            std.fmt.comptimePrint("{d}", .{std.math.minInt(I)}),
            std.fmt.comptimePrint("{d}", .{std.math.maxInt(I)}),
        );
    }

    fn float(s: *Schema, comptime max: []const u8) Allocator.Error!Object {
        return s.object(&.{
            .{ "type", .{ .string = "number" } },
            .{ "minimum", .{ .number = "-" ++ max } },
            .{ "maximum", .{ .number = max } },
        });
    }

    fn describe(s: *Schema, desc: Desc) Allocator.Error!Object {
        switch (desc) {
            .ref => |f| return s.describe(f()),
            .unit => {
                if (!s.openapi) return s.object(&.{.{ "type", .{ .string = "null" } }});
                return s.object(&.{
                    .{ "type", .{ .string = "string" } },
                    .{ "nullable", .true },
                    .{ "enum", try s.array(&.{.null}) },
                });
            },
            .bool_ => return s.object(&.{.{ "type", .{ .string = "boolean" } }}),
            inline .uint8, .uint16, .uint32, .uint64, .usize_, .int8, .int16, .int32, .int64, .isize_ => |_, kind| {
                return s.fixed(marshal.FixedInt(kind));
            },
            .nat => return s.integer("0", null),
            .int => return s.integer(null, null),
            .fin => |f| return s.integer("0", try s.arena.print("{d}", .{@as(i128, f.bound) - 1})),
            .float => return s.float("1.7976931348623157e308"),
            .float32 => return s.float("3.4028234663852886e38"),
            .char => return s.object(&.{
                .{ "type", .{ .string = "string" } },
                .{ "minLength", .{ .number = "1" } },
                .{ "maxLength", .{ .number = "1" } },
            }),
            .string => return s.object(&.{.{ "type", .{ .string = "string" } }}),
            .bytes => return s.object(&.{
                .{ "type", .{ .string = "string" } },
                .{ "pattern", .{ .string = base64_pattern } },
                if (s.openapi) .{ "format", .{ .string = "byte" } } else .{ "contentEncoding", .{ .string = "base64" } },
            }),
            .option => |d| return s.oneOf(&.{ try s.closed(.empty), try s.single("value", d) }),
            .prod => |p| return (try s.closed(try s.object(&.{
                .{ "fst", .{ .object = try s.describe(p.fst.*) } },
                .{ "snd", .{ .object = try s.describe(p.snd.*) } },
            }))).object,
            .except => |e| return s.oneOf(&.{ try s.single("error", e.err), try s.single("value", e.ok) }),
            .list, .array => |d| return s.object(&.{
                .{ "type", .{ .string = "array" } },
                .{ "items", .{ .object = try s.describe(d.*) } },
            }),
            .subtype => |t| return s.bounded(try s.describe(t.inner.*), t.bounds),
            .record => |r| {
                if (try s.enter(r.lean_name)) |ref| return ref;
                return s.leave(r.lean_name, (try s.fields(r.fields)).object);
            },
            .enum_ => |e| {
                if (try s.enter(e.lean_name)) |ref| return ref;
                const choices = try s.arena.alloc(Node, e.variants.len);
                for (e.variants, choices) |v, *x| x.* = try s.tag(v.json_name);
                return s.leave(e.lean_name, try s.choose(choices));
            },
            .sum => |t| {
                if (try s.enter(t.lean_name)) |ref| return ref;
                const choices = try s.arena.alloc(Node, t.variants.len);
                for (t.variants, choices) |v, *x| x.* = try s.closed(try s.object(&.{
                    .{ "ctor", try s.tag(v.json_name) },
                    .{ "fields", try s.fields(v.fields) },
                }));
                return s.leave(t.lean_name, try s.choose(choices));
            },
        }
    }

    fn single(s: *Schema, key: []const u8, desc: *const Desc) Allocator.Error!Node {
        return s.closed(try s.object(&.{.{ key, .{ .object = try s.describe(desc.*) } }}));
    }

    fn fields(s: *Schema, list: []const marshal.Field) Allocator.Error!Node {
        var o: Object = .empty;
        for (list) |f| {
            try o.put(s.arena, f.json_name, .{ .object = try s.bounded(try s.describe(f.desc), f.bounds) });
        }
        return s.closed(o);
    }

    fn tag(s: *Schema, name: []const u8) Allocator.Error!Node {
        return .{ .object = try s.object(&.{
            .{ "type", .{ .string = "string" } },
            .{ "enum", try s.array(&.{.{ .string = name }}) },
        }) };
    }

    fn choose(s: *Schema, choices: []const Node) Allocator.Error!Object {
        return if (choices.len == 1) choices[0].object else s.oneOf(choices);
    }

    /// A reference to the named type if it is around this place or has a definition.
    fn enter(s: *Schema, name: []const u8) Allocator.Error!?Object {
        if (!s.open.contains(name) and !s.definitions.contains(name)) {
            try s.open.put(s.arena, name, {});
            return null;
        }
        const slot = try s.definitions.getOrPut(s.arena, name);
        if (!slot.found_existing) slot.value_ptr.* = .null;
        return try s.reference(name);
    }

    /// The schema of the named type, or a reference to it if something in it needs the definition.
    fn leave(s: *Schema, name: []const u8, schema: Object) Allocator.Error!Object {
        _ = s.open.swapRemove(name);
        const definition = s.definitions.getPtr(name) orelse return schema;
        definition.* = .{ .object = schema };
        return s.reference(name);
    }

    fn reference(s: *Schema, name: []const u8) Allocator.Error!Object {
        return s.object(&.{.{ "$ref", .{ .string = try s.arena.print("#/{s}/{s}", .{ s.key, name }) } }});
    }

    fn bounded(s: *Schema, base: Object, b: marshal.Bounds) Allocator.Error!Object {
        var o = base;
        if (b.min) |x| try s.tighten(&o, "minimum", "exclusiveMinimum", x, false);
        if (b.max) |x| try s.tighten(&o, "maximum", "exclusiveMaximum", x, false);
        if (b.exclusive_min) |x| try s.tighten(&o, "minimum", "exclusiveMinimum", x, true);
        if (b.exclusive_max) |x| try s.tighten(&o, "maximum", "exclusiveMaximum", x, true);
        inline for (.{
            .{ "minLength", b.min_len },
            .{ "maxLength", b.max_len },
            .{ "minItems", b.min_items },
            .{ "maxItems", b.max_items },
        }) |limit| {
            if (limit[1]) |n| try s.tighten(&o, limit[0], "", try s.arena.print("{d}", .{n}), false);
        }
        return o;
    }

    /// Adds a limit unless the schema has a stricter one. OpenAPI 3.0 marks an exclusive limit with
    /// a boolean next to `minimum` or `maximum`; the other dialects have a number of its own.
    fn tighten(s: *Schema, o: *Object, key: []const u8, flag: []const u8, limit: []const u8, exclusive: bool) Allocator.Error!void {
        const k = if (exclusive and !s.openapi) flag else key;
        if (o.get(k)) |old| {
            const upper = std.mem.startsWith(u8, key, "max");
            // The bounds of a float have a fraction or an exponent, which only a float compares.
            const is_float = if (o.get("type")) |t| t == .string and std.mem.eql(u8, t.string, "number") else false;
            const order = if (is_float) orderFloat(old.number, limit) else orderDecimal(old.number, limit);
            if (order == if (upper) std.math.Order.lt else std.math.Order.gt) return;
            if (order != .eq and s.openapi) _ = o.swapRemove(flag);
        }
        try o.put(s.arena, k, .{ .number = limit });
        if (exclusive and s.openapi) try o.put(s.arena, flag, .true);
    }
};

/// Compares integers without leading zeros.
fn orderDecimal(a: []const u8, b: []const u8) std.math.Order {
    const negative = a[0] == '-';
    if (negative != (b[0] == '-')) return if (negative) .lt else .gt;
    const magnitude = if (a.len != b.len) std.math.order(a.len, b.len) else std.mem.order(u8, a, b);
    return if (negative) magnitude.invert() else magnitude;
}

fn orderFloat(a: []const u8, b: []const u8) std.math.Order {
    const x = std.fmt.parseFloat(f128, a) catch unreachable;
    return std.math.order(x, std.fmt.parseFloat(f128, b) catch unreachable);
}

test "a limit of a float is no decimal integer" {
    const gpa = std.testing.allocator;
    const text = try jsonSchemaWith(.{ .subtype = .{ .inner = &.float32, .bounds = .{ .min = "-5", .max = "1000" } } }, gpa, .draft_07);
    defer gpa.free(text);
    try std.testing.expect(std.mem.find(u8, text, "\"minimum\":-5,") != null);
    try std.testing.expect(std.mem.find(u8, text, "\"maximum\":1000,") != null);
}

test orderDecimal {
    try std.testing.expectEqual(.lt, orderDecimal("-10", "-9"));
    try std.testing.expectEqual(.lt, orderDecimal("-1", "0"));
    try std.testing.expectEqual(.gt, orderDecimal("10", "9"));
    try std.testing.expectEqual(.eq, orderDecimal("18446744073709551616", "18446744073709551616"));
}
