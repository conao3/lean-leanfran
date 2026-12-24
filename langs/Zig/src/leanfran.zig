//! The runtime of Lean code that leanfran compiles to Zig, and the types of its public functions.

const std = @import("std");
const builtin = @import("builtin");

const Allocator = std.mem.Allocator;
const Limb = std.math.big.Limb;
const BigConst = std.math.big.int.Const;
const BigMutable = std.math.big.int.Mutable;

comptime {
    const v = builtin.zig_version;
    if (v.major != 0 or v.minor != 17) {
        @compileError("leanfran requires Zig 0.17.x");
    }
    if (@bitSizeOf(usize) != 64) {
        @compileError("leanfran requires a 64-bit target (@bitSizeOf(usize) == 64)");
    }
    if (builtin.cpu.arch != .x86_64 and builtin.cpu.arch != .aarch64) {
        @compileError("leanfran supports x86_64 and aarch64 targets");
    }
}

pub const ver = @import("version.zig");
pub const version = ver.version;
pub const generator_version = ver.generator_version;
pub const lean_version = ver.lean_version;

pub const rt = @import("rt/rt.zig");

/// What a call does on a Lean `panic!`: fail with `error.LeanPanic`, or go on with the default
/// value, as compiled Lean does. Both record the first panic in `diag`.
pub const OnPanic = enum { fail, proceed };

pub const Error = error{ OutOfMemory, Invalid, LeanPanic, StackOverflow };

/// `LeanIo` is an `IO.Error` that the Lean function throws.
pub const IoError = Error || error{LeanIo};

/// Where and why a call failed, in fixed buffers.
pub const Diagnostics = struct {
    path_buf: [256]u8 = undefined,
    path_len: u16 = 0,
    msg_buf: [512]u8 = undefined,
    msg_len: u16 = 0,

    /// The place in the argument, or the declaration and the position of a panic.
    pub fn path(self: *const Diagnostics) []const u8 {
        return self.path_buf[0..self.path_len];
    }

    pub fn message(self: *const Diagnostics) []const u8 {
        return self.msg_buf[0..self.msg_len];
    }

    /// Copies both texts. A text that is too long is cut between two code points and ends with
    /// `...`.
    pub fn set(self: *Diagnostics, new_path: []const u8, msg: []const u8) void {
        self.path_len = @intCast(copyCut(&self.path_buf, new_path));
        self.msg_len = @intCast(copyCut(&self.msg_buf, msg));
    }

    pub fn clear(self: *Diagnostics) void {
        self.path_len = 0;
        self.msg_len = 0;
    }

    fn copyCut(buf: []u8, text: []const u8) usize {
        if (text.len <= buf.len) {
            @memmove(buf[0..text.len], text);
            return text.len;
        }
        const dots = "...";
        var n = buf.len - dots.len;
        while (n > 0 and text[n] & 0xC0 == 0x80) n -= 1;
        @memmove(buf[0..n], text[0..n]);
        @memcpy(buf[n..][0..dots.len], dots);
        return n + dots.len;
    }
};

/// The context of a call of a pure function.
pub const Call = struct {
    gpa: Allocator,
    diag: ?*Diagnostics = null,
    on_panic: OnPanic = .fail,
    /// Stack that the call may use. The default is what the calls around it on this thread or
    /// `callOnStack` left, or 384 KiB. A call inside another one never gets more than that one has.
    stack_bytes: ?usize = null,
};

/// The context of a call of an `IO` function.
pub const IoCall = struct {
    gpa: Allocator,
    io: std.Io,
    diag: ?*Diagnostics = null,
    on_panic: OnPanic = .fail,
    stack_bytes: ?usize = null,
};

/// The lowest address that a frame of this thread may have: the limit of the innermost call, or
/// that of `callOnStack`. It is null outside both.
pub threadlocal var tls_stack_limit: ?usize = null;

/// Part of the stack of `callOnStack` that is left to code without stack checks.
const stack_reserve = 128 << 10;

fn OnStack(comptime func: anytype) type {
    const R = @typeInfo(@TypeOf(func)).@"fn".return_type orelse
        @compileError("callOnStack: the function is generic; pass a function with a concrete return type");
    return switch (@typeInfo(R)) {
        .error_union => |u| (u.error_set || Error)!u.payload,
        else => Error!R,
    };
}

/// Runs `func` with `args` on a new thread with a stack of `stack_bytes` and waits for its
/// result. The Lean calls in it may use that stack, less a reserve of 128 KiB. A stack that is not
/// larger than the reserve is `error.StackOverflow`. `error.OutOfMemory` also means that the thread
/// could not start, as with a stack that no address space holds.
pub fn callOnStack(comptime stack_bytes: usize, comptime func: anytype, args: anytype) OnStack(func) {
    const Frame = struct {
        result: OnStack(func) = undefined,

        fn run(self: *@This(), a: *const @TypeOf(args)) void {
            tls_stack_limit = @frameAddress() -| (stack_bytes -| stack_reserve);
            defer tls_stack_limit = null;
            self.result = @call(.auto, func, a.*);
        }
    };
    if (stack_bytes <= stack_reserve) return error.StackOverflow;
    // Below this bound, neither the rounding nor the guard page that `spawn` adds overflows.
    if (stack_bytes > std.math.maxInt(isize)) return error.OutOfMemory;
    // macOS only accepts whole pages.
    const stack_size = std.mem.alignForward(usize, stack_bytes, std.heap.pageSize());
    var frame: Frame = .{};
    const thread = std.Thread.spawn(.{ .stack_size = stack_size }, Frame.run, .{ &frame, &args }) catch
        return error.OutOfMemory;
    thread.join();
    return frame.result;
}

/// The Lean block that a generated module was made from.
pub const Block = struct {
    name: []const u8,
    uses: []const []const u8 = &.{},
    source: []const u8,
};

/// The generated module `Gen` of the Lean block `source`. A block that was edited after the last
/// `sync` is a compile error.
pub fn lean(comptime Gen: type, comptime source: []const u8) type {
    return leanWith(Gen, .{}, source);
}

/// `lean` with options: `.uses` names the blocks that this one imports.
pub fn leanWith(comptime Gen: type, comptime opts: anytype, comptime source: []const u8) type {
    comptime {
        const block: Block = Gen.leanfran_block;
        const uses: []const []const u8 = if (@hasField(@TypeOf(opts), "uses")) opts.uses else &.{};
        @setEvalBranchQuota(10_000 + 20 * (source.len + block.source.len));
        var fresh = eqlText(block.source, source) and block.uses.len == uses.len;
        if (fresh) {
            for (block.uses, uses) |a, b| fresh = fresh and eqlText(a, b);
        }
        if (!fresh) {
            @compileError("leanfran: the Lean block " ++ block.name ++
                " is out of date; run 'leanfran --lang zig sync'");
        }
        return Gen;
    }
}

fn eqlText(comptime a: []const u8, comptime b: []const u8) bool {
    if (a.len != b.len) return false;
    for (a, b) |x, y| {
        if (x != y) return false;
    }
    return true;
}

/// A Lean `Char`: a code point that is not a surrogate.
pub const Char = enum(u21) {
    _,

    pub fn init(cp: u21) Error!Char {
        const c: Char = @fromBackingInt(@intCast(cp));
        return if (c.isValid()) c else error.Invalid;
    }

    pub fn isValid(self: Char) bool {
        const cp = @backingInt(self);
        return cp <= 0x10FFFF and !(cp >= 0xD800 and cp <= 0xDFFF);
    }
};

/// A Lean `ByteArray`, to tell it from a string.
pub const Bytes = struct { data: []const u8 };

/// A Lean `Nat`. `big_limbs` holds a value above `maxInt(u64)`, without leading zero limbs.
pub const Nat = struct {
    small: u64 = 0,
    big_limbs: ?[]const Limb = null,

    pub fn fromU64(n: u64) Nat {
        return .{ .small = n };
    }

    /// The value if it fits.
    pub fn toU64(self: Nat) ?u64 {
        return if (self.big_limbs == null) self.small else null;
    }

    /// Reads decimal digits. The result owns memory of `gpa`; free it with `deinit`.
    pub fn parseDecimal(gpa: Allocator, text: []const u8) Error!Nat {
        if (text.len == 0) return error.Invalid;
        for (text) |c| {
            if (!std.ascii.isDigit(c)) return error.Invalid;
        }
        const limbs = try parseLimbs(gpa, text);
        defer gpa.free(limbs.buf);
        return fromLimbs(gpa, limbs.used);
    }

    /// Copies normalized or unnormalized `limbs`, the lowest one first.
    pub fn fromLimbs(gpa: Allocator, limbs: []const Limb) Error!Nat {
        const used = trimLimbs(limbs);
        if (used.len == 0) return .{};
        if (used.len == 1) return .{ .small = used[0] };
        return .{ .big_limbs = try gpa.dupe(Limb, used) };
    }

    /// The decimal digits, in memory of `gpa`.
    pub fn formatDecimal(self: Nat, gpa: Allocator) Error![]u8 {
        var buf: [1]Limb = undefined;
        return self.toConst(&buf).toStringAlloc(gpa, 10, .lower);
    }

    /// The value for `std.math.big`; `buf` holds a small one.
    pub fn toConst(self: *const Nat, buf: *[1]Limb) BigConst {
        if (self.big_limbs) |l| return .{ .limbs = l, .positive = true };
        buf[0] = self.small;
        return .{ .limbs = buf, .positive = true };
    }

    pub fn order(a: Nat, b: Nat) std.math.Order {
        var x: [1]Limb = undefined;
        var y: [1]Limb = undefined;
        return a.toConst(&x).order(b.toConst(&y));
    }

    pub fn eql(a: Nat, b: Nat) bool {
        return a.order(b) == .eq;
    }

    pub fn deinit(self: *Nat, gpa: Allocator) void {
        if (self.big_limbs) |l| gpa.free(l);
        self.* = .{};
    }
};

/// A Lean `Int`. `big_limbs` holds the magnitude of a value outside `i64`, without leading zero
/// limbs, and `negative` its sign.
pub const Int = struct {
    small: i64 = 0,
    negative: bool = false,
    big_limbs: ?[]const Limb = null,

    pub fn fromI64(n: i64) Int {
        return .{ .small = n, .negative = n < 0 };
    }

    /// The value if it fits.
    pub fn toI64(self: Int) ?i64 {
        return if (self.big_limbs == null) self.small else null;
    }

    /// Reads decimal digits after an optional `-`. The result owns memory of `gpa`; free it with
    /// `deinit`.
    pub fn parseDecimal(gpa: Allocator, text: []const u8) Error!Int {
        const negative = text.len > 0 and text[0] == '-';
        const digits = text[@intFromBool(negative)..];
        if (digits.len == 0) return error.Invalid;
        for (digits) |c| {
            if (!std.ascii.isDigit(c)) return error.Invalid;
        }
        const limbs = try parseLimbs(gpa, digits);
        defer gpa.free(limbs.buf);
        return fromLimbs(gpa, negative, limbs.used);
    }

    /// Copies the magnitude `limbs`, the lowest one first.
    pub fn fromLimbs(gpa: Allocator, negative: bool, limbs: []const Limb) Error!Int {
        const used = trimLimbs(limbs);
        if (used.len == 0) return .{};
        if (used.len == 1) {
            const signed: i128 = if (negative) -@as(i128, used[0]) else used[0];
            if (std.math.cast(i64, signed)) |n| return .fromI64(n);
        }
        return .{ .negative = negative, .big_limbs = try gpa.dupe(Limb, used) };
    }

    /// The decimal digits, in memory of `gpa`.
    pub fn formatDecimal(self: Int, gpa: Allocator) Error![]u8 {
        var buf: [1]Limb = undefined;
        return self.toConst(&buf).toStringAlloc(gpa, 10, .lower);
    }

    /// The value for `std.math.big`; `buf` holds a small one.
    pub fn toConst(self: *const Int, buf: *[1]Limb) BigConst {
        if (self.big_limbs) |l| return .{ .limbs = l, .positive = !self.negative };
        buf[0] = @abs(self.small);
        return .{ .limbs = buf, .positive = self.small >= 0 };
    }

    pub fn order(a: Int, b: Int) std.math.Order {
        var x: [1]Limb = undefined;
        var y: [1]Limb = undefined;
        return a.toConst(&x).order(b.toConst(&y));
    }

    pub fn eql(a: Int, b: Int) bool {
        return a.order(b) == .eq;
    }

    pub fn deinit(self: *Int, gpa: Allocator) void {
        if (self.big_limbs) |l| gpa.free(l);
        self.* = .{};
    }
};

fn trimLimbs(limbs: []const Limb) []const Limb {
    var n = limbs.len;
    while (n > 0 and limbs[n - 1] == 0) n -= 1;
    return limbs[0..n];
}

fn parseLimbs(gpa: Allocator, digits: []const u8) Error!struct { buf: []Limb, used: []const Limb } {
    // 19 digits fit a limb.
    const buf = try gpa.alloc(Limb, digits.len / 19 + 2);
    var m: BigMutable = .{ .limbs = buf, .len = 1, .positive = true };
    m.setString(10, digits) catch unreachable;
    return .{ .buf = buf, .used = buf[0..m.len] };
}

/// A Lean `Fin n`.
pub fn Fin(comptime n: u64) type {
    return struct {
        value: u64,

        const Self = @This();
        pub const bound = n;

        pub fn init(v: u64) Error!Self {
            return if (v < n) .{ .value = v } else error.Invalid;
        }
    };
}

/// A Lean `Except E A`.
pub fn Except(comptime E: type, comptime A: type) type {
    return union(enum) { err: E, ok: A };
}

/// The dialect of a JSON Schema.
pub const SchemaTarget = enum { draft_2020_12, draft_07, openapi_3_0 };

const marshal = @import("marshal.zig");
const json = @import("json.zig");
const schema = @import("schema.zig");

/// How Lean stores the values of a type. A generated type has one as `leanfran_desc`.
pub const Desc = marshal.Desc;
pub const Field = marshal.Field;
pub const Slot = marshal.Slot;
pub const Bounds = marshal.Bounds;
pub const Decider = marshal.Decider;
pub const PathBuf = marshal.PathBuf;
pub const Repr = marshal.Repr;
pub const defaultDesc = marshal.defaultDesc;

pub const validate = marshal.validate;
pub const validateWith = marshal.validateWith;
pub const free = marshal.free;
pub const toLean = marshal.toLean;
pub const fromLean = marshal.fromLean;
/// `toLean` and `fromLean` of unboxed values, such as the scalar parameters of generated code.
pub const toRepr = marshal.toRepr;
pub const fromRepr = marshal.fromRepr;

pub const toJson = json.toJson;
pub const toJsonWith = json.toJsonWith;
pub const fromJson = json.fromJson;
pub const fromJsonWith = json.fromJsonWith;

pub const jsonSchema = schema.jsonSchema;
pub const jsonSchemaWith = schema.jsonSchemaWith;
/// Another name of `jsonSchemaWith`.
pub const jsonSchemaFor = schema.jsonSchemaWith;

test "version constants" {
    try std.testing.expect(version.len > 0);
    try std.testing.expectEqual(@as(usize, 2), std.mem.count(u8, version, "."));
    try std.testing.expectEqual(@as(u32, 1), generator_version);
    try std.testing.expectEqualStrings("4.35.0", lean_version);
}

test {
    std.testing.refAllDecls(@This());
    std.testing.refAllDecls(Nat);
    std.testing.refAllDecls(Int);
    _ = marshal;
    _ = json;
    _ = schema;
}
