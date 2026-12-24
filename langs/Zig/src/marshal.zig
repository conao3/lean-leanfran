//! Conversions between Zig values and Lean values that a comptime descriptor drives.
//!
//! `[]const u8` can be a `String` or an `Array UInt8`, and a slice a `List` or an `Array`, so the
//! descriptor of a type, not the type alone, says how Lean stores a value. A generated type only
//! has the declaration `leanfran_desc`; every function here is free.
//!
//! Everything that enters Lean, from Zig or from JSON, is checked while it is converted. The
//! deciders of propositions are compiled Lean functions, so `validate` converts a value too.

const std = @import("std");
const lf = @import("leanfran.zig");
const rt = @import("rt/rt.zig");

const Allocator = std.mem.Allocator;
const Limb = std.math.big.Limb;
const BigConst = std.math.big.int.Const;
const Error = lf.Error;
const Call = lf.Call;
const Heap = rt.Heap;
const V = rt.V;
const box = rt.box;
const object = rt.object;

// Descriptors

/// How Lean stores the values of a type, and their names in JSON.
pub const Desc = union(enum) {
    unit,
    bool_,
    uint8,
    uint16,
    uint32,
    uint64,
    usize_,
    int8,
    int16,
    int32,
    int64,
    isize_,
    nat,
    int,
    float,
    float32,
    char,
    string,
    bytes,
    fin: Fin,
    option: *const Desc,
    prod: Prod,
    except: Except,
    list: *const Desc,
    array: *const Desc,
    record: Record,
    enum_: Enum,
    sum: Sum,
    subtype: Subtype,
    /// The descriptor that the function returns. A recursive type refers to itself this way.
    ref: *const fn () Desc,

    pub const Fin = struct { bound: u64 };
    pub const Prod = struct { fst: *const Desc, snd: *const Desc };
    pub const Except = struct { err: *const Desc, ok: *const Desc };

    /// A structure, which is a Zig struct.
    pub const Record = struct {
        /// The name of the type in a JSON Schema. Different types need different names.
        lean_name: []const u8,
        num_objs: u8 = 0,
        scalar_size: u16 = 0,
        trivial: ?usize = null,
        fields: []const Field = &.{},
        deciders: []const Decider = &.{},

        pub fn layout(comptime r: Record) Layout {
            return .{
                .tag = 0,
                .num_objs = r.num_objs,
                .scalar_size = r.scalar_size,
                .trivial = r.trivial,
                .fields = r.fields,
                .deciders = r.deciders,
            };
        }
    };

    /// An inductive type whose constructors have no fields, which is a Zig enum.
    pub const Enum = struct {
        lean_name: []const u8,
        variants: []const Tag,

        pub const Tag = struct { zig_name: []const u8, json_name: []const u8, tag: u32 };
    };

    /// Any other inductive type, which is a Zig tagged union.
    pub const Sum = struct {
        lean_name: []const u8,
        variants: []const Variant,
    };

    /// A constructor. Its payload is `void` without fields, and otherwise a struct of the fields.
    pub const Variant = struct {
        zig_name: []const u8,
        json_name: []const u8,
        tag: u32,
        num_objs: u8 = 0,
        scalar_size: u16 = 0,
        trivial: ?usize = null,
        fields: []const Field = &.{},
        deciders: []const Decider = &.{},
        /// Whether the payload is the value of the only field, without a struct.
        direct: bool = false,

        pub fn layout(comptime v: Variant) Layout {
            return .{
                .tag = v.tag,
                .num_objs = v.num_objs,
                .scalar_size = v.scalar_size,
                .trivial = v.trivial,
                .fields = v.fields,
                .deciders = v.deciders,
            };
        }
    };

    /// `{ x : A // p x }`, whose Zig type is that of `A`.
    pub const Subtype = struct {
        lean_name: []const u8 = "",
        inner: *const Desc,
        bounds: Bounds = .{},
        /// Each one takes the value as its argument 0.
        deciders: []const Decider = &.{},
    };
};

/// The memory layout of a constructor in the IR of Lean.
pub const Layout = struct {
    tag: u32,
    /// Number of object fields.
    num_objs: u8,
    /// Bytes of the `USize` fields and the scalar fields after the object fields.
    scalar_size: u16,
    /// The index of the field that represents the whole value: Lean stores a structure whose other
    /// fields are all proofs or types as that field.
    trivial: ?usize,
    fields: []const Field,
    deciders: []const Decider,
};

/// A field with a value; proofs are `Decider`s.
pub const Field = struct {
    zig_name: []const u8,
    json_name: []const u8,
    desc: Desc,
    slot: Slot,
    bounds: Bounds = .{},
    /// Whether the Zig field is a `*const T`, which a recursive type needs.
    indirect: bool = false,
};

/// Where a constructor object keeps a field.
pub const Slot = union(enum) {
    /// The type has no value at run time.
    none,
    /// The index of an object field.
    object: u8,
    /// The offset of a scalar or `USize` field in bytes after the start of the object fields, as in
    /// `lean_ctor_get_uint8`.
    scalar: u16,
};

/// The limits of a value that its propositions imply. JSON Schemas contain them. A value is
/// checked against them after the deciders accept it.
pub const Bounds = struct {
    /// Decimal digits after an optional `-`, without leading zeros.
    min: ?[]const u8 = null,
    max: ?[]const u8 = null,
    exclusive_min: ?[]const u8 = null,
    exclusive_max: ?[]const u8 = null,
    /// Numbers of code points of a string.
    min_len: ?u64 = null,
    max_len: ?u64 = null,
    /// Numbers of elements of a list or an array.
    min_items: ?u64 = null,
    max_items: ?u64 = null,
};

/// A compiled `Decidable` instance of a proposition about the fields of a constructor.
pub const Decider = struct {
    /// The Lean name of the proof field, which is the place of the error. Empty for a subtype.
    field: []const u8 = "",
    message: []const u8 = "the proposition is false",
    /// The indices of the fields that are its arguments.
    args: []const usize,
    /// Takes boxed owned values, as the function of a closure does, and returns a boxed `Bool`.
    decide: rt.closure.EntryFn,
};

/// `desc` without references.
pub fn resolve(comptime desc: Desc) Desc {
    comptime {
        var d = desc;
        while (d == .ref) d = d.ref();
        return d;
    }
}

/// The descriptor of a type that has only one reasonable meaning: `leanfran_desc` of a generated
/// type, `String` for `[]const u8` and `Array` for any other slice.
pub fn defaultDesc(comptime T: type) Desc {
    return Default(T).desc;
}

fn Default(comptime T: type) type {
    return struct {
        const desc: Desc = make();

        fn make() Desc {
            if (hasDesc(T)) return T.leanfran_desc;
            switch (T) {
                void => return .unit,
                bool => return .bool_,
                u8 => return .uint8,
                u16 => return .uint16,
                u32 => return .uint32,
                u64 => return .uint64,
                usize => return .usize_,
                i8 => return .int8,
                i16 => return .int16,
                i32 => return .int32,
                i64 => return .int64,
                isize => return .isize_,
                f64 => return .float,
                f32 => return .float32,
                lf.Nat => return .nat,
                lf.Int => return .int,
                lf.Char => return .char,
                lf.Bytes => return .bytes,
                []const u8 => return .string,
                else => {},
            }
            switch (@typeInfo(T)) {
                .optional => |o| return .{ .option = &Default(o.child).desc },
                .pointer => |p| switch (p.size) {
                    .slice => return .{ .array = &Default(p.child).desc },
                    .one => return Default(p.child).desc,
                    else => {},
                },
                .@"struct" => |s| {
                    if (s.is_tuple and s.field_types.len >= 2) return .{ .prod = .{
                        .fst = &Default(s.field_types[0]).desc,
                        .snd = &Default(Snd(T)).desc,
                    } };
                    if (@hasDecl(T, "bound") and @TypeOf(T.bound) == u64 and T == lf.Fin(T.bound))
                        return .{ .fin = .{ .bound = T.bound } };
                },
                .@"union" => |u| {
                    if (u.field_types.len == 2 and @hasField(T, "err") and @hasField(T, "ok")) {
                        const E = @FieldType(T, "err");
                        const A = @FieldType(T, "ok");
                        if (T == lf.Except(E, A))
                            return .{ .except = .{ .err = &Default(E).desc, .ok = &Default(A).desc } };
                    }
                },
                else => {},
            }
            @compileError("leanfran: " ++ @typeName(T) ++ " has no default descriptor");
        }
    };
}

fn hasDesc(comptime T: type) bool {
    return switch (@typeInfo(T)) {
        .@"struct", .@"union", .@"enum" => @hasDecl(T, "leanfran_desc"),
        else => false,
    };
}

/// The type of the second component of the tuple `T`. A longer tuple is nested to the right, as
/// `A × B × C` is.
fn Snd(comptime T: type) type {
    const types = @typeInfo(T).@"struct".field_types;
    return if (types.len == 2) types[1] else @Tuple(types[1..]);
}

// Representations

/// The Zig type of an unboxed Lean value, as in the parameters of generated code.
pub fn Repr(comptime desc: Desc) type {
    return switch (desc) {
        .bool_, .uint8, .int8 => u8,
        .uint16, .int16 => u16,
        .uint32, .int32, .char => u32,
        .uint64, .int64 => u64,
        .usize_, .isize_ => usize,
        .float => f64,
        .float32 => f32,
        .enum_ => |e| switch (e.variants.len) {
            0, 1 => V,
            2...255 => u8,
            256...65535 => u16,
            else => u32,
        },
        .subtype => |s| Repr(s.inner.*),
        .record => |r| LayoutRepr(r.layout()),
        .sum => |s| if (s.variants.len == 1) LayoutRepr(s.variants[0].layout()) else V,
        .ref => |f| Repr(f()),
        else => V,
    };
}

fn LayoutRepr(comptime l: Layout) type {
    return if (l.trivial) |i| Repr(l.fields[i].desc) else V;
}

/// The value as one word. It may allocate an object for 64-bit integers and floats.
pub inline fn boxRepr(h: *Heap, x: anytype) Error!V {
    return switch (@TypeOf(x)) {
        V => x,
        u8, u16, u32 => box(x),
        u64 => object.lean_box_uint64(h, x),
        usize => object.lean_box_usize(h, x),
        f64 => object.lean_box_float(h, x),
        f32 => object.lean_box_float32(h, x),
        else => @compileError("leanfran: not a representation"),
    };
}

/// The inverse of `boxRepr`, which borrows `v`.
pub inline fn unboxRepr(comptime R: type, v: V) R {
    return switch (R) {
        V => v,
        u8, u16, u32 => @truncate(rt.unbox(v)),
        u64 => object.lean_unbox_uint64(v),
        usize => object.lean_unbox_usize(v),
        f64 => object.lean_unbox_float(v),
        f32 => object.lean_unbox_float32(v),
        else => @compileError("leanfran: not a representation"),
    };
}

fn zeroRepr(comptime R: type) R {
    return if (R == V) box(0) else 0;
}

/// The field `i` of a constructor, borrowed.
pub inline fn getField(comptime l: anytype, comptime i: usize, r: anytype) Repr(l.fields[i].desc) {
    const R = Repr(l.fields[i].desc);
    if (l.trivial) |t| return if (t == i) r else zeroRepr(R);
    return switch (l.fields[i].slot) {
        .none => zeroRepr(R),
        .object => |n| unboxRepr(R, object.lean_ctor_get(r, n)),
        .scalar => |offset| object.getScalar(R, r, offset),
    };
}

/// The constructor tag of a value of an inductive type.
pub inline fn tagOf(r: anytype) u32 {
    return if (@TypeOf(r) == V) object.lean_obj_tag(r) else @intCast(r);
}

/// The representations of the fields of a constructor.
pub fn Fields(comptime l: anytype) type {
    comptime {
        var types: [l.fields.len]type = undefined;
        for (l.fields, &types) |f, *t| t.* = Repr(f.desc);
        return @Tuple(&types);
    }
}

// Paths

/// The place of a value, such as `$.items[2].count`.
pub const PathBuf = struct {
    /// Longer than a path of `Diagnostics`, which cuts it.
    buf: [512]u8 = undefined,
    /// The length of the whole path, of which `buf` holds the start.
    len: usize = 0,
    /// How many pointers and slices of structures may lead to a value.
    max_depth: usize = default_max_depth,

    pub const default_max_depth = 10_000;

    /// The path `$`.
    pub fn init() PathBuf {
        var p: PathBuf = .{};
        p.append("$");
        return p;
    }

    pub fn slice(p: *const PathBuf) []const u8 {
        return p.buf[0..@min(p.len, p.buf.len)];
    }

    fn append(p: *PathBuf, text: []const u8) void {
        if (p.len < p.buf.len) {
            const n = @min(text.len, p.buf.len - p.len);
            @memcpy(p.buf[p.len..][0..n], text[0..n]);
        }
        p.len += text.len;
    }

    /// Goes to a field. Give the result to `pop` to come back.
    pub fn push(p: *PathBuf, name: []const u8) usize {
        const saved = p.len;
        p.append(".");
        p.append(name);
        return saved;
    }

    pub fn pushIndex(p: *PathBuf, i: usize) usize {
        const saved = p.len;
        var buf: [24]u8 = undefined;
        p.append(std.mem.print(&buf, "[{d}]", .{i}) catch unreachable);
        return saved;
    }

    pub fn pop(p: *PathBuf, saved: usize) void {
        p.len = saved;
    }
};

// From Zig to Lean

/// The Lean value of `value`, checked and boxed. The caller owns it. After an error, the objects
/// that exist belong to `h`, and `path` is the place of the error.
pub fn toLean(h: *Heap, comptime desc: Desc, value: anytype, path: *PathBuf) Error!V {
    return boxRepr(h, try toRepr(h, desc, value, path));
}

/// `toLean` without boxing, for a parameter of generated code.
pub fn toRepr(h: *Heap, comptime desc: Desc, value: anytype, path: *PathBuf) Error!Repr(desc) {
    var m: Marshal = .{ .h = h, .path = path };
    defer m.deinit();
    return m.convert(desc, @TypeOf(value), &value);
}

/// Checks `value` as every function that takes it does.
pub fn validate(cx: Call, value: anytype) Error!void {
    return validateWith(cx, comptime defaultDesc(@TypeOf(value)), value);
}

pub fn validateWith(cx: Call, comptime desc: Desc, value: anytype) Error!void {
    var h: Heap = .init(cx);
    defer h.deinit();
    var path: PathBuf = .init();
    drop(&h, try toRepr(&h, desc, value, &path));
    h.checkLiveZero();
}

pub inline fn drop(h: *Heap, r: anytype) void {
    if (@TypeOf(r) == V) h.dec(r);
}

/// The state of a conversion to Lean.
pub const Marshal = struct {
    h: *Heap,
    path: *PathBuf,
    /// The pointers that lead to the current value. A pointer that repeats closes a cycle.
    open: std.AutoHashMapUnmanaged(Address, void) = .empty,

    /// A slice is at the address of its first element, and a part of it may be too, so the length
    /// and the type of the pointer belong to the key.
    const Address = struct { ptr: usize, len: usize = 0, type_id: usize };

    pub fn deinit(m: *Marshal) void {
        m.open.deinit(m.h.gpa);
    }

    /// Fails at the current path.
    pub fn fail(m: *const Marshal, msg: []const u8) Error {
        @branchHint(.cold);
        if (m.h.diag) |d| d.set(m.path.slice(), msg);
        return error.Invalid;
    }

    pub fn checkStack(m: *const Marshal) Error!void {
        m.h.checkStack() catch return m.tooDeep();
    }

    fn tooDeep(m: *const Marshal) Error {
        @branchHint(.cold);
        if (m.h.diag) |d| d.set(m.path.slice(), "the value is nested too deeply");
        return error.StackOverflow;
    }

    fn enter(m: *Marshal, key: Address) Error!Address {
        const slot = try m.open.getOrPut(m.h.gpa, key);
        if (slot.found_existing) return m.fail("the value contains itself");
        if (m.open.count() > m.path.max_depth) return m.tooDeep();
        return key;
    }

    fn leave(m: *Marshal, key: Address) void {
        _ = m.open.remove(key);
    }

    fn convert(m: *Marshal, comptime desc: Desc, comptime T: type, value: *const T) Error!Repr(desc) {
        if (desc == .ref) return m.convert(comptime resolve(desc), T, value);
        if (comptime isSingle(T)) {
            const C = @typeInfo(T).pointer.child;
            if (@typeInfo(C) == .array) {
                const items: []const @typeInfo(C).array.child = value.*;
                return m.convert(desc, @TypeOf(items), &items);
            }
            try m.checkStack();
            const key = try m.enter(.{ .ptr = @intFromPtr(value.*), .type_id = typeId(*const C) });
            const r = try m.convert(desc, C, value.*);
            m.leave(key);
            return r;
        }
        switch (desc) {
            .unit => {
                expectType(T, void, "Unit");
                return box(0);
            },
            .bool_ => {
                expectType(T, bool, "Bool");
                return @intFromBool(value.*);
            },
            .uint8, .uint16, .uint32, .uint64, .usize_, .int8, .int16, .int32, .int64, .isize_ => {
                expectType(T, FixedInt(desc), @tagName(desc));
                return @bitCast(value.*);
            },
            .float => {
                expectType(T, f64, "Float");
                return value.*;
            },
            .float32 => {
                expectType(T, f32, "Float32");
                return value.*;
            },
            .nat => {
                expectType(T, lf.Nat, "Nat");
                if (value.big_limbs) |l| {
                    if (value.small != 0) return m.fail("the number has both a small and a big value");
                    if (l.len < 2 or l[l.len - 1] == 0) return m.fail("the limbs of the number are not normalized");
                }
                return rt.bigint.natFromPublic(m.h, value.*);
            },
            .int => {
                expectType(T, lf.Int, "Int");
                if (value.big_limbs) |l| {
                    if (value.small != 0) return m.fail("the number has both a small and a big value");
                    const limit = @as(u64, 1 << 63) - @intFromBool(!value.negative);
                    const normalized = l.len > 0 and l[l.len - 1] != 0 and (l.len > 1 or l[0] > limit);
                    if (!normalized) return m.fail("the limbs of the number are not normalized");
                } else if (value.negative != (value.small < 0)) {
                    return m.fail("the sign of the number does not fit its value");
                }
                return rt.bigint.intFromPublic(m.h, value.*);
            },
            .char => {
                expectType(T, lf.Char, "Char");
                if (!value.isValid()) return m.fail("expected a Unicode scalar value");
                return @backingInt(value.*);
            },
            .string => {
                expectSlice(T, u8, "String");
                return m.string(value.*);
            },
            .bytes => {
                expectType(T, lf.Bytes, "ByteArray");
                return rt.array.mkBytes(m.h, value.data);
            },
            .fin => |f| {
                expectType(T, lf.Fin(f.bound), "Fin");
                return m.fin(f.bound, value.value);
            },
            .option => |d| {
                if (@typeInfo(T) != .optional) mismatch(T, "Option");
                const x = if (value.*) |*x| x else return box(0);
                const saved = m.path.push("value");
                const r = try boxRepr(m.h, try m.convert(d.*, @TypeOf(x.*), x));
                m.path.pop(saved);
                return object.ctor(m.h, 1, &.{r});
            },
            .prod => |p| {
                if (@typeInfo(T) != .@"struct" or !@typeInfo(T).@"struct".is_tuple) mismatch(T, "Prod");
                var saved = m.path.push("fst");
                const fst = try boxRepr(m.h, try m.convert(p.fst.*, @TypeOf(value[0]), &value[0]));
                m.path.pop(saved);
                saved = m.path.push("snd");
                const S = Snd(T);
                const snd = if (value.len == 2)
                    try m.convert(p.snd.*, S, &value[1])
                else blk: {
                    var rest: S = undefined;
                    inline for (0..rest.len) |i| rest[i] = value[i + 1];
                    break :blk try m.convert(p.snd.*, S, &rest);
                };
                const boxed = try boxRepr(m.h, snd);
                m.path.pop(saved);
                return object.ctor(m.h, 0, &.{ fst, boxed });
            },
            .except => |e| {
                if (@typeInfo(T) != .@"union") mismatch(T, "Except");
                switch (value.*) {
                    .err => |*x| {
                        const saved = m.path.push("error");
                        const r = try boxRepr(m.h, try m.convert(e.err.*, @TypeOf(x.*), x));
                        m.path.pop(saved);
                        return object.ctor(m.h, 0, &.{r});
                    },
                    .ok => |*x| {
                        const saved = m.path.push("value");
                        const r = try boxRepr(m.h, try m.convert(e.ok.*, @TypeOf(x.*), x));
                        m.path.pop(saved);
                        return object.ctor(m.h, 1, &.{r});
                    },
                }
            },
            .list, .array => |d| {
                if (@typeInfo(T) != .pointer or @typeInfo(T).pointer.size != .slice) mismatch(T, "a sequence");
                const C = @typeInfo(T).pointer.child;
                // Only elements with pointers of their own can lead back to this slice.
                const nested = comptime needsFree(C);
                var key: Address = undefined;
                const open = nested and value.len > 0;
                if (open) {
                    try m.checkStack();
                    key = try m.enter(.{ .ptr = @intFromPtr(value.ptr), .len = value.len, .type_id = typeId([]const C) });
                }
                var items = try Items(desc == .list).init(m.h, value.len);
                for (value.*, 0..) |*x, i| {
                    const saved = m.path.pushIndex(i);
                    try items.add(m.h, try boxRepr(m.h, try m.convert(d.*, C, x)));
                    m.path.pop(saved);
                }
                if (open) m.leave(key);
                return items.v;
            },
            .subtype => |s| return m.refine(s, try m.convert(s.inner.*, T, value)),
            .record => |r| {
                checkFields(T, r.fields, r.lean_name);
                return m.structFields(comptime r.layout(), Repr(desc), T, value);
            },
            .enum_ => |e| {
                if (@typeInfo(T) != .@"enum") mismatch(T, e.lean_name);
                if (@typeInfo(T).@"enum".field_names.len != e.variants.len) mismatch(T, e.lean_name);
                inline for (e.variants) |v| {
                    if (value.* == @field(T, v.zig_name)) return tagRepr(Repr(desc), v.tag);
                }
                return m.fail("unknown constructor");
            },
            .sum => |s| {
                if (@typeInfo(T) != .@"union") mismatch(T, s.lean_name);
                if (@typeInfo(T).@"union".field_names.len != s.variants.len) mismatch(T, s.lean_name);
                try m.checkStack();
                const tag = std.meta.activeTag(value.*);
                inline for (s.variants) |v| {
                    if (tag == @field(std.meta.Tag(T), v.zig_name)) {
                        const P = @FieldType(T, v.zig_name);
                        const payload = &@field(value.*, v.zig_name);
                        const l = comptime v.layout();
                        const saved = m.path.push("fields");
                        const r = if (v.direct) blk: {
                            const at = m.path.push(v.fields[0].json_name);
                            const x = try m.convert(v.fields[0].desc, P, payload);
                            m.path.pop(at);
                            break :blk try m.construct(l, Repr(desc), .{x});
                        } else blk: {
                            checkFields(P, v.fields, s.lean_name ++ "." ++ v.json_name);
                            break :blk try m.structFields(l, Repr(desc), P, payload);
                        };
                        m.path.pop(saved);
                        return r;
                    }
                }
                return m.fail("unknown constructor");
            },
            .ref => comptime unreachable,
        }
    }

    fn structFields(m: *Marshal, comptime l: Layout, comptime R: type, comptime T: type, value: *const T) Error!R {
        try m.checkStack();
        var values: Fields(l) = undefined;
        inline for (l.fields, 0..) |f, i| {
            const F = @FieldType(T, f.zig_name);
            if (comptime f.indirect and !isSingle(F)) mismatch(F, "an indirect field");
            const saved = m.path.push(f.json_name);
            values[i] = try m.convert(f.desc, F, &@field(value.*, f.zig_name));
            m.path.pop(saved);
        }
        return m.construct(l, R, values);
    }

    // What JSON needs too

    pub fn string(m: *Marshal, text: []const u8) Error!V {
        if (!std.unicode.utf8ValidateSlice(text)) return m.fail("expected a string in UTF-8");
        return rt.string.mk(m.h, text);
    }

    pub fn fin(m: *Marshal, bound: u64, n: u64) Error!V {
        if (n >= bound) return m.fail("number out of range");
        return rt.bigint.natFromPublic(m.h, .fromU64(n));
    }

    /// Checks the propositions of a subtype.
    pub fn refine(m: *Marshal, comptime s: Desc.Subtype, r: Repr(s.inner.*)) Error!Repr(s.inner.*) {
        inline for (s.deciders) |d| try m.decide(d, .{r});
        try m.checkBounds(s.inner.*, s.bounds, r);
        return r;
    }

    /// The value of a constructor. It takes the owned `values` of the fields and checks its
    /// propositions; the current path leads to the fields.
    pub fn construct(m: *Marshal, comptime l: anytype, comptime R: type, values: Fields(l)) Error!R {
        inline for (l.deciders) |d| try m.decide(d, values);
        inline for (l.fields, 0..) |f, i| {
            const saved = m.path.push(f.json_name);
            try m.checkBounds(f.desc, f.bounds, values[i]);
            m.path.pop(saved);
        }
        if (l.trivial) |i| return values[i];
        if (l.num_objs == 0 and l.scalar_size == 0) return box(l.tag);
        // The object must not wait for the allocations of its boxed fields.
        var objs: [l.num_objs]V = @splat(box(0));
        inline for (l.fields, 0..) |f, i| {
            if (f.slot == .object) objs[f.slot.object] = try boxRepr(m.h, values[i]);
        }
        const v = try object.lean_alloc_ctor(m.h, l.tag, l.num_objs, l.scalar_size);
        for (objs, 0..) |x, i| object.lean_ctor_set(v, i, x);
        inline for (l.fields, 0..) |f, i| {
            if (f.slot == .scalar) object.setScalar(@TypeOf(values[i]), v, f.slot.scalar, values[i]);
        }
        return v;
    }

    fn decide(m: *Marshal, comptime d: Decider, values: anytype) Error!void {
        var args: [d.args.len]V = undefined;
        inline for (d.args, &args) |i, *arg| {
            if (@TypeOf(values[i]) == V) object.lean_inc(values[i]);
            arg.* = try boxRepr(m.h, values[i]);
        }
        if (rt.unbox(try d.decide(m.h, &args)) != 0) return;
        if (d.field.len > 0) _ = m.path.push(d.field);
        return m.fail(d.message);
    }

    fn checkBounds(m: *Marshal, comptime desc: Desc, comptime b: Bounds, r: Repr(desc)) Error!void {
        const base = comptime baseOf(desc);
        if (b.min != null or b.max != null or b.exclusive_min != null or b.exclusive_max != null) {
            var buf: [1]Limb = undefined;
            const n: BigConst = switch (base) {
                .nat, .fin => rt.bigint.natConst(r, &buf),
                .int => rt.bigint.intConst(r, &buf),
                .uint8, .uint16, .uint32, .uint64, .usize_, .int8, .int16, .int32, .int64, .isize_ => blk: {
                    const x: FixedInt(base) = @bitCast(r);
                    buf[0] = @abs(x);
                    break :blk .{ .limbs = &buf, .positive = x >= 0 };
                },
                else => @compileError("leanfran: numeric bounds of " ++ @tagName(base)),
            };
            const ok = (if (b.min) |x| n.order(comptime bigOf(x)) != .lt else true) and
                (if (b.max) |x| n.order(comptime bigOf(x)) != .gt else true) and
                (if (b.exclusive_min) |x| n.order(comptime bigOf(x)) == .gt else true) and
                (if (b.exclusive_max) |x| n.order(comptime bigOf(x)) == .lt else true);
            if (!ok) return m.fail("number out of range");
        }
        if (b.min_len != null or b.max_len != null) {
            if (base != .string) @compileError("leanfran: a length bound of " ++ @tagName(base));
            const n = object.as(object.String, r).length;
            if (n < b.min_len orelse 0) return m.fail("the string is too short");
            if (n > b.max_len orelse std.math.maxInt(u64)) return m.fail("the string is too long");
        }
        if (b.min_items != null or b.max_items != null) {
            const n = switch (base) {
                .list => listLen(r),
                .array => object.as(object.Array, r).size,
                else => @compileError("leanfran: a bound of the number of elements of " ++ @tagName(base)),
            };
            if (n < b.min_items orelse 0) return m.fail("too few elements");
            if (n > b.max_items orelse std.math.maxInt(u64)) return m.fail("too many elements");
        }
    }
};

/// The representation of a constructor without fields.
pub inline fn tagRepr(comptime R: type, comptime tag: u32) R {
    return if (R == V) box(tag) else tag;
}

/// A `List` or an `Array` of a known length under construction.
pub fn Items(comptime is_list: bool) type {
    return struct {
        v: V,
        last: V = rt.none,
        len: usize = 0,

        pub fn init(h: *Heap, n: usize) Error!@This() {
            if (is_list) return .{ .v = box(0) };
            const v = try rt.array.lean_alloc_array(h, n, n);
            @memset(object.tail(object.Array, v)[0..n], box(0));
            return .{ .v = v };
        }

        /// Adds the owned `x`.
        pub fn add(s: *@This(), h: *Heap, x: V) Error!void {
            if (is_list) {
                const cell = try object.ctor(h, 1, &.{ x, box(0) });
                if (s.last == rt.none) s.v = cell else object.lean_ctor_set(s.last, 1, cell);
                s.last = cell;
            } else {
                object.tail(object.Array, s.v)[s.len] = x;
            }
            s.len += 1;
        }
    };
}

/// The borrowed elements of a `List` or an `Array`.
pub const Iterator = struct {
    v: V,
    /// `null` for a list.
    index: ?usize,

    pub fn init(comptime is_list: bool, v: V) Iterator {
        return .{ .v = v, .index = if (is_list) null else 0 };
    }

    pub fn next(it: *Iterator) ?V {
        if (it.index) |i| {
            if (i == object.as(object.Array, it.v).size) return null;
            it.index = i + 1;
            return object.tail(object.Array, it.v)[i];
        }
        if (rt.isScalar(it.v)) return null;
        const x = object.lean_ctor_get(it.v, 0);
        it.v = object.lean_ctor_get(it.v, 1);
        return x;
    }
};

fn listLen(list: V) usize {
    var it: Iterator = .init(true, list);
    var n: usize = 0;
    while (it.next()) |_| n += 1;
    return n;
}

fn baseOf(comptime desc: Desc) Desc {
    comptime {
        var d = resolve(desc);
        while (d == .subtype) d = resolve(d.subtype.inner.*);
        return d;
    }
}

/// The Zig type of a fixed-width integer.
pub fn FixedInt(comptime desc: Desc) type {
    return switch (desc) {
        .uint8 => u8,
        .uint16 => u16,
        .uint32 => u32,
        .uint64 => u64,
        .usize_ => usize,
        .int8 => i8,
        .int16 => i16,
        .int32 => i32,
        .int64 => i64,
        .isize_ => isize,
        else => comptime unreachable,
    };
}

/// A number from its decimal digits, in static memory.
fn bigOf(comptime text: []const u8) BigConst {
    comptime {
        const negative = text.len > 0 and text[0] == '-';
        const digits = text[@intFromBool(negative)..];
        if (digits.len == 0) @compileError("leanfran: a bound without digits");
        @setEvalBranchQuota(1000 + 40 * digits.len * (digits.len / 19 + 2));
        var limbs: []const Limb = &.{0};
        for (digits) |c| {
            if (c < '0' or c > '9') @compileError("leanfran: the bound " ++ text ++ " is not a number");
            var next: [limbs.len + 1]Limb = undefined;
            var carry: u128 = c - '0';
            for (limbs, 0..) |l, i| {
                carry += @as(u128, l) * 10;
                next[i] = @truncate(carry);
                carry >>= 64;
            }
            next[limbs.len] = @truncate(carry);
            const all = next;
            limbs = all[0 .. limbs.len + @intFromBool(carry != 0)];
        }
        const zero = limbs.len == 1 and limbs[0] == 0;
        return .{ .limbs = limbs, .positive = !negative or zero };
    }
}

fn typeId(comptime T: type) usize {
    return @intFromPtr(&struct {
        const Of = T;
        var id: u8 = 0;
    }.id);
}

fn isSingle(comptime T: type) bool {
    return @typeInfo(T) == .pointer and @typeInfo(T).pointer.size == .one;
}

fn mismatch(comptime T: type, comptime what: []const u8) noreturn {
    @compileError("leanfran: the descriptor of " ++ what ++ " does not fit " ++ @typeName(T));
}

fn expectType(comptime T: type, comptime Expected: type, comptime what: []const u8) void {
    if (T != Expected) mismatch(T, what);
}

fn expectSlice(comptime T: type, comptime C: type, comptime what: []const u8) void {
    const fits = @typeInfo(T) == .pointer and @typeInfo(T).pointer.size == .slice and @typeInfo(T).pointer.child == C;
    if (!fits) mismatch(T, what);
}

fn checkFields(comptime T: type, comptime fields: []const Field, comptime what: []const u8) void {
    if (T == void and fields.len == 0) return;
    if (@typeInfo(T) != .@"struct" or @typeInfo(T).@"struct".field_names.len != fields.len) mismatch(T, what);
}

// From Lean to Zig

/// The Zig value of the boxed `v`, which is borrowed. Its memory is of `gpa`; `free` returns it.
pub fn fromLean(h: *Heap, gpa: Allocator, comptime T: type, comptime desc: Desc, v: V) Error!T {
    return fromRepr(h, gpa, T, desc, unboxRepr(Repr(desc), v));
}

/// `fromLean` of an unboxed value, for a result of generated code.
pub fn fromRepr(h: *Heap, gpa: Allocator, comptime T: type, comptime desc: Desc, r: Repr(desc)) Error!T {
    const u: Unmarshal = .{ .h = h, .gpa = gpa };
    return u.convert(T, desc, r, 0);
}

const Unmarshal = struct {
    h: *Heap,
    gpa: Allocator,

    fn convert(u: Unmarshal, comptime T: type, comptime desc: Desc, r: Repr(desc), depth: usize) Error!T {
        if (desc == .ref) return u.convert(T, comptime resolve(desc), r, depth);
        const gpa = u.gpa;
        if (comptime isSingle(T)) {
            const p = try gpa.create(@typeInfo(T).pointer.child);
            errdefer gpa.destroy(p);
            p.* = try u.convert(@TypeOf(p.*), desc, r, try u.deeper(depth));
            return p;
        }
        switch (desc) {
            .unit => return {},
            .bool_ => return r != 0,
            .uint8, .uint16, .uint32, .uint64, .usize_, .int8, .int16, .int32, .int64, .isize_ => {
                expectType(T, FixedInt(desc), @tagName(desc));
                return @bitCast(r);
            },
            .float, .float32 => return r,
            .nat => return rt.bigint.natToPublic(gpa, r),
            .int => return rt.bigint.intToPublic(gpa, r),
            .char => return @fromBackingInt(@intCast(r)),
            .string => {
                expectSlice(T, u8, "String");
                return gpa.dupe(u8, rt.string.bytes(r));
            },
            .bytes => return .{ .data = try gpa.dupe(u8, rt.array.sarrayBytes(r)) },
            .fin => return .{ .value = rt.bigint.natLow(r) },
            .option => |d| {
                if (rt.isScalar(r)) return null;
                return try u.boxed(@typeInfo(T).optional.child, d.*, object.lean_ctor_get(r, 0), depth);
            },
            .prod => |p| {
                var out: T = undefined;
                out[0] = try u.boxed(@TypeOf(out[0]), p.fst.*, object.lean_ctor_get(r, 0), depth);
                errdefer free(gpa, out[0]);
                const snd = try u.boxed(Snd(T), p.snd.*, object.lean_ctor_get(r, 1), depth);
                if (out.len == 2) {
                    out[1] = snd;
                } else {
                    inline for (0..snd.len) |i| out[i + 1] = snd[i];
                }
                return out;
            },
            .except => |e| {
                const x = object.lean_ctor_get(r, 0);
                return if (tagOf(r) == 0)
                    .{ .err = try u.boxed(@FieldType(T, "err"), e.err.*, x, depth) }
                else
                    .{ .ok = try u.boxed(@FieldType(T, "ok"), e.ok.*, x, depth) };
            },
            .list, .array => |d| {
                const C = @typeInfo(T).pointer.child;
                const n = if (desc == .list) listLen(r) else object.as(object.Array, r).size;
                const next = if (comptime needsFree(C)) try u.deeper(depth) else depth;
                const out = try gpa.alloc(C, n);
                var done: usize = 0;
                errdefer {
                    for (out[0..done]) |x| free(gpa, x);
                    gpa.free(out);
                }
                var it: Iterator = .init(desc == .list, r);
                while (it.next()) |x| : (done += 1) out[done] = try u.boxed(C, d.*, x, next);
                return out;
            },
            .subtype => |s| return u.convert(T, s.inner.*, r, depth),
            .record => |x| {
                checkFields(T, x.fields, x.lean_name);
                return u.structFields(T, comptime x.layout(), r, depth);
            },
            .enum_ => |e| {
                inline for (e.variants) |v| {
                    if (tagOf(r) == v.tag) return @field(T, v.zig_name);
                }
                return u.h.internalPanic("unexpected constructor of " ++ e.lean_name);
            },
            .sum => |s| {
                const tag = if (s.variants.len == 1) s.variants[0].tag else tagOf(r);
                inline for (s.variants) |v| {
                    if (tag == v.tag) {
                        const P = @FieldType(T, v.zig_name);
                        const l = comptime v.layout();
                        if (v.direct) return @unionInit(T, v.zig_name, try u.convert(P, v.fields[0].desc, getField(l, 0, r), depth));
                        checkFields(P, v.fields, s.lean_name ++ "." ++ v.json_name);
                        if (P == void) return @unionInit(T, v.zig_name, {});
                        return @unionInit(T, v.zig_name, try u.structFields(P, l, r, depth));
                    }
                }
                return u.h.internalPanic("unexpected constructor of " ++ s.lean_name);
            },
            .ref => comptime unreachable,
        }
    }

    fn boxed(u: Unmarshal, comptime T: type, comptime desc: Desc, v: V, depth: usize) Error!T {
        return u.convert(T, desc, unboxRepr(Repr(desc), v), depth);
    }

    fn structFields(u: Unmarshal, comptime T: type, comptime l: Layout, r: anytype, depth: usize) Error!T {
        var out: T = undefined;
        var done: usize = 0;
        errdefer {
            inline for (l.fields, 0..) |f, i| {
                if (i < done) free(u.gpa, @field(out, f.zig_name));
            }
        }
        inline for (l.fields, 0..) |f, i| {
            @field(out, f.zig_name) = try u.convert(@FieldType(T, f.zig_name), f.desc, getField(l, i, r), depth);
            done = i + 1;
        }
        return out;
    }

    fn deeper(u: Unmarshal, depth: usize) Error!usize {
        try u.h.checkStack();
        if (depth == PathBuf.default_max_depth) return error.StackOverflow;
        return depth + 1;
    }
};

// Memory of results

/// Returns the memory of a value that a function of leanfran returned. It takes a value of any
/// type and does nothing for one without memory. A chain through the last pointer of a recursive
/// type, such as the tail of a list, takes no stack.
pub fn free(gpa: Allocator, value: anytype) void {
    const T = @TypeOf(value);
    if (comptime !needsFree(T)) return;
    if (comptime isSingle(T)) {
        const C = @typeInfo(T).pointer.child;
        const x = value.*;
        gpa.destroy(value);
        return free(gpa, @as(C, x));
    }
    if (comptime !hasTail(T, T)) {
        _ = freeButTail(gpa, T, value);
        return;
    }
    var cur = value;
    while (freeButTail(gpa, T, cur)) |p| {
        cur = p.*;
        gpa.destroy(p);
    }
}

/// Whether values of the type own memory.
fn needsFree(comptime T: type) bool {
    comptime {
        return switch (@typeInfo(T)) {
            .void, .bool, .int, .float, .@"enum" => false,
            .pointer => |p| switch (p.size) {
                .one, .slice => true,
                else => @compileError("leanfran: free of " ++ @typeName(T)),
            },
            .optional => |o| needsFree(o.child),
            .array => |a| needsFree(a.child),
            .@"struct" => |s| for (s.field_types) |F| {
                if (needsFree(F)) break true;
            } else false,
            .@"union" => |u| blk: {
                if (u.tag_type == null) @compileError("leanfran: free of the untagged union " ++ @typeName(T));
                break :blk for (u.field_types) |F| {
                    if (needsFree(F)) break true;
                } else false;
            },
            else => @compileError("leanfran: free of " ++ @typeName(T)),
        };
    }
}

/// Whether a value of `T` holds a `*const Root` outside other pointers.
fn hasTail(comptime Root: type, comptime T: type) bool {
    comptime {
        return switch (@typeInfo(T)) {
            .pointer => |p| p.size == .one and p.child == Root,
            .optional => |o| hasTail(Root, o.child),
            .@"struct" => |s| tailField(Root, s.field_types) != null,
            .@"union" => |u| tailField(Root, u.field_types) != null,
            else => false,
        };
    }
}

fn tailField(comptime Root: type, comptime types: []const type) ?usize {
    comptime {
        var i = types.len;
        while (i > 0) {
            i -= 1;
            if (hasTail(Root, types[i])) return i;
        }
        return null;
    }
}

/// Frees what `value` owns except its last `*const Root`, which it returns.
fn freeButTail(gpa: Allocator, comptime Root: type, value: anytype) ?*const Root {
    const T = @TypeOf(value);
    if (comptime !needsFree(T)) return null;
    switch (@typeInfo(T)) {
        .pointer => |p| {
            if (p.size == .one) {
                if (p.child == Root) return value;
                free(gpa, value);
                return null;
            }
            if (comptime needsFree(p.child)) {
                for (value) |x| free(gpa, x);
            }
            gpa.free(value);
            return null;
        },
        .optional => return if (value) |x| freeButTail(gpa, Root, x) else null,
        .array => {
            for (value) |x| free(gpa, x);
            return null;
        },
        .@"struct" => |s| {
            const tail = comptime tailField(Root, s.field_types);
            inline for (s.field_names, 0..) |name, i| {
                if (comptime tail == null or tail.? != i) free(gpa, @field(value, name));
            }
            return if (tail) |i| freeButTail(gpa, Root, @field(value, s.field_names[i])) else null;
        },
        .@"union" => switch (value) {
            inline else => |x| return freeButTail(gpa, Root, x),
        },
        else => comptime unreachable,
    }
}

test {
    std.testing.refAllDecls(PathBuf);
}
