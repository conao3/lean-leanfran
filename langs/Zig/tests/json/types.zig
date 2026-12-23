//! Types with descriptors as generated code has them: those of `tests/generate/Contract.lean` and
//! of `langs/Swift/LeanSwiftTest/Boundaries.lean`. Zig functions stand for the compiled deciders.

const std = @import("std");
const lf = @import("leanfran");
const rt = lf.rt;
const V = rt.V;
const Desc = lf.Desc;

/// A decider of a proposition about one number.
fn natIs(comptime op: std.math.CompareOperator, comptime n: u64) rt.closure.EntryFn {
    return struct {
        fn decide(h: *rt.Heap, args: [*]const V) lf.Error!V {
            const other = try rt.bigint.natFromPublic(h, .fromU64(n));
            var a: [1]std.math.big.Limb = undefined;
            var b: [1]std.math.big.Limb = undefined;
            const order = rt.bigint.natConst(args[0], &a).order(rt.bigint.natConst(other, &b));
            h.dec(args[0]);
            h.dec(other);
            return rt.box(@intFromBool(order.compare(op)));
        }
    }.decide;
}

fn lengthIs(comptime op: std.math.CompareOperator, comptime n: u64) rt.closure.EntryFn {
    return struct {
        fn decide(h: *rt.Heap, args: [*]const V) lf.Error!V {
            const len = rt.object.as(rt.object.String, args[0]).length;
            h.dec(args[0]);
            return rt.box(@intFromBool(std.math.compare(len, op, n)));
        }
    }.decide;
}

fn natLimit(comptime field: []const u8, comptime i: usize, comptime op: std.math.CompareOperator, comptime n: u64) lf.Decider {
    return .{ .field = field, .args = &.{i}, .decide = natIs(op, n) };
}

// Contract

pub const Row = struct {
    label: []const u8,
    active: bool,
    count: lf.Nat,
    delta: lf.Int,

    pub const leanfran_desc: Desc = .{ .record = .{
        .lean_name = "Contract.Row",
        .num_objs = 3,
        .scalar_size = 1,
        .fields = &.{
            .{ .zig_name = "label", .json_name = "label", .desc = .string, .slot = .{ .object = 0 } },
            .{ .zig_name = "active", .json_name = "active", .desc = .bool_, .slot = .{ .scalar = 24 } },
            .{ .zig_name = "count", .json_name = "count", .desc = .nat, .slot = .{ .object = 1 } },
            .{ .zig_name = "delta", .json_name = "delta", .desc = .int, .slot = .{ .object = 2 } },
        },
    } };
};

pub const Choice = union(enum) {
    empty,
    row: struct { value: Row },

    pub const leanfran_desc: Desc = .{ .sum = .{
        .lean_name = "Contract.Choice",
        .variants = &.{
            .{ .zig_name = "empty", .json_name = "empty", .tag = 0 },
            .{ .zig_name = "row", .json_name = "row", .tag = 1, .num_objs = 1, .fields = &.{
                .{ .zig_name = "value", .json_name = "value", .desc = Row.leanfran_desc, .slot = .{ .object = 0 } },
            } },
        },
    } };
};

/// `Choice` whose payload is the field itself.
pub const DirectChoice = union(enum) {
    empty,
    row: Row,

    pub const leanfran_desc: Desc = .{ .sum = .{
        .lean_name = "Contract.DirectChoice",
        .variants = &.{
            .{ .zig_name = "empty", .json_name = "empty", .tag = 0 },
            .{ .zig_name = "row", .json_name = "row", .tag = 1, .num_objs = 1, .direct = true, .fields = &.{
                .{ .zig_name = "value", .json_name = "value", .desc = Row.leanfran_desc, .slot = .{ .object = 0 } },
            } },
        },
    } };
};

pub const Ticket = struct {
    count: lf.Nat,
    label: []const u8,

    pub const leanfran_desc: Desc = .{ .record = .{
        .lean_name = "Contract.Ticket",
        .num_objs = 2,
        .fields = &.{
            .{
                .zig_name = "count",
                .json_name = "count",
                .desc = .nat,
                .slot = .{ .object = 0 },
                .bounds = .{ .exclusive_min = "0", .max = "7" },
            },
            .{
                .zig_name = "label",
                .json_name = "label",
                .desc = .string,
                .slot = .{ .object = 1 },
                .bounds = .{ .max_len = 3 },
            },
        },
        .deciders = &.{
            natLimit("positive", 0, .gt, 0),
            natLimit("limited", 0, .lte, 7),
            .{ .field = "allowed", .message = "count \u{2260} 4", .args = &.{0}, .decide = natIs(.neq, 4) },
            .{ .field = "short", .args = &.{1}, .decide = lengthIs(.lt, 4) },
        },
    } };
};

/// Lean stores a structure of one field as the field.
pub const Patch = struct {
    value: ??u64,

    pub const leanfran_desc: Desc = .{ .record = .{
        .lean_name = "Contract.Patch",
        .num_objs = 1,
        .trivial = 0,
        .fields = &.{
            .{
                .zig_name = "value",
                .json_name = "value",
                .desc = .{ .option = &.{ .option = &.uint64 } },
                .slot = .{ .object = 0 },
            },
        },
    } };
};

/// `{ n : Nat // n < 5 }`.
pub const small: Desc = .{ .subtype = .{
    .inner = &.nat,
    .bounds = .{ .exclusive_max = "5" },
    .deciders = &.{natLimit("", 0, .lt, 5)},
} };

// Recursion

pub const Expr = union(enum) {
    lit: struct { n: lf.Int },
    neg: struct { e: *const Expr },
    add: struct { l: *const Expr, r: *const Expr },
    call: struct { name: []const u8, args: []const Expr },

    fn ref() Desc {
        return leanfran_desc;
    }

    pub const leanfran_desc: Desc = .{ .sum = .{
        .lean_name = "Contract.Expr",
        .variants = &.{
            .{ .zig_name = "lit", .json_name = "lit", .tag = 0, .num_objs = 1, .fields = &.{
                .{ .zig_name = "n", .json_name = "n", .desc = .int, .slot = .{ .object = 0 } },
            } },
            .{ .zig_name = "neg", .json_name = "neg", .tag = 1, .num_objs = 1, .fields = &.{
                .{ .zig_name = "e", .json_name = "e", .desc = .{ .ref = &ref }, .slot = .{ .object = 0 }, .indirect = true },
            } },
            .{ .zig_name = "add", .json_name = "add", .tag = 2, .num_objs = 2, .fields = &.{
                .{ .zig_name = "l", .json_name = "l", .desc = .{ .ref = &ref }, .slot = .{ .object = 0 }, .indirect = true },
                .{ .zig_name = "r", .json_name = "r", .desc = .{ .ref = &ref }, .slot = .{ .object = 1 }, .indirect = true },
            } },
            .{ .zig_name = "call", .json_name = "call", .tag = 3, .num_objs = 2, .fields = &.{
                .{ .zig_name = "name", .json_name = "name", .desc = .string, .slot = .{ .object = 0 } },
                .{ .zig_name = "args", .json_name = "args", .desc = .{ .list = &.{ .ref = &ref } }, .slot = .{ .object = 1 } },
            } },
        },
    } };
};

/// Mutual recursion through a structure of one field.
pub const Forest = union(enum) {
    empty,
    more: struct { grove: *const Grove },

    fn ref() Desc {
        return leanfran_desc;
    }

    pub const leanfran_desc: Desc = .{ .sum = .{
        .lean_name = "Boundaries.Forest",
        .variants = &.{
            .{ .zig_name = "empty", .json_name = "empty", .tag = 0 },
            .{ .zig_name = "more", .json_name = "more", .tag = 1, .num_objs = 1, .fields = &.{
                .{ .zig_name = "grove", .json_name = "grove", .desc = .{ .ref = &Grove.ref }, .slot = .{ .object = 0 }, .indirect = true },
            } },
        },
    } };
};

pub const Grove = struct {
    trees: lf.Nat,
    next: Forest,

    fn ref() Desc {
        return leanfran_desc;
    }

    pub const leanfran_desc: Desc = .{ .record = .{
        .lean_name = "Boundaries.Grove",
        .num_objs = 2,
        .fields = &.{
            .{ .zig_name = "trees", .json_name = "trees", .desc = .nat, .slot = .{ .object = 0 } },
            .{ .zig_name = "next", .json_name = "next", .desc = .{ .ref = &Forest.ref }, .slot = .{ .object = 1 } },
        },
    } };
};

// Boundaries

pub const Tree = union(enum) {
    leaf: struct { data: lf.Bytes },
    branch: struct { children: []const Tree },

    fn ref() Desc {
        return leanfran_desc;
    }

    pub const leanfran_desc: Desc = .{ .sum = .{
        .lean_name = "Boundaries.Tree",
        .variants = &.{
            .{ .zig_name = "leaf", .json_name = "leaf", .tag = 0, .num_objs = 1, .fields = &.{
                .{ .zig_name = "data", .json_name = "data", .desc = .bytes, .slot = .{ .object = 0 } },
            } },
            .{ .zig_name = "branch", .json_name = "branch", .tag = 1, .num_objs = 1, .fields = &.{
                .{ .zig_name = "children", .json_name = "children", .desc = .{ .list = &.{ .ref = &ref } }, .slot = .{ .object = 0 } },
            } },
        },
    } };
};

pub const Color = enum {
    red,
    green,

    pub const leanfran_desc: Desc = .{ .enum_ = .{ .lean_name = "Boundaries.Color", .variants = &.{
        .{ .zig_name = "red", .json_name = "red", .tag = 0 },
        .{ .zig_name = "green", .json_name = "green", .tag = 1 },
    } } };
};

const below3: Desc = .{ .subtype = .{
    .inner = &.nat,
    .bounds = .{ .exclusive_max = "3" },
    .deciders = &.{natLimit("", 0, .lt, 3)},
} };

pub const Small = struct {
    value: lf.Nat,

    pub const leanfran_desc: Desc = .{ .record = .{
        .lean_name = "Boundaries.Small",
        .num_objs = 1,
        .trivial = 0,
        .fields = &.{
            .{ .zig_name = "value", .json_name = "value", .desc = .nat, .slot = .{ .object = 0 }, .bounds = .{ .exclusive_max = "3" } },
        },
        .deciders = &.{natLimit("value", 0, .lt, 3)},
    } };
};

pub const Packet = struct {
    data: lf.Bytes,
    tree: Tree,
    color: Color,
    nested: []const ??lf.Bytes,
    unit: ?void,
    pair: struct { lf.Bytes, lf.Except(lf.Bytes, lf.Bytes) },
    small: Small,

    pub const leanfran_desc: Desc = .{ .record = .{
        .lean_name = "Boundaries.Packet",
        .num_objs = 6,
        .scalar_size = 1,
        .fields = &.{
            .{ .zig_name = "data", .json_name = "data", .desc = .bytes, .slot = .{ .object = 0 } },
            .{ .zig_name = "tree", .json_name = "tree", .desc = Tree.leanfran_desc, .slot = .{ .object = 1 } },
            .{ .zig_name = "color", .json_name = "color", .desc = Color.leanfran_desc, .slot = .{ .scalar = 48 } },
            .{ .zig_name = "nested", .json_name = "nested", .desc = lf.defaultDesc([]const ??lf.Bytes), .slot = .{ .object = 2 } },
            .{ .zig_name = "unit", .json_name = "unit", .desc = lf.defaultDesc(?void), .slot = .{ .object = 3 } },
            .{
                .zig_name = "pair",
                .json_name = "pair",
                .desc = lf.defaultDesc(struct { lf.Bytes, lf.Except(lf.Bytes, lf.Bytes) }),
                .slot = .{ .object = 4 },
            },
            .{ .zig_name = "small", .json_name = "small", .desc = Small.leanfran_desc, .slot = .{ .object = 5 } },
        },
    } };
};

pub const Limits = struct {
    json_schema: u8,
    to_json: []const u8,
    from_json: []const lf.Nat,
    xs: []const bool,
    big: lf.Nat,
    inline_value: ?lf.Nat,

    pub const leanfran_desc: Desc = .{ .record = .{
        .lean_name = "Boundaries.Limits",
        .num_objs = 5,
        .scalar_size = 1,
        .fields = &.{
            .{
                .zig_name = "json_schema",
                .json_name = "jsonSchema",
                .desc = .uint8,
                .slot = .{ .scalar = 40 },
                .bounds = .{ .exclusive_min = "2", .max = "300" },
            },
            .{
                .zig_name = "to_json",
                .json_name = "toJson",
                .desc = .string,
                .slot = .{ .object = 0 },
                .bounds = .{ .min_len = 1, .max_len = 3 },
            },
            .{
                .zig_name = "from_json",
                .json_name = "fromJson",
                .desc = .{ .array = &.nat },
                .slot = .{ .object = 1 },
                .bounds = .{ .max_items = 2 },
            },
            .{
                .zig_name = "xs",
                .json_name = "xs",
                .desc = .{ .list = &.bool_ },
                .slot = .{ .object = 2 },
                .bounds = .{ .min_items = 1 },
            },
            .{
                .zig_name = "big",
                .json_name = "big",
                .desc = .nat,
                .slot = .{ .object = 3 },
                .bounds = .{ .max = "18446744073709551616" },
            },
            .{
                .zig_name = "inline_value",
                .json_name = "inlineValue",
                .desc = .{ .option = &.{ .subtype = .{
                    .inner = &.nat,
                    .bounds = .{ .exclusive_max = "4" },
                    .deciders = &.{natLimit("", 0, .lt, 4)},
                } } },
                .slot = .{ .object = 4 },
            },
        },
    } };
};

pub const Mixed = struct {
    obj: lf.Nat,
    size: usize,
    idx: isize,
    f: f64,
    f32_: f32,
    flag: bool,
    cp: lf.Char,
    signed: i16,

    pub const leanfran_desc: Desc = .{ .record = .{
        .lean_name = "Boundaries.Mixed",
        .num_objs = 1,
        .scalar_size = 35,
        .fields = &.{
            .{ .zig_name = "obj", .json_name = "obj", .desc = .nat, .slot = .{ .object = 0 } },
            .{ .zig_name = "size", .json_name = "size", .desc = .usize_, .slot = .{ .scalar = 8 } },
            .{ .zig_name = "idx", .json_name = "idx", .desc = .isize_, .slot = .{ .scalar = 16 } },
            .{ .zig_name = "f", .json_name = "f", .desc = .float, .slot = .{ .scalar = 24 } },
            .{ .zig_name = "f32_", .json_name = "f32", .desc = .float32, .slot = .{ .scalar = 32 } },
            .{ .zig_name = "flag", .json_name = "flag", .desc = .bool_, .slot = .{ .scalar = 42 } },
            .{ .zig_name = "cp", .json_name = "cp", .desc = .char, .slot = .{ .scalar = 36 } },
            .{ .zig_name = "signed", .json_name = "signed", .desc = .int16, .slot = .{ .scalar = 40 } },
        },
    } };
};
