//! JSON of Lean values: a strict reader (RFC 8259) and a writer.
//!
//! The reader keeps the text of a number until its type is known, so that large integers stay
//! exact and `1.0` is no integer. The values pass through Lean values, whose construction checks
//! them as the arguments of a function are checked.

const std = @import("std");
const lf = @import("leanfran.zig");
const marshal = @import("marshal.zig");
const rt = @import("rt/rt.zig");

const Allocator = std.mem.Allocator;
const Error = lf.Error;
const Call = lf.Call;
const Desc = marshal.Desc;
const Layout = marshal.Layout;
const Marshal = marshal.Marshal;
const PathBuf = marshal.PathBuf;
const Repr = marshal.Repr;
const V = rt.V;
const object = rt.object;
const base64 = std.base64.standard;

/// How many arrays and objects may be inside each other.
pub const max_nesting = 128;
/// Longest text of a number.
pub const max_number = 4096;

pub fn toJson(cx: Call, value: anytype) Error![]u8 {
    return toJsonWith(cx, comptime marshal.defaultDesc(@TypeOf(value)), value);
}

/// The JSON text of a value, in memory of `cx.gpa`. Fields keep the order of the declaration.
pub fn toJsonWith(cx: Call, comptime desc: Desc, value: anytype) Error![]u8 {
    var h: rt.Heap = .init(cx);
    defer h.deinit();
    var path: PathBuf = .init();
    const r = try marshal.toRepr(&h, desc, value, &path);
    var m: Marshal = .{ .h = &h, .path = &path };
    defer m.deinit();
    var w: Writer = .{ .m = &m, .gpa = cx.gpa };
    defer w.out.deinit(cx.gpa);
    try w.write(desc, r);
    marshal.drop(&h, r);
    h.checkLiveZero();
    return w.out.toOwnedSlice(cx.gpa);
}

pub fn fromJson(comptime T: type, cx: Call, input: []const u8) Error!T {
    return fromJsonWith(T, comptime marshal.defaultDesc(T), cx, input);
}

/// Reads one JSON value, which must be the whole input. `free` returns the memory of the result.
pub fn fromJsonWith(comptime T: type, comptime desc: Desc, cx: Call, input: []const u8) Error!T {
    var h: rt.Heap = .init(cx);
    defer h.deinit();
    var path: PathBuf = .init();
    var m: Marshal = .{ .h = &h, .path = &path };
    defer m.deinit();
    var arena: std.heap.ArenaAllocator = .init(cx.gpa);
    defer arena.deinit();

    var p: Parser = .{ .m = &m, .arena = arena.allocator(), .scanner = undefined };
    p.scanner = .initCompleteInput(p.arena, input);
    const json = try p.document();
    const r = try (Reader{ .m = &m, .arena = p.arena }).read(desc, json);
    const out = try marshal.fromRepr(&h, cx.gpa, T, desc, r);
    marshal.drop(&h, r);
    h.checkLiveZero();
    return out;
}

/// A JSON value. A number is its text.
const Json = union(enum) {
    null,
    bool_: bool,
    number: []const u8,
    string: []const u8,
    array: []const Json,
    object: Object,

    const Object = std.array_hash_map.String(Json);
};

const Parser = struct {
    m: *Marshal,
    arena: Allocator,
    scanner: std.json.Scanner,

    fn document(p: *Parser) Error!Json {
        const x = try p.value(try p.next(), 0);
        // The scanner itself rejects anything but spaces here.
        if (try p.next() != .end_of_document) return p.m.fail("unexpected input after the value");
        return x;
    }

    fn next(p: *Parser) Error!std.json.Token {
        // The default limit of the length would reject long strings with escapes only.
        return p.scanner.nextAllocMax(p.arena, .alloc_if_needed, std.math.maxInt(usize)) catch |err| switch (err) {
            error.OutOfMemory => error.OutOfMemory,
            error.UnexpectedEndOfInput => p.m.fail("unexpected end of the JSON text"),
            error.SyntaxError => p.m.fail("invalid JSON"),
            error.ValueTooLong => p.m.fail("the text is too long"),
        };
    }

    /// `depth` is the number of arrays and objects around the value.
    fn value(p: *Parser, token: std.json.Token, depth: usize) Error!Json {
        if (depth == max_nesting and (token == .array_begin or token == .object_begin)) return p.m.fail("nesting limit");
        try p.m.checkStack();
        switch (token) {
            .null => return .null,
            .true => return .{ .bool_ = true },
            .false => return .{ .bool_ = false },
            .number, .allocated_number => |text| {
                if (text.len > max_number) return p.m.fail("number too long");
                return .{ .number = text };
            },
            .string, .allocated_string => |text| return .{ .string = text },
            .array_begin => {
                var items: std.ArrayList(Json) = .empty;
                while (true) {
                    const saved = p.m.path.pushIndex(items.items.len);
                    const t = try p.next();
                    if (t == .array_end) {
                        p.m.path.pop(saved);
                        return .{ .array = items.items };
                    }
                    try items.append(p.arena, try p.value(t, depth + 1));
                    p.m.path.pop(saved);
                }
            },
            .object_begin => {
                var fields: Json.Object = .empty;
                while (true) {
                    const key = switch (try p.next()) {
                        .object_end => return .{ .object = fields },
                        .string, .allocated_string => |key| key,
                        else => return p.m.fail("expected a key"),
                    };
                    const saved = p.m.path.push(key);
                    const slot = try fields.getOrPut(p.arena, key);
                    if (slot.found_existing) return p.m.fail("duplicate key");
                    // The nested values do not touch this map.
                    slot.value_ptr.* = try p.value(try p.next(), depth + 1);
                    p.m.path.pop(saved);
                }
            },
            else => return p.m.fail("expected a value"),
        }
    }
};

/// Makes checked Lean values. The input is at most `max_nesting` deep, so no value is too deep.
const Reader = struct {
    m: *Marshal,
    arena: Allocator,

    fn read(s: Reader, comptime desc: Desc, j: Json) Error!Repr(desc) {
        const m = s.m;
        switch (desc) {
            .ref => return s.read(comptime marshal.resolve(desc), j),
            .unit => return if (j == .null) rt.box(0) else m.fail("expected null"),
            .bool_ => return if (j == .bool_) @intFromBool(j.bool_) else m.fail("expected a boolean"),
            .uint8, .uint16, .uint32, .uint64, .usize_, .int8, .int16, .int32, .int64, .isize_ => {
                return @bitCast(try s.fixed(marshal.FixedInt(desc), j));
            },
            .nat => {
                const text = try s.integer(j);
                if (text[0] == '-') return m.fail("expected a natural number");
                return rt.bigint.lean_cstr_to_nat(m.h, text);
            },
            .int => return rt.bigint.lean_cstr_to_int(m.h, try s.integer(j)),
            .fin => |f| return m.fin(f.bound, try s.fixed(u64, j)),
            .float, .float32 => {
                if (j != .number) return m.fail("expected a number");
                const x = std.fmt.parseFloat(Repr(desc), j.number) catch return m.fail("expected a number");
                return if (std.math.isFinite(x)) x else m.fail("number out of range");
            },
            .char => {
                const text = try s.string(j, "expected a string of one character");
                const n = if (text.len == 0) 0 else std.unicode.utf8ByteSequenceLength(text[0]) catch 0;
                if (n == 0 or n != text.len) return m.fail("expected a string of one character");
                return std.unicode.utf8Decode(text) catch m.fail("expected a string of one character");
            },
            .string => return m.string(try s.string(j, "expected a string")),
            .bytes => return s.bytes(try s.string(j, "expected a string in Base64")),
            .option => |d| {
                if (j == .object and j.object.count() == 0) return rt.box(0);
                const x = try s.members(j, &.{"value"});
                return object.ctor(m.h, 1, &.{try s.member(d.*, "value", x[0])});
            },
            .prod => |p| {
                const x = try s.members(j, &.{ "fst", "snd" });
                const fst = try s.member(p.fst.*, "fst", x[0]);
                const snd = try s.member(p.snd.*, "snd", x[1]);
                return object.ctor(m.h, 0, &.{ fst, snd });
            },
            .except => |e| {
                if (j == .object and j.object.contains("error")) {
                    const x = try s.members(j, &.{"error"});
                    return object.ctor(m.h, 0, &.{try s.member(e.err.*, "error", x[0])});
                }
                const x = try s.members(j, &.{"value"});
                return object.ctor(m.h, 1, &.{try s.member(e.ok.*, "value", x[0])});
            },
            .list, .array => |d| {
                if (j != .array) return m.fail("expected an array");
                try m.checkStack();
                var items = try marshal.Items(desc == .list).init(m.h, j.array.len);
                for (j.array, 0..) |x, i| {
                    const saved = m.path.pushIndex(i);
                    try items.add(m.h, try marshal.boxRepr(m.h, try s.read(d.*, x)));
                    m.path.pop(saved);
                }
                return items.v;
            },
            .subtype => |t| return m.refine(t, try s.read(t.inner.*, j)),
            .record => |r| return s.constructor(comptime r.layout(), Repr(desc), j),
            .enum_ => |e| {
                const name = try s.string(j, "expected the name of a constructor");
                inline for (e.variants) |v| {
                    if (std.mem.eql(u8, name, v.json_name)) return marshal.tagRepr(Repr(desc), v.tag);
                }
                return m.fail("unknown constructor");
            },
            .sum => |t| {
                const x = try s.members(j, &.{ "ctor", "fields" });
                var saved = m.path.push("ctor");
                const name = try s.string(x[0], "expected the name of a constructor");
                inline for (t.variants) |v| {
                    if (std.mem.eql(u8, name, v.json_name)) {
                        m.path.pop(saved);
                        saved = m.path.push("fields");
                        const r = try s.constructor(comptime v.layout(), Repr(desc), x[1]);
                        m.path.pop(saved);
                        return r;
                    }
                }
                return m.fail("unknown constructor");
            },
        }
    }

    fn constructor(s: Reader, comptime l: Layout, comptime R: type, j: Json) Error!R {
        try s.m.checkStack();
        const names = comptime blk: {
            var names: [l.fields.len][]const u8 = undefined;
            for (l.fields, &names) |f, *name| name.* = f.json_name;
            break :blk names;
        };
        const members_ = try s.members(j, &names);
        var values: marshal.Fields(l) = undefined;
        inline for (l.fields, 0..) |f, i| {
            const saved = s.m.path.push(f.json_name);
            values[i] = try s.read(f.desc, members_[i]);
            s.m.path.pop(saved);
        }
        return s.m.construct(l, R, values);
    }

    fn member(s: Reader, comptime desc: Desc, comptime name: []const u8, j: Json) Error!V {
        const saved = s.m.path.push(name);
        const v = try marshal.boxRepr(s.m.h, try s.read(desc, j));
        s.m.path.pop(saved);
        return v;
    }

    /// The values of exactly the keys `names`.
    fn members(s: Reader, j: Json, comptime names: []const []const u8) Error![names.len]Json {
        const m = s.m;
        if (j != .object) return m.fail("expected an object");
        var out: [names.len]Json = undefined;
        inline for (names, &out) |name, *x| {
            x.* = j.object.get(name) orelse {
                _ = m.path.push(name);
                return m.fail("missing field");
            };
        }
        if (j.object.count() == names.len) return out;
        // The least of the other keys, so that the error does not depend on their order.
        var least: ?[]const u8 = null;
        next: for (j.object.keys()) |key| {
            inline for (names) |name| {
                if (std.mem.eql(u8, key, name)) continue :next;
            }
            if (least == null or std.mem.lessThan(u8, key, least.?)) least = key;
        }
        _ = m.path.push(least.?);
        return m.fail("unexpected field");
    }

    fn string(s: Reader, j: Json, msg: []const u8) Error![]const u8 {
        return if (j == .string) j.string else s.m.fail(msg);
    }

    /// The text of a number without a fraction and an exponent.
    fn integer(s: Reader, j: Json) Error![]const u8 {
        if (j != .number or std.mem.findAny(u8, j.number, ".eE") != null) return s.m.fail("expected an integer");
        return if (std.mem.eql(u8, j.number, "-0")) "0" else j.number;
    }

    fn fixed(s: Reader, comptime I: type, j: Json) Error!I {
        return std.fmt.parseInt(I, try s.integer(j), 10) catch s.m.fail("number out of range");
    }

    /// Only the text that the encoder writes is valid.
    fn bytes(s: Reader, text: []const u8) Error!V {
        const msg = "expected canonical Base64";
        const n = base64.Decoder.calcSizeForSlice(text) catch return s.m.fail(msg);
        const data = try s.arena.alloc(u8, n);
        base64.Decoder.decode(data, text) catch return s.m.fail(msg);
        const again = try s.arena.alloc(u8, base64.Encoder.calcSize(n));
        if (!std.mem.eql(u8, base64.Encoder.encode(again, data), text)) return s.m.fail(msg);
        return rt.array.mkBytes(s.m.h, data);
    }
};

const Writer = struct {
    m: *Marshal,
    gpa: Allocator,
    out: std.ArrayList(u8) = .empty,

    fn raw(w: *Writer, text: []const u8) Error!void {
        try w.out.appendSlice(w.gpa, text);
    }

    fn write(w: *Writer, comptime desc: Desc, r: Repr(desc)) Error!void {
        const m = w.m;
        switch (desc) {
            .ref => return w.write(comptime marshal.resolve(desc), r),
            .unit => try w.raw("null"),
            .bool_ => try w.raw(if (r != 0) "true" else "false"),
            .uint8, .uint16, .uint32, .uint64, .usize_, .int8, .int16, .int32, .int64, .isize_ => {
                try w.out.print(w.gpa, "{d}", .{@as(marshal.FixedInt(desc), @bitCast(r))});
            },
            .nat, .fin => try w.big(&rt.bigint.natConst, r),
            .int => try w.big(&rt.bigint.intConst, r),
            .float => try w.float(r),
            // The digits of the exact `f64`, so that the largest `f32` is the maximum of the schema.
            .float32 => try w.float(@as(f64, r)),
            .char => {
                var buf: [4]u8 = undefined;
                const n = std.unicode.utf8Encode(@intCast(r), &buf) catch unreachable;
                try w.string(buf[0..n]);
            },
            .string => try w.string(rt.string.bytes(r)),
            .bytes => {
                const data = rt.array.sarrayBytes(r);
                try w.raw("\"");
                _ = base64.Encoder.encode(try w.out.addManyAsSlice(w.gpa, base64.Encoder.calcSize(data.len)), data);
                try w.raw("\"");
            },
            .option => |d| {
                if (rt.isScalar(r)) return w.raw("{}");
                try w.raw("{");
                try w.boxed(d.*, "value", object.lean_ctor_get(r, 0));
                try w.raw("}");
            },
            .prod => |p| {
                try w.raw("{");
                try w.boxed(p.fst.*, "fst", object.lean_ctor_get(r, 0));
                try w.raw(",");
                try w.boxed(p.snd.*, "snd", object.lean_ctor_get(r, 1));
                try w.raw("}");
            },
            .except => |e| {
                const x = object.lean_ctor_get(r, 0);
                try w.raw("{");
                if (marshal.tagOf(r) == 0) try w.boxed(e.err.*, "error", x) else try w.boxed(e.ok.*, "value", x);
                try w.raw("}");
            },
            .list, .array => |d| {
                try m.checkStack();
                try w.raw("[");
                var it: marshal.Iterator = .init(desc == .list, r);
                var i: usize = 0;
                while (it.next()) |x| : (i += 1) {
                    if (i > 0) try w.raw(",");
                    const saved = m.path.pushIndex(i);
                    try w.write(d.*, marshal.unboxRepr(Repr(d.*), x));
                    m.path.pop(saved);
                }
                try w.raw("]");
            },
            .subtype => |s| try w.write(s.inner.*, r),
            .record => |x| try w.constructor(comptime x.layout(), r),
            .enum_ => |e| {
                inline for (e.variants) |v| {
                    if (marshal.tagOf(r) == v.tag) return w.string(v.json_name);
                }
                return m.h.internalPanic("unexpected constructor of " ++ e.lean_name);
            },
            .sum => |s| {
                const tag = if (s.variants.len == 1) s.variants[0].tag else marshal.tagOf(r);
                inline for (s.variants) |v| {
                    if (tag == v.tag) {
                        try w.raw("{\"ctor\":");
                        try w.string(v.json_name);
                        try w.raw(",\"fields\":");
                        const saved = m.path.push("fields");
                        try w.constructor(comptime v.layout(), r);
                        m.path.pop(saved);
                        return w.raw("}");
                    }
                }
                return m.h.internalPanic("unexpected constructor of " ++ s.lean_name);
            },
        }
    }

    fn constructor(w: *Writer, comptime l: Layout, r: anytype) Error!void {
        try w.m.checkStack();
        try w.raw("{");
        inline for (l.fields, 0..) |f, i| {
            if (i > 0) try w.raw(",");
            try w.key(f.json_name);
            const saved = w.m.path.push(f.json_name);
            try w.write(f.desc, marshal.getField(l, i, r));
            w.m.path.pop(saved);
        }
        try w.raw("}");
    }

    fn boxed(w: *Writer, comptime desc: Desc, comptime name: []const u8, v: V) Error!void {
        try w.key(name);
        const saved = w.m.path.push(name);
        try w.write(desc, marshal.unboxRepr(Repr(desc), v));
        w.m.path.pop(saved);
    }

    fn key(w: *Writer, name: []const u8) Error!void {
        try w.string(name);
        try w.raw(":");
    }

    fn string(w: *Writer, text: []const u8) Error!void {
        return writeString(&w.out, w.gpa, text);
    }

    fn big(w: *Writer, toConst: *const @TypeOf(rt.bigint.natConst), v: V) Error!void {
        var buf: [1]std.math.big.Limb = undefined;
        const digits = try toConst(v, &buf).toStringAlloc(w.gpa, 10, .lower);
        defer w.gpa.free(digits);
        try w.raw(digits);
    }

    /// The shortest digits that read back as the same number.
    fn float(w: *Writer, x: f64) Error!void {
        if (!std.math.isFinite(x)) return w.m.fail("JSON has no infinity and no NaN");
        const a = @abs(x);
        if (a != 0 and (a < 1e-5 or a >= 1e16)) return w.out.print(w.gpa, "{e}", .{x});
        const start = w.out.items.len;
        try w.out.print(w.gpa, "{d}", .{x});
        if (std.mem.findScalar(u8, w.out.items[start..], '.') == null) try w.raw(".0");
    }
};

pub fn writeString(out: *std.ArrayList(u8), gpa: Allocator, text: []const u8) Allocator.Error!void {
    try out.append(gpa, '"');
    var start: usize = 0;
    for (text, 0..) |c, i| {
        if (c >= 0x20 and c != '"' and c != '\\') continue;
        try out.appendSlice(gpa, text[start..i]);
        start = i + 1;
        if (c < 0x20) try out.print(gpa, "\\u{x:0>4}", .{c}) else try out.appendSlice(gpa, &.{ '\\', c });
    }
    try out.appendSlice(gpa, text[start..]);
    try out.append(gpa, '"');
}
