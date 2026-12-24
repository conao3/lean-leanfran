const std = @import("std");
const lf = @import("leanfran");
const types = @import("types.zig");
const support = @import("support.zig");
const testing = std.testing;
const rt = lf.rt;
const expectInvalid = support.expectInvalid;

fn roundTrip(gpa: std.mem.Allocator, comptime T: type, comptime desc: lf.Desc, value: T) !void {
    const cx: lf.Call = .{ .gpa = gpa };
    try lf.validateWith(cx, desc, value);
    var h: rt.Heap = .init(cx);
    defer h.deinit();
    var path: lf.PathBuf = .init();
    const v = try lf.toLean(&h, desc, value, &path);
    try testing.expectEqualStrings("$", path.slice());
    const back = try lf.fromLean(&h, gpa, T, desc, v);
    defer lf.free(gpa, back);
    try support.expectSame(T, value, back);
    h.dec(v);
    try testing.expectEqual(0, h.live);

    const r = try lf.toRepr(&h, desc, value, &path);
    const again = try lf.fromRepr(&h, gpa, T, desc, r);
    defer lf.free(gpa, again);
    try support.expectSame(T, value, again);
}

test "values come back from Lean" {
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

test "conversions free everything when memory runs out" {
    try support.forAll(failures, testing.allocator);
}

test "objects have the layout of the IR" {
    var h: rt.Heap = .init(.{ .gpa = testing.allocator });
    defer h.deinit();
    var path: lf.PathBuf = .init();
    const o = rt.object;

    const row = try lf.toLean(&h, types.Row.leanfran_desc, support.row, &path);
    try testing.expectEqual(3, o.lean_ctor_num_objs(row));
    try testing.expectEqualStrings(support.row.label, rt.string.bytes(o.lean_ctor_get(row, 0)));
    try testing.expectEqual(1, o.lean_ctor_get_uint8(row, 24));

    const m = try lf.toLean(&h, types.Mixed.leanfran_desc, support.mixed, &path);
    try testing.expectEqual(std.math.maxInt(usize), o.lean_ctor_get_usize(m, 1));
    try testing.expectEqual(@as(u16, @bitCast(@as(i16, -128))), o.lean_ctor_get_uint16(m, 40));

    // A structure of one field is the field, and a constructor without fields is its tag.
    const some = try lf.toLean(&h, types.Patch.leanfran_desc, types.Patch{ .value = 7 }, &path);
    try testing.expectEqual(1, o.lean_obj_tag(some));
    try testing.expectEqual(7, o.lean_unbox_uint64(o.lean_ctor_get(o.lean_ctor_get(some, 0), 0)));
    try testing.expectEqual(rt.box(0), try lf.toLean(&h, types.Patch.leanfran_desc, types.Patch{ .value = null }, &path));
    try testing.expectEqual(rt.box(0), try lf.toLean(&h, types.Choice.leanfran_desc, @as(types.Choice, .empty), &path));
    try testing.expectEqual(rt.box(1), try lf.toLean(&h, types.Color.leanfran_desc, types.Color.green, &path));

    const text: []const u8 = "ab";
    try testing.expectEqual(o.tag_string, rt.value.ptr(try lf.toLean(&h, .string, text, &path)).tag);
    try testing.expectEqual(o.tag_array, rt.value.ptr(try lf.toLean(&h, .{ .array = &.uint8 }, text, &path)).tag);
    const list = try lf.toLean(&h, .{ .list = &.uint8 }, text, &path);
    try testing.expectEqual(1, o.lean_obj_tag(list));
    try testing.expectEqual(rt.box('a'), o.lean_ctor_get(list, 0));
    try testing.expectEqual(rt.box(0), o.lean_ctor_get(o.lean_ctor_get(list, 1), 1));
}

test "hand-made invalid values" {
    const Ticket = types.Ticket;
    const ticket = Ticket.leanfran_desc;
    try expectInvalid("$.positive", ticket, Ticket{ .count = .{}, .label = "" });
    try expectInvalid("$.limited", ticket, Ticket{ .count = .fromU64(8), .label = "" });
    try expectInvalid("$.limited", ticket, Ticket{ .count = support.big_nat, .label = "" });
    try expectInvalid("$.allowed", ticket, Ticket{ .count = .fromU64(4), .label = "" });
    try expectInvalid("$.short", ticket, Ticket{ .count = .fromU64(1), .label = "abcd" });
    // The fields come before the propositions about them.
    try expectInvalid("$.label", ticket, Ticket{ .count = .fromU64(4), .label = "\xff" });
    try expectInvalid("$[1].allowed", comptime lf.defaultDesc([]const Ticket), @as([]const Ticket, &.{
        .{ .count = .fromU64(1), .label = "" },
        .{ .count = .fromU64(4), .label = "" },
    }));
    try expectInvalid("$", types.small, lf.Nat.fromU64(5));
    try expectInvalid("$.value", .{ .option = &types.small }, @as(?lf.Nat, .fromU64(5)));

    try expectInvalid("$", .string, @as([]const u8, "\xed\xa0\x80"));
    try expectInvalid("$", .char, @as(lf.Char, @fromBackingInt(0xD800)));
    try expectInvalid("$", .char, @as(lf.Char, @fromBackingInt(0x110000)));
    try expectInvalid("$", .{ .fin = .{ .bound = 256 } }, lf.Fin(256){ .value = 256 });
    try expectInvalid("$", .{ .fin = .{ .bound = 0 } }, lf.Fin(0){ .value = 0 });
    for ([_][]const std.math.big.Limb{ &.{}, &.{1}, &.{ 1, 0 } }) |limbs| {
        try expectInvalid("$", .nat, lf.Nat{ .big_limbs = limbs });
        try expectInvalid("$", .int, lf.Int{ .big_limbs = limbs });
        try expectInvalid("$", .int, lf.Int{ .big_limbs = limbs, .negative = true });
    }
    try expectInvalid("$", .int, lf.Int{ .big_limbs = &.{(1 << 63) - 1} });
    try expectInvalid("$", .int, lf.Int{ .big_limbs = &.{1 << 63}, .negative = true });
    // Each number has one form.
    try expectInvalid("$", .nat, lf.Nat{ .small = 1, .big_limbs = &.{ 0, 1 } });
    try expectInvalid("$", .int, lf.Int{ .small = 1, .big_limbs = &.{ 0, 1 } });
    try expectInvalid("$", .int, lf.Int{ .small = -1, .negative = true, .big_limbs = &.{ 0, 1 } });
    try expectInvalid("$", .int, lf.Int{ .small = -1 });
    try expectInvalid("$", .int, lf.Int{ .small = 1, .negative = true });
    try expectInvalid("$", .int, lf.Int{ .negative = true });

    var row = support.row;
    row.label = "\xff";
    try expectInvalid("$.fields.value.label", types.Choice.leanfran_desc, types.Choice{ .row = .{ .value = row } });
    try expectInvalid("$.fields.value.label", types.DirectChoice.leanfran_desc, types.DirectChoice{ .row = row });
    try expectInvalid("$.snd.error.fst", comptime lf.defaultDesc(struct { u8, lf.Except(struct { lf.Char, u8 }, u8) }), @as(
        struct { u8, lf.Except(struct { lf.Char, u8 }, u8) },
        .{ 1, .{ .err = .{ @fromBackingInt(0xDFFF), 2 } } },
    ));
    try expectInvalid("$.snd.snd.fst", comptime lf.defaultDesc(struct { u8, u8, lf.Fin(1), u8 }), @as(
        struct { u8, u8, lf.Fin(1), u8 },
        .{ 1, 2, .{ .value = 1 }, 3 },
    ));

    var packet = support.packet;
    packet.small.value = .fromU64(3);
    try expectInvalid("$.small.value", types.Packet.leanfran_desc, packet);
}

test "bounds hold without deciders" {
    const Limits = types.Limits;
    const good: Limits = .{
        .json_schema = 3,
        .to_json = "a",
        .from_json = &.{},
        .xs = &.{true},
        .big = .{ .big_limbs = &.{ 0, 1 } },
        .inline_value = null,
    };
    try lf.validate(.{ .gpa = testing.allocator }, good);
    const desc = Limits.leanfran_desc;
    var x = good;
    x.json_schema = 2;
    try expectInvalid("$.jsonSchema", desc, x);
    x = good;
    x.to_json = "";
    try expectInvalid("$.toJson", desc, x);
    x.to_json = "abcd";
    try expectInvalid("$.toJson", desc, x);
    x = good;
    x.from_json = &.{ .{}, .{}, .{} };
    try expectInvalid("$.fromJson", desc, x);
    x = good;
    x.xs = &.{};
    try expectInvalid("$.xs", desc, x);
    x = good;
    x.big = .{ .big_limbs = &.{ 1, 1 } };
    try expectInvalid("$.big", desc, x);
    x = good;
    x.inline_value = .fromU64(4);
    try expectInvalid("$.inlineValue.value", desc, x);
    const signed: lf.Desc = .{ .subtype = .{ .inner = &.int8, .bounds = .{ .min = "-3", .exclusive_max = "-1" } } };
    for ([_]i8{ -3, -2 }) |n| try lf.validateWith(.{ .gpa = testing.allocator }, signed, n);
    for ([_]i8{ -4, -1, 5 }) |n| try expectInvalid("$", signed, n);
}

test "a panic in a decider and the count of its references" {
    const Panic = struct {
        fn decide(h: *rt.Heap, args: [*]const rt.V) lf.Error!rt.V {
            h.dec(args[0]);
            return rt.heap.lean_panic_fn(h, rt.box(1), try rt.string.mk(h, "PANIC at f M:1:2: no"));
        }
    };
    const desc: lf.Desc = .{ .subtype = .{ .inner = &.uint64, .deciders = &.{.{ .args = &.{0}, .decide = Panic.decide }} } };
    var d: lf.Diagnostics = .{};
    try testing.expectError(error.LeanPanic, lf.validateWith(.{ .gpa = testing.allocator, .diag = &d }, desc, @as(u64, 1)));
    try testing.expectEqualStrings("no", d.message());
    try lf.validateWith(.{ .gpa = testing.allocator, .on_panic = .proceed }, desc, @as(u64, 1));
}

test "cycles" {
    var node: types.Expr = undefined;
    node = .{ .neg = .{ .e = &node } };
    try expectInvalid("$.fields.e.fields.e", types.Expr.leanfran_desc, node);
    var right: types.Expr = undefined;
    right = .{ .add = .{ .l = &.{ .lit = .{ .n = .{} } }, .r = &right } };
    try expectInvalid("$.fields.r.fields.r", types.Expr.leanfran_desc, right);
    // Through a slice.
    var trees: [1]types.Tree = undefined;
    trees[0] = .{ .branch = .{ .children = &trees } };
    try expectInvalid("$.fields.children[0].fields.children", types.Tree.leanfran_desc, trees[0]);
}

/// Checks a value without a cycle in every way into Lean.
fn expectAcyclic(comptime T: type, value: T) !void {
    const gpa = testing.allocator;
    try lf.validate(.{ .gpa = gpa }, value);
    const text = try lf.toJson(.{ .gpa = gpa }, value);
    defer gpa.free(text);
    try roundTrip(gpa, T, T.leanfran_desc, value);
}

test "a slice and its first elements in one value" {
    var nodes: [2]types.Tree = undefined;
    nodes[0] = .{ .leaf = .{ .data = .{ .data = "a" } } };
    nodes[1] = .{ .branch = .{ .children = nodes[0..1] } };
    try expectAcyclic(types.Tree, .{ .branch = .{ .children = nodes[0..2] } });
    // A cycle through parts of different lengths.
    nodes[0] = .{ .branch = .{ .children = nodes[0..2] } };
    try expectInvalid("$.fields.children[0].fields.children[0].fields.children", types.Tree.leanfran_desc, types.Tree{ .branch = .{ .children = nodes[0..1] } });
}

test "a slice and a pointer to its first element in one value" {
    var nodes: [2]types.Expr = undefined;
    nodes[0] = .{ .lit = .{ .n = .fromI64(1) } };
    nodes[1] = .{ .neg = .{ .e = &nodes[0] } };
    try expectAcyclic(types.Expr, .{ .call = .{ .name = "f", .args = nodes[0..2] } });
    nodes[0] = .{ .call = .{ .name = "f", .args = nodes[1..2] } };
    try expectInvalid("$.fields.args[0].fields.e.fields.args", types.Expr.leanfran_desc, nodes[0]);
}

test "a value that many fields share" {
    var levels: [12]types.Expr = undefined;
    levels[0] = .{ .lit = .{ .n = .fromI64(1) } };
    for (1..levels.len) |i| levels[i] = .{ .add = .{ .l = &levels[i - 1], .r = &levels[i - 1] } };
    try roundTrip(testing.allocator, types.Expr, types.Expr.leanfran_desc, levels[levels.len - 1]);
}

/// `n` negations of a number.
fn chain(gpa: std.mem.Allocator, n: usize) ![]types.Expr {
    const nodes = try gpa.alloc(types.Expr, n + 1);
    nodes[0] = .{ .lit = .{ .n = .{} } };
    for (nodes[1..], nodes[0..n]) |*x, *e| x.* = .{ .neg = .{ .e = e } };
    return nodes;
}

fn deep() !void {
    const gpa = testing.allocator;
    const max = lf.PathBuf.default_max_depth;
    const nodes = try chain(gpa, max + 1);
    defer gpa.free(nodes);
    try roundTrip(gpa, types.Expr, types.Expr.leanfran_desc, nodes[max]);
    var d: lf.Diagnostics = .{};
    try testing.expectError(error.StackOverflow, lf.validate(.{ .gpa = gpa, .diag = &d }, nodes[max + 1]));
    try testing.expect(std.mem.startsWith(u8, d.path(), "$.fields.e.fields.e"));
    try testing.expect(std.mem.endsWith(u8, d.path(), "..."));
    const text = try lf.toJson(.{ .gpa = gpa }, nodes[max]);
    defer gpa.free(text);
    try testing.expectEqual(max, std.mem.countScalar(u8, text, 'g'));
}

test "the depth of a value" {
    try lf.callOnStack(512 << 20, deep, .{});
    // On a small stack the same values fail without a crash.
    const nodes = try chain(testing.allocator, 9000);
    defer testing.allocator.free(nodes);
    try testing.expectError(error.StackOverflow, lf.validate(.{ .gpa = testing.allocator, .stack_bytes = 32 << 10 }, nodes[9000]));

    var path: lf.PathBuf = .{ .max_depth = 2 };
    var h: rt.Heap = .init(.{ .gpa = testing.allocator });
    defer h.deinit();
    _ = try lf.toLean(&h, types.Expr.leanfran_desc, nodes[2], &path);
    try testing.expectError(error.StackOverflow, lf.toLean(&h, types.Expr.leanfran_desc, nodes[3], &path));
}

test "free takes no stack for the tail of a list" {
    const gpa = testing.allocator;
    const List = union(enum) {
        nil,
        cons: struct { head: []const u8, tail: *const Self },

        const Self = @This();
    };
    const Chain = struct { next: ?*const @This(), name: []const u8 };
    var list: *const List = blk: {
        const p = try gpa.create(List);
        p.* = .nil;
        break :blk p;
    };
    var chained: ?*const Chain = null;
    for (0..200_000) |_| {
        const p = try gpa.create(List);
        p.* = .{ .cons = .{ .head = try gpa.dupe(u8, "x"), .tail = list } };
        list = p;
        const c = try gpa.create(Chain);
        c.* = .{ .next = chained, .name = try gpa.dupe(u8, "y") };
        chained = c;
    }
    lf.free(gpa, list);
    lf.free(gpa, chained);
}

test "free of values without memory" {
    const gpa = testing.failing_allocator;
    lf.free(gpa, @as(u8, 1));
    lf.free(gpa, {});
    lf.free(gpa, true);
    lf.free(gpa, types.Color.red);
    lf.free(gpa, @as(?f64, 1));
    lf.free(gpa, @as(struct { u8, lf.Char }, .{ 1, @fromBackingInt('a') }));
    lf.free(gpa, lf.Nat.fromU64(3));
    lf.free(gpa, lf.Int.fromI64(-3));
    lf.free(gpa, lf.Fin(3){ .value = 1 });
}

test "long paths" {
    var path: lf.PathBuf = .init();
    const long: [600]u8 = @splat('a');
    const at = path.push(&long);
    const deeper = path.pushIndex(3);
    try testing.expectEqual(512, path.slice().len);
    path.pop(deeper);
    path.pop(at);
    _ = path.pushIndex(18446744073709551615);
    _ = path.push("x");
    try testing.expectEqualStrings("$[18446744073709551615].x", path.slice());
}
