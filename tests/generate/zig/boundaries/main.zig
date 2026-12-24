//! Values that the generated code of `Boundaries.lean` must accept, return and reject. The program prints
//! lines of a name, a dialect or `value`, and a JSON text for `check_schema.py`.

const std = @import("std");
const lf = @import("leanfran");
const gen = @import("boundaries.zig");

const testing = std.testing;
const expect = testing.expect;
const expectError = testing.expectError;
const Expr = gen.Expr;

fn nat(n: u64) lf.Nat {
    return .fromU64(n);
}

fn call(diag: *lf.Diagnostics) lf.Call {
    diag.clear();
    return .{ .gpa = testing.allocator, .diag = diag };
}

/// `function` returns its argument, and so does JSON.
fn identity(comptime function: anytype, value: anytype) !void {
    var diag: lf.Diagnostics = .{};
    const T = @TypeOf(value);
    const same: T = try function(call(&diag), value);
    defer lf.free(testing.allocator, same);
    try testing.expectEqualDeep(value, same);
    const text = try lf.toJson(call(&diag), value);
    defer testing.allocator.free(text);
    const read = try lf.fromJson(T, call(&diag), text);
    defer lf.free(testing.allocator, read);
    try testing.expectEqualDeep(value, read);
}

/// `function`, `validate` and `toJson` reject `value`; `path` is the place in it.
fn rejected(comptime function: anytype, value: anytype, comptime path: []const u8) !void {
    var diag: lf.Diagnostics = .{};
    try expectError(error.Invalid, function(call(&diag), value));
    try testing.expectEqualStrings("$.x" ++ path, diag.path());
    if (@TypeOf(function) == @TypeOf(gen.text)) return;
    try expectError(error.Invalid, lf.validate(call(&diag), value));
    try testing.expectEqualStrings("$" ++ path, diag.path());
    try expectError(error.Invalid, lf.toJson(call(&diag), value));
    try testing.expectEqualStrings("$" ++ path, diag.path());
}

const one: Expr = .{ .lit = .{ .n = .fromI64(1) } };
const expr: Expr = .{ .add = .{
    .l = &.{ .neg = .{ .e = &one } },
    .r = &.{ .call = .{ .name = "f", .args = &.{
        one,
        .{ .opt = .{ .e = null, .p = .{ &one, nat(2) }, .r = .{ .err = "no" } } },
        .{ .opt = .{ .e = &one, .p = .{ &one, nat(2) }, .r = .{ .ok = &one } } },
    } } },
} };
const forest: gen.Forest = .{ .more = .{ .grove = &.{ .mk = .{ .trees = nat(1), .next = &.empty } } } };
const mixed: gen.Mixed = .{
    .obj = nat(7),
    .size = std.math.maxInt(u64),
    .idx = std.math.minInt(i64),
    .wide = std.math.maxInt(u64),
    .f = -0.5,
    .f32 = 1.5,
    .flag = true,
    .cp = @fromBackingInt(0x1F34E),
    .signed = -32768,
    .color = .dark_green,
    .single = .only,
};
const limits: gen.Limits = .{
    .size = 4,
    .low = 3,
    .ratio = 1.5,
    .xs = &.{ true, false },
    .big = .{ .big_limbs = &.{ 0, 1 } },
    .@"inline" = nat(3),
};
const keywords: gen.Keywords = .{
    .@"fn" = nat(1),
    .type = nat(2),
    .@"const" = nat(3),
    .two_words = nat(4),
    .prime_prime = nat(5),
    .leanfran_desc_ = nat(6),
    .leanfran_desc__ = nat(7),
    .camel_case = nat(8),
};
const tree: gen.Tree = .{ .branch = .{ .children = &.{ .{ .leaf = .{ .data = .{ .data = "\x00\xff" } } }, .{ .branch = .{ .children = &.{} } } } } };
const chain: gen.Chain = .{ .next = &.{ .next = null, .color = nat(2) }, .color = nat(1) };
const pairs: gen.PairListNatBoundariesPairBoolBoundariesColor = .{ .fst = &.{nat(1)}, .snd = .{ .fst = true, .snd = .red } };

test "every declaration compiles" {
    @setEvalBranchQuota(20_000);
    testing.refAllDecls(gen);
}

test "a value comes back" {
    try identity(gen.expr, expr);
    try identity(gen.forest, forest);
    try identity(gen.grove, forest.more.grove.*);
    try identity(gen.tree, tree);
    try identity(gen.chain, chain);
    try identity(gen.color, gen.Color.dark_green);
    try identity(gen.single, gen.Single.only);
    try identity(gen.small, gen.Small{ .value = nat(2) });
    try identity(gen.mixed, mixed);
    try identity(gen.limits, limits);
    try identity(gen.keywords, keywords);
    try identity(gen.word, gen.Word.@"return");
    try identity(gen.pairs, pairs);
    try identity(gen.fin, lf.Fin(256){ .value = 255 });
    try identity(gen.ticket, gen.Ticket{ .count = nat(2), .label = "é猫🌱" });
    try identity(gen.char, @as(lf.Char, @fromBackingInt('a')));
}

test "a literal does not get past the checks" {
    try rejected(gen.char, @as(lf.Char, @fromBackingInt(0xD800)), "");
    try rejected(gen.char, @as(lf.Char, @fromBackingInt(0x110000)), "");
    try rejected(gen.text, @as([]const u8, "\xc0\x80"), "");
    try rejected(gen.small, gen.Small{ .value = nat(3) }, ".value");
    try rejected(gen.expr, Expr{ .neg = .{ .e = &.{ .call = .{ .name = "\xff", .args = &.{} } } } }, ".fields.e.fields.name");

    try rejected(gen.fin, lf.Fin(256){ .value = 256 }, "");
    try rejected(gen.ticket, gen.Ticket{ .count = nat(0), .label = "" }, ".positive");
    try rejected(gen.ticket, gen.Ticket{ .count = nat(8), .label = "" }, ".limited");
    try rejected(gen.ticket, gen.Ticket{ .count = nat(4), .label = "" }, ".allowed");
    try rejected(gen.ticket, gen.Ticket{ .count = nat(1), .label = "four" }, ".short");

    const cases = .{
        .{ "size", @as(u64, 300), ".sizeOk" },
        .{ "size", @as(u64, 5), ".same" },
        .{ "low", @as(u8, 2), ".lowOk" },
        .{ "low", @as(u8, 200), ".under" },
        .{ "ratio", @as(f64, 2), ".ratioOk" },
        .{ "ratio", std.math.nan(f64), ".ratioOk" },
        .{ "xs", @as([]const bool, &.{}), ".someItems" },
        .{ "big", lf.Nat{ .big_limbs = &.{ 1, 1 } }, ".bigOk" },
        .{ "inline", @as(?lf.Nat, nat(4)), ".inline.value" },
    };
    inline for (cases) |case| {
        var value = limits;
        @field(value, case[0]) = case[1];
        try rejected(gen.limits, value, case[2]);
    }
}

test "a cycle ends with an error" {
    var loop: Expr = undefined;
    loop = .{ .neg = .{ .e = &loop } };
    try rejected(gen.expr, Expr{ .neg = .{ .e = &loop } }, ".fields.e.fields.e");
    var children: [1]gen.Tree = undefined;
    children[0] = .{ .branch = .{ .children = &children } };
    try rejected(gen.tree, children[0], ".fields.children[0].fields.children");
}

test "constants and unboxed values" {
    const cx: lf.Call = .{ .gpa = testing.allocator };
    const list: []const []const u8 = try gen.constant(cx);
    defer lf.free(cx.gpa, list);
    try testing.expectEqualDeep(@as([]const []const u8, &.{ "a", "b" }), list);
    try expect(try gen.number(cx) == std.math.maxInt(u64));
    const floats = try gen.floats(cx, 0.25, 1.5);
    try expect(floats[0] == 1.5 and floats[1] == 0.25);
    const sizes: struct { u64, i64 } = try gen.sizes(cx, std.math.maxInt(u64), -1);
    try expect(sizes[0] == std.math.maxInt(u64) and sizes[1] == -1);
}

test "names of the generated code" {
    const cx: lf.Call = .{ .gpa = testing.allocator };
    try expect((try gen.h_(cx, nat(1))).eql(nat(2)));
    try expect((try gen.f1_(cx, nat(1), nat(2))).eql(nat(3)));
    try expect((try gen.step(cx, nat(1), nat(2))).eql(nat(3)));
    try expect((try gen.std_(cx, nat(1))).eql(nat(1)));
    try expect((try gen.@"fn"(cx, nat(1), nat(2))).eql(nat(3)));
    try expect((try gen.innerValue(cx, nat(1), nat(2))).eql(nat(3)));
    try expect((try gen.String(cx, nat(1))).eql(nat(1)));
    try expect((try gen.ignored(cx, nat(1), nat(2), &.{nat(3)})).eql(nat(1)));
}

test "effects" {
    var diag: lf.Diagnostics = .{};
    const cx: lf.IoCall = .{ .gpa = testing.allocator, .io = testing.io, .diag = &diag };
    try expect((try gen.fails(cx, nat(1))).eql(nat(2)));
    try expectError(error.LeanIo, gen.fails(cx, nat(0)));
    try testing.expectEqualStrings("zero is no argument", diag.message());
    try testing.expectEqualStrings("Boundaries.fails", diag.path());
    try expectError(error.LeanIo, gen.missing(cx, "no-such-file"));
    try expect(std.mem.find(u8, diag.message(), "no-such-file") != null);
    try expectError(error.Invalid, gen.missing(cx, "\xff"));
    try testing.expectEqualStrings("$.path", diag.path());
    inline for (.{ gen.total, gen.base }) |function| {
        const Error = @typeInfo(@typeInfo(@TypeOf(function)).@"fn".return_type.?).error_union.error_set;
        comptime std.debug.assert(Error == lf.Error);
        const same = try function(cx, expr);
        defer lf.free(cx.gpa, same);
        try testing.expectEqualDeep(expr, same);
    }
    var pure: lf.Call = .{ .gpa = testing.allocator, .diag = &diag };
    try expectError(error.LeanPanic, gen.panics(pure, &.{nat(1)}));
    pure.on_panic = .proceed;
    try expect((try gen.panics(pure, &.{nat(1)})).eql(nat(0)));
}

test "a failed allocation leaks nothing" {
    const Run = struct {
        fn run(gpa: std.mem.Allocator) !void {
            const same = try gen.expr(.{ .gpa = gpa }, expr);
            lf.free(gpa, same);
            const checked = try gen.limits(.{ .gpa = gpa }, limits);
            lf.free(gpa, checked);
        }
    };
    try testing.checkAllAllocationFailures(testing.allocator, Run.run, .{});
}

test "the specification of a replaced function" {
    const cx: lf.Call = .{ .gpa = testing.allocator };
    try expect(try gen.triple(cx, 5) == 1015);
    try expect(try gen._spec_triple(cx, 5) == 15);
    try expect(try gen.sum(cx, .{ one, 5 }) == 1016);
    try expect(try gen._spec_sum(cx, .{ one, 5 }) == 16);
    comptime std.debug.assert(!@hasDecl(gen, "_spec_expr"));
}

test "the block of the module" {
    const block: lf.Block = gen.leanfran_block;
    try testing.expectEqualStrings("Boundaries", block.name);
    try testing.expectEqualStrings("def a := \"b\"\n", block.source);
    try testing.expectEqualDeep(@as([]const []const u8, &.{"Other"}), block.uses);
    comptime std.debug.assert(lf.leanWith(gen, .{ .uses = &.{"Other"} }, "def a := \"b\"\n") == gen);
}

const samples = .{
    .{ "Expr", expr },                .{ "Forest", forest },                      .{ "Tree", tree },         .{ "Chain", chain },
    .{ "Mixed", mixed },              .{ "Limits", limits },                      .{ "Keywords", keywords }, .{ "Pairs", pairs },
    .{ "Word", gen.Word.camel_case }, .{ "Small", gen.Small{ .value = nat(2) } },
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
