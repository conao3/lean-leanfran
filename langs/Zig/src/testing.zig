//! `leanfran_testing`: random tests of the functions with `// leanfran:model` against their Lean
//! contracts. Every function runs in a forked process, so that a panic ends one check only.

const std = @import("std");
const builtin = @import("builtin");
const lf = @import("leanfran");

const Allocator = std.mem.Allocator;
const Limb = std.math.big.Limb;
const Writer = std.Io.Writer;
const native_os = builtin.os.tag;

comptime {
    if (builtin.mode == .fast or builtin.mode == .small) {
        @compileError("leanfran_testing requires Debug or ReleaseSafe so Zig safety checks remain active");
    }
    if (native_os != .linux and native_os != .macos) {
        @compileError("leanfran_testing supports Linux and macOS");
    }
}

// Configuration

pub const ConfigError = error{ InvalidEnvironment, OutOfMemory };

pub const Config = struct {
    /// Number of inputs of each function for which `requires` holds.
    runs: u32 = 200,
    seed: u64 = 1,
    /// A check fails after discarding more than `runs * max_discards_factor` inputs for which `requires` is false.
    max_discards_factor: u32 = 100,
    /// A process that takes longer for one step of a check is killed. What the function prints is
    /// not a sign of life.
    timeout_ms: u31 = 10_000,

    /// Reads `LEANFRAN_RUNS` and `LEANFRAN_SEED` of the process, without libc too.
    pub fn fromEnv(gpa: Allocator, io: std.Io) ConfigError!Config {
        if (builtin.is_test) return fromEnviron(gpa, std.testing.environ);
        if (builtin.link_libc) {
            const entries: [*:null]const ?[*:0]const u8 = @ptrCast(std.c.environ);
            return fromEnviron(gpa, .{ .block = .{ .slice = std.mem.span(entries) } });
        }
        if (native_os != .linux) return .{};
        const text = std.Io.Dir.cwd().readFileAlloc(io, "/proc/self/environ", gpa, .unlimited) catch |err| switch (err) {
            error.OutOfMemory => return error.OutOfMemory,
            else => {
                complain("leanfran: could not read /proc/self/environ: {t}\n", .{err});
                return error.InvalidEnvironment;
            },
        };
        defer gpa.free(text);
        var runs: ?[]const u8 = null;
        var seed: ?[]const u8 = null;
        var entries = std.mem.splitScalar(u8, text, 0);
        while (entries.next()) |entry| {
            if (std.mem.cutPrefix(u8, entry, "LEANFRAN_RUNS=")) |x| runs = runs orelse x;
            if (std.mem.cutPrefix(u8, entry, "LEANFRAN_SEED=")) |x| seed = seed orelse x;
        }
        return fromTexts(runs, seed);
    }

    fn fromEnviron(gpa: Allocator, environ: std.process.Environ) ConfigError!Config {
        var map = environ.createMap(gpa) catch return error.OutOfMemory;
        defer map.deinit();
        return fromEnvironMap(&map);
    }

    /// Reads the variables from a map such as `std.process.Init.environ_map`.
    pub fn fromEnvironMap(map: *const std.process.Environ.Map) ConfigError!Config {
        return fromTexts(map.get("LEANFRAN_RUNS"), map.get("LEANFRAN_SEED"));
    }

    fn fromTexts(runs: ?[]const u8, seed: ?[]const u8) ConfigError!Config {
        const default: Config = .{};
        return .{
            .runs = @intCast(try number("LEANFRAN_RUNS", runs, default.runs, 1, std.math.maxInt(i32))),
            .seed = try number("LEANFRAN_SEED", seed, default.seed, 0, std.math.maxInt(i64)),
        };
    }

    fn number(name: []const u8, text: ?[]const u8, default: u64, least: u64, most: u64) ConfigError!u64 {
        const digits = text orelse return default;
        if (digits.len == 0) return default;
        const valid = for (digits) |c| {
            if (!std.ascii.isDigit(c)) break false;
        } else true;
        if (valid) {
            if (std.fmt.parseInt(u64, digits, 10)) |n| {
                if (n >= least and n <= most) return n;
            } else |_| {}
        }
        complain("leanfran: {s} must be a decimal number between {d} and {d} (got \"{s}\")\n", .{ name, least, most, digits });
        return error.InvalidEnvironment;
    }
};

fn complain(comptime format: []const u8, args: anytype) void {
    var buf: [1024]u8 = undefined;
    var w: Writer = .fixed(&buf);
    w.print(format, args) catch {};
    sys.writeAll(2, w.buffered());
}

// Random numbers

/// SplitMix64.
pub const Random = struct {
    state: u64,

    const step = 0x9E3779B97F4A7C15;

    /// The numbers of one input of the function `id`. An input depends on nothing else, so that
    /// each process can build it.
    pub fn init(seed: u64, id: []const u8, attempt: u64) Random {
        var hash: u64 = 0xCBF29CE484222325;
        for (id) |c| hash = (hash ^ c) *% 0x100000001B3;
        var r: Random = .{ .state = seed ^ hash };
        return .{ .state = r.next() ^ mix(attempt *% step) };
    }

    pub fn next(r: *Random) u64 {
        r.state +%= step;
        return mix(r.state);
    }

    pub fn below(r: *Random, n: u64) u64 {
        return r.next() % n;
    }

    fn mix(n: u64) u64 {
        var z = n;
        z = (z ^ (z >> 30)) *% 0xBF58476D1CE4E5B9;
        z = (z ^ (z >> 27)) *% 0x94D049BB133111EB;
        return z ^ (z >> 31);
    }
};

// Values

const max_length = 8;

fn unsupported(comptime T: type) noreturn {
    @compileError("leanfran_testing: no random values of the type " ++ @typeName(T));
}

fn isFin(comptime T: type) bool {
    comptime {
        if (@typeInfo(T) != .@"struct" or !@hasDecl(T, "bound")) return false;
        return @TypeOf(T.bound) == u64 and T == lf.Fin(T.bound);
    }
}

fn isString(comptime T: type) bool {
    return T == []const u8;
}

fn intEdges(comptime T: type) []const T {
    comptime {
        @setEvalBranchQuota(20_000);
        const min = std.math.minInt(T);
        const max = std.math.maxInt(T);
        // In the order in which the first inputs of a check use them.
        const all = [_]comptime_int{ 0, 1, -1, 2, -2, 100, 101, 102, min, min + 1, max - 1, max } ++
            [_]comptime_int{ 127, 128, 255, 256, -128, -129, 32767, 32768, 65535, 65536, -32768, -32769 } ++
            [_]comptime_int{ 2147483647, 2147483648, 4294967295, 4294967296, -2147483648, -2147483649 } ++
            [_]comptime_int{ (1 << 53) - 1, 1 << 53, (1 << 53) + 1, (1 << 63) - 1, 1 << 63 };
        var out: []const T = &.{};
        for (all) |n| {
            if (n < min or n > max) continue;
            const known = for (out) |m| {
                if (m == n) break true;
            } else false;
            if (!known) out = out ++ [_]T{n};
        }
        return out;
    }
}

/// Random values of a type. `edges` is the number of its first values, which are the boundary
/// cases; `value` with `edge` returns one of them, and with null a random one. The memory of the
/// values is that of an arena.
pub fn Gen(comptime T: type) type {
    return struct {
        pub const edges: u64 = switch (@typeInfo(T)) {
            .bool => 2,
            .int => intEdges(T).len,
            .float => floats.len,
            .optional => |o| 1 + Gen(o.child).edges,
            .pointer => if (isString(T)) strings.len else 2,
            .@"enum" => |e| if (T == lf.Char) chars.len else e.field_names.len,
            .@"struct" => |s| if (T == lf.Nat)
                nats.len
            else if (T == lf.Int)
                ints.len
            else if (isFin(T))
                @min(3, T.bound)
            else blk: {
                var most: u64 = 1;
                for (s.field_types) |F| most = @max(most, Gen(F).edges);
                break :blk most;
            },
            .@"union" => |u| u.field_types.len,
            .array => |a| Gen(a.child).edges,
            .void => 1,
            else => unsupported(T),
        };

        const floats = [_]T{ 0, -0.0, 1, -1, 0.5, 1.5, 0.1 } ++
            [_]T{ std.math.inf(T), -std.math.inf(T), std.math.nan(T), std.math.floatMax(T) } ++
            [_]T{ -std.math.floatMax(T), std.math.floatMin(T), std.math.floatTrueMin(T) };
        const strings = [_][]const u8{ "", "a", "\u{1F600}", "e\u{301}", "\"\\\n", "\x00" };
        const chars = [_]u21{ 'a', 0, 0x7F, 0x80, 0xD7FF, 0xE000, 0x1F600, 0x10FFFF };
        const nats = intEdges(u64) ++ [_]u64{0};
        const ints = intEdges(i64) ++ [_]i64{ 0, 0 };

        pub fn value(arena: Allocator, r: *Random, edge: ?u64) Allocator.Error!T {
            switch (@typeInfo(T)) {
                .void => return {},
                .bool => return if (edge) |e| e % 2 == 1 else r.next() >> 63 == 1,
                .int => |info| {
                    const cases = comptime intEdges(T);
                    if (edge) |e| return cases[@intCast(e % cases.len)];
                    const bits = r.next();
                    const rest = bits >> 8;
                    const signed = info.signedness == .signed;
                    const near: ?T = switch (bits % 4) {
                        0 => cases[@intCast(rest % cases.len)],
                        1 => std.math.cast(T, @as(i64, @intCast(rest % 33)) - if (signed) 16 else 0),
                        2 => std.math.cast(T, @as(i64, @intCast(rest % 2001)) - if (signed) 1000 else 0),
                        else => null,
                    };
                    if (near) |n| return n;
                    const wide = @as(u128, r.next()) << 64 | r.next();
                    if (info.bits > 128) unsupported(T);
                    return @bitCast(@as(@Int(.unsigned, info.bits), @truncate(wide)));
                },
                .float => |info| {
                    if (edge) |e| return floats[@intCast(e % floats.len)];
                    const bits = r.next();
                    const rest = bits >> 8;
                    return switch (bits % 4) {
                        0 => floats[@intCast(rest % floats.len)],
                        1 => @as(T, @floatFromInt(@as(i64, @intCast(rest % 65)) - 32)) / 4,
                        2 => @as(T, @floatFromInt(@as(i64, @intCast(rest % 2_000_001)) - 1_000_000)) / 1024,
                        else => @bitCast(@as(@Int(.unsigned, info.bits), @truncate(@as(u128, r.next()) << 64 | r.next()))),
                    };
                },
                .optional => |o| {
                    if (edge) |e| return if (e == 0) null else try Gen(o.child).value(arena, r, e - 1);
                    return if (r.below(4) == 0) null else try Gen(o.child).value(arena, r, null);
                },
                .array => |a| {
                    var out: T = undefined;
                    for (&out) |*x| x.* = try Gen(a.child).value(arena, r, edge);
                    return out;
                },
                .pointer => |p| {
                    if (p.size != .slice) unsupported(T);
                    if (comptime isString(T)) {
                        if (edge) |e| return strings[@intCast(e % strings.len)];
                        var out: std.ArrayList(u8) = .empty;
                        for (0..@intCast(r.below(max_length + 1))) |_| {
                            const cp = try Gen(lf.Char).value(arena, r, null);
                            var buf: [4]u8 = undefined;
                            const n = std.unicode.utf8Encode(@backingInt(cp), &buf) catch unreachable;
                            try out.appendSlice(arena, buf[0..n]);
                        }
                        return out.items;
                    }
                    const n = if (edge) |e| e % 2 else r.below(max_length + 1);
                    const out = try arena.alloc(p.child, @intCast(n));
                    for (out) |*x| x.* = try Gen(p.child).value(arena, r, if (edge != null) 0 else null);
                    return out;
                },
                .@"enum" => |e| {
                    if (T == lf.Char) {
                        if (edge) |i| return @fromBackingInt(chars[@intCast(i % chars.len)]);
                        const bits = r.next();
                        const cp: u21 = switch (bits % 4) {
                            0 => chars[@intCast((bits >> 8) % chars.len)],
                            1 => @intCast((bits >> 8) % 0x110000),
                            else => @intCast(0x20 + (bits >> 8) % 0x5F),
                        };
                        return lf.Char.init(cp) catch @fromBackingInt('a');
                    }
                    const i = edge orelse r.next();
                    switch (i % e.field_names.len) {
                        inline 0...e.field_names.len - 1 => |n| return @field(T, e.field_names[n]),
                        else => unreachable,
                    }
                },
                .@"struct" => |s| {
                    if (T == lf.Nat) {
                        if (edge) |e| {
                            if (e % nats.len == nats.len - 1) return .{ .big_limbs = try arena.dupe(Limb, &.{ 0, 1 }) };
                            return .fromU64(nats[@intCast(e % nats.len)]);
                        }
                        if (r.below(8) == 0) return bigNat(arena, r);
                        return .fromU64(try Gen(u64).value(arena, r, null));
                    }
                    if (T == lf.Int) {
                        if (edge) |e| {
                            const i = e % ints.len;
                            if (i >= ints.len - 2) return bigInt(arena, i == ints.len - 1, &.{ 0, 1 });
                            return .fromI64(ints[@intCast(i)]);
                        }
                        if (r.below(8) == 0) {
                            const big = try bigNat(arena, r);
                            return bigInt(arena, r.next() >> 63 == 1, big.big_limbs.?);
                        }
                        return .fromI64(try Gen(i64).value(arena, r, null));
                    }
                    if (comptime isFin(T)) {
                        if (T.bound == 0) unsupported(T);
                        const last = T.bound - 1;
                        const n = if (edge) |e| switch (e % 3) {
                            0 => 0,
                            1 => last,
                            else => @min(1, last),
                        } else r.below(T.bound);
                        return .{ .value = n };
                    }
                    var out: T = undefined;
                    inline for (s.field_names, s.field_types) |name, F| {
                        @field(out, name) = try Gen(F).value(arena, r, edge);
                    }
                    return out;
                },
                .@"union" => |u| {
                    if (u.tag_type == null) unsupported(T);
                    const i = edge orelse r.next();
                    switch (i % u.field_names.len) {
                        inline 0...u.field_names.len - 1 => |n| {
                            const payload = try Gen(u.field_types[n]).value(arena, r, if (edge != null) 0 else null);
                            return @unionInit(T, u.field_names[n], payload);
                        },
                        else => unreachable,
                    }
                },
                else => unsupported(T),
            }
        }
    };
}

fn bigNat(arena: Allocator, r: *Random) Allocator.Error!lf.Nat {
    const limbs = [_]Limb{ r.next(), r.next() | 1 };
    return .{ .big_limbs = try arena.dupe(Limb, &limbs) };
}

fn bigInt(arena: Allocator, negative: bool, limbs: []const Limb) Allocator.Error!lf.Int {
    return lf.Int.fromLimbs(arena, negative, limbs) catch return error.OutOfMemory;
}

/// Simpler values, the simplest first. Each step from a value to one of its candidates gets
/// closer to a value without candidates, so that a search always ends.
pub fn Shrink(comptime T: type) type {
    return struct {
        pub fn candidates(arena: Allocator, value: T) Allocator.Error![]const T {
            var out: std.ArrayList(T) = .empty;
            switch (@typeInfo(T)) {
                .void => {},
                .bool => if (value) try out.append(arena, false),
                .int => {
                    if (value == 0) return &.{};
                    try out.append(arena, 0);
                    const negative = value < 0;
                    const size: u128 = @abs(value);
                    if (negative) {
                        if (std.math.cast(T, size)) |n| try out.append(arena, n);
                    }
                    var steps: Steps = .init(size);
                    while (steps.next()) |n| {
                        // `n` is less than the magnitude of `value`.
                        const x: T = @intCast(n);
                        try out.append(arena, if (negative) 0 -% x else x);
                    }
                },
                .float => {
                    if (value == 0) {
                        if (std.math.signbit(value)) try out.append(arena, 0);
                        return out.items;
                    }
                    try out.append(arena, 0);
                    if (!std.math.isFinite(value)) return out.items;
                    if (value < 0) try out.append(arena, -value);
                    const whole = @trunc(value);
                    if (whole != value) try out.append(arena, whole);
                    const half = @trunc(value / 2);
                    if (half != 0 and @abs(half) < @abs(value)) try out.append(arena, half);
                    if (@abs(whole) > 1) {
                        const less = whole - std.math.sign(whole);
                        if (@abs(less) < @abs(value)) try out.append(arena, less);
                    }
                },
                .optional => |o| if (value) |x| {
                    try out.append(arena, null);
                    for (try Shrink(o.child).candidates(arena, x)) |y| try out.append(arena, y);
                },
                .array => |a| for (value, 0..) |x, i| {
                    for (try Shrink(a.child).candidates(arena, x)) |y| {
                        var copy = value;
                        copy[i] = y;
                        try out.append(arena, copy);
                    }
                },
                .pointer => |p| {
                    if (p.size != .slice) unsupported(T);
                    if (value.len == 0) return &.{};
                    if (comptime isString(T)) {
                        var cps: std.ArrayList(lf.Char) = .empty;
                        const view = std.unicode.Utf8View.init(value) catch {
                            try out.append(arena, "");
                            return out.items;
                        };
                        var it = view.iterator();
                        while (it.nextCodepoint()) |cp| try cps.append(arena, @fromBackingInt(cp));
                        for (try Shrink([]const lf.Char).candidates(arena, cps.items)) |shorter| {
                            var text: std.ArrayList(u8) = .empty;
                            for (shorter) |c| {
                                var buf: [4]u8 = undefined;
                                const n = std.unicode.utf8Encode(@backingInt(c), &buf) catch unreachable;
                                try text.appendSlice(arena, buf[0..n]);
                            }
                            try out.append(arena, text.items);
                        }
                        return out.items;
                    }
                    const C = p.child;
                    try out.append(arena, &.{});
                    if (value.len > 2) {
                        try out.append(arena, value[0 .. value.len / 2]);
                        try out.append(arena, value[value.len / 2 ..]);
                    }
                    if (value.len > 1) for (0..value.len) |i| {
                        try out.append(arena, try std.mem.concat(arena, C, &.{ value[0..i], value[i + 1 ..] }));
                    };
                    for (value, 0..) |x, i| {
                        for (try Shrink(C).candidates(arena, x)) |y| {
                            const copy = try arena.dupe(C, value);
                            copy[i] = y;
                            try out.append(arena, copy);
                        }
                    }
                },
                .@"enum" => |e| {
                    if (T == lf.Char) {
                        const cp = @backingInt(value);
                        if (cp == 'a') return &.{};
                        try out.append(arena, @fromBackingInt('a'));
                        if (cp < 'a') return out.items;
                        for (try Shrink(u21).candidates(arena, cp)) |n| {
                            const c = lf.Char.init(n) catch continue;
                            if (n > 'a') try out.append(arena, c);
                        }
                        return out.items;
                    }
                    inline for (e.field_names) |name| {
                        if (value == @field(T, name)) break;
                        try out.append(arena, @field(T, name));
                    }
                },
                .@"struct" => |s| {
                    if (T == lf.Nat) {
                        const limbs = value.big_limbs orelse {
                            for (try Shrink(u64).candidates(arena, value.small)) |n| try out.append(arena, .fromU64(n));
                            return out.items;
                        };
                        try out.append(arena, .{});
                        try out.append(arena, .fromU64(std.math.maxInt(u64)));
                        for (try smallerLimbs(arena, limbs)) |x| {
                            try out.append(arena, lf.Nat.fromLimbs(arena, x) catch return error.OutOfMemory);
                        }
                        return out.items;
                    }
                    if (T == lf.Int) {
                        const limbs = value.big_limbs orelse {
                            for (try Shrink(i64).candidates(arena, value.small)) |n| try out.append(arena, .fromI64(n));
                            return out.items;
                        };
                        try out.append(arena, .{});
                        if (value.negative) try out.append(arena, try bigInt(arena, false, limbs));
                        try out.append(arena, .fromI64(if (value.negative) std.math.minInt(i64) else std.math.maxInt(i64)));
                        for (try smallerLimbs(arena, limbs)) |x| try out.append(arena, try bigInt(arena, value.negative, x));
                        return out.items;
                    }
                    if (comptime isFin(T)) {
                        for (try Shrink(u64).candidates(arena, value.value)) |n| try out.append(arena, .{ .value = n });
                        return out.items;
                    }
                    inline for (s.field_names, s.field_types) |name, F| {
                        for (try Shrink(F).candidates(arena, @field(value, name))) |x| {
                            var copy = value;
                            @field(copy, name) = x;
                            try out.append(arena, copy);
                        }
                    }
                },
                .@"union" => |u| switch (value) {
                    inline else => |x, tag| {
                        if (u.tag_type == null) unsupported(T);
                        inline for (u.field_names, u.field_types) |name, F| {
                            if (comptime std.mem.eql(u8, name, @tagName(tag))) break;
                            if (F == void) try out.append(arena, @unionInit(T, name, {}));
                        }
                        for (try Shrink(@TypeOf(x)).candidates(arena, x)) |y| {
                            try out.append(arena, @unionInit(T, @tagName(tag), y));
                        }
                    },
                },
                else => unsupported(T),
            }
            return out.items;
        }
    };
}

/// The limbs without the highest one, and with one limb that is smaller. The highest limb is
/// not 0.
fn smallerLimbs(arena: Allocator, limbs: []const Limb) Allocator.Error![]const []const Limb {
    var out: std.ArrayList([]const Limb) = .empty;
    if (limbs.len > 2) try out.append(arena, limbs[0 .. limbs.len - 1]);
    var i = limbs.len;
    while (i > 0) {
        i -= 1;
        for (try Shrink(Limb).candidates(arena, limbs[i])) |n| {
            const copy = try arena.dupe(Limb, limbs);
            copy[i] = n;
            try out.append(arena, copy);
        }
    }
    return out.items;
}

/// The numbers below `size`: a binary search towards 0, then `size - 7` to `size - 1`. The
/// neighbours of a large step find a number for which a condition such as `x % 4 == 0` holds.
const Steps = struct {
    size: u128,
    step: u128,
    near: u8 = 0,

    fn init(size: u128) Steps {
        const half = size / 2;
        return .{ .size = size, .step = if (half < 8) @min(half, 7) else half };
    }

    fn next(s: *Steps) ?u128 {
        if (s.step == 0) return null;
        const n = s.size - s.step + s.near;
        if (s.step >= 8) {
            s.near += 1;
            if (s.near == 4) {
                s.near = 0;
                s.step /= 2;
                if (s.step < 8) s.step = 7;
            }
        } else s.step -= 1;
        return n;
    }
};

/// `T` with constant slices. A function may return `[]u8` where its spec has `[]const u8`.
fn Constant(comptime T: type) type {
    return switch (@typeInfo(T)) {
        .optional => |o| ?Constant(o.child),
        .pointer => |p| if (p.size == .slice and p.sentinel() == null) []const Constant(p.child) else T,
        else => T,
    };
}

/// Whether a value of the type `A` is one of the type `B`. An integer of another width is not.
fn sameType(comptime A: type, comptime B: type) bool {
    return Constant(A) == Constant(B);
}

/// Equality of two values. A NaN equals a NaN, and 0 and -0 differ. Values of different types are
/// not equal.
fn same(a: anytype, b: anytype) bool {
    const A = @TypeOf(a);
    const B = @TypeOf(b);
    if (comptime !sameType(A, B)) return false;
    if (A == lf.Nat or A == lf.Int) return a.eql(b);
    switch (@typeInfo(A)) {
        .void => return true,
        .bool, .int => return a == b,
        .float => {
            if (std.math.isNan(a) and std.math.isNan(b)) return true;
            return a == b and std.math.signbit(a) == std.math.signbit(b);
        },
        .@"enum" => return a == b,
        .optional => {
            const x = a orelse return b == null;
            return same(x, b orelse return false);
        },
        .array => {
            for (a, b) |x, y| {
                if (!same(x, y)) return false;
            }
            return true;
        },
        .pointer => |p| {
            if (p.size == .one) return same(a.*, b.*);
            if (a.len != b.len) return false;
            for (a, b) |x, y| {
                if (!same(x, y)) return false;
            }
            return true;
        },
        .@"struct" => |s| {
            inline for (s.field_names) |name| {
                if (!same(@field(a, name), @field(b, name))) return false;
            }
            return true;
        },
        .@"union" => switch (a) {
            inline else => |x, tag| {
                if (!std.mem.eql(u8, @tagName(tag), @tagName(b))) return false;
                return same(x, @field(b, @tagName(tag)));
            },
        },
        else => @compileError("leanfran_testing: no equality of the type " ++ @typeName(A)),
    }
}

/// Writes a value on one line.
fn show(w: *Writer, value: anytype) Writer.Error!void {
    const T = @TypeOf(value);
    if (T == lf.Nat or T == lf.Int) {
        var buf: [1]Limb = undefined;
        var scratch: std.heap.ArenaAllocator = .init(std.heap.page_allocator);
        defer scratch.deinit();
        const digits = value.toConst(&buf).toStringAlloc(scratch.allocator(), 10, .lower) catch return error.WriteFailed;
        return w.writeAll(digits);
    }
    if (T == lf.Char) return w.print("U+{X:0>4}", .{@backingInt(value)});
    switch (@typeInfo(T)) {
        .void => try w.writeAll("{}"),
        .bool => try w.writeAll(if (value) "true" else "false"),
        .int, .float => try w.print("{d}", .{value}),
        .@"enum" => try w.print(".{s}", .{@tagName(value)}),
        .optional => if (value) |x| try show(w, x) else try w.writeAll("null"),
        .pointer => |p| {
            if (p.size == .one) return show(w, value.*);
            if (p.child == u8 and std.unicode.utf8ValidateSlice(value)) {
                return showString(w, value);
            }
            try showItems(w, value);
        },
        .array => try showItems(w, &value),
        .@"struct" => |s| {
            if (comptime isFin(T)) return w.print("{d}", .{value.value});
            try w.writeAll(".{");
            inline for (s.field_names, 0..) |name, i| {
                try w.writeAll(if (i == 0) " " else ", ");
                if (!s.is_tuple) try w.print(".{s} = ", .{name});
                try show(w, @field(value, name));
            }
            try w.writeAll(if (s.field_names.len == 0) "}" else " }");
        },
        .@"union" => switch (value) {
            inline else => |x, tag| {
                try w.print(".{{ .{s} = ", .{@tagName(tag)});
                try show(w, x);
                try w.writeAll(" }");
            },
        },
        else => @compileError("leanfran_testing: no text of the type " ++ @typeName(T)),
    }
}

fn showItems(w: *Writer, items: anytype) Writer.Error!void {
    try w.writeAll("{");
    for (items, 0..) |x, i| {
        try w.writeAll(if (i == 0) " " else ", ");
        try show(w, x);
    }
    try w.writeAll(if (items.len == 0) "}" else " }");
}

fn showString(w: *Writer, text: []const u8) Writer.Error!void {
    try w.writeByte('"');
    for (text) |c| switch (c) {
        '"' => try w.writeAll("\\\""),
        '\\' => try w.writeAll("\\\\"),
        '\n' => try w.writeAll("\\n"),
        '\r' => try w.writeAll("\\r"),
        '\t' => try w.writeAll("\\t"),
        0...8, 11, 12, 14...31, 127 => try w.print("\\x{x:0>2}", .{c}),
        else => try w.writeByte(c),
    };
    try w.writeByte('"');
}

// Processes

/// The calls that work after `fork`, with libc or without it.
const sys = struct {
    const libc = builtin.link_libc or native_os == .macos;
    const linux = std.os.linux;
    const Pid = std.posix.pid_t;
    const Fd = std.posix.fd_t;

    fn fork() ?Pid {
        if (libc) {
            const pid = std.c.fork();
            return if (pid < 0) null else pid;
        }
        const rc = linux.fork();
        return if (linux.errno(rc) == .SUCCESS) @intCast(rc) else null;
    }

    fn pipe() ?[2]Fd {
        var fds: [2]Fd = undefined;
        if (libc) {
            if (std.c.pipe(&fds) != 0) return null;
            for (fds) |fd| {
                if (std.c.fcntl(fd, std.posix.F.SETFD, @as(c_int, std.posix.FD_CLOEXEC)) == -1) {
                    for (fds) |x| close(x);
                    return null;
                }
            }
            return fds;
        }
        return if (linux.errno(linux.pipe2(&fds, .{ .CLOEXEC = true })) == .SUCCESS) fds else null;
    }

    fn close(fd: Fd) void {
        _ = if (libc) std.c.close(fd) else linux.close(fd);
    }

    fn dup2(from: Fd, to: Fd) void {
        _ = if (libc) std.c.dup2(from, to) else linux.dup2(from, to);
    }

    fn exit(code: u8) noreturn {
        if (libc) std.c._exit(code) else linux.exit_group(code);
    }

    fn kill(pid: Pid) void {
        _ = if (libc) std.c.kill(pid, .KILL) else linux.kill(pid, .KILL);
    }

    fn writeAll(fd: Fd, bytes: []const u8) void {
        var rest = bytes;
        while (rest.len > 0) {
            if (libc) {
                const n = std.c.write(fd, rest.ptr, rest.len);
                if (n < 0 and std.c.errno(n) == .INTR) continue;
                if (n <= 0) return;
                rest = rest[@intCast(n)..];
            } else {
                const n = linux.write(fd, rest.ptr, rest.len);
                switch (linux.errno(n)) {
                    .SUCCESS => if (n == 0) return,
                    .INTR => continue,
                    else => return,
                }
                rest = rest[n..];
            }
        }
    }

    /// The number of bytes, 0 at the end or after an error.
    fn read(fd: Fd, buf: []u8) usize {
        while (true) {
            if (libc) {
                const n = std.c.read(fd, buf.ptr, buf.len);
                if (n >= 0) return @intCast(n);
                if (std.c.errno(n) != .INTR) return 0;
            } else {
                const n = linux.read(fd, buf.ptr, buf.len);
                switch (linux.errno(n)) {
                    .SUCCESS => return n,
                    .INTR => {},
                    else => return 0,
                }
            }
        }
    }

    /// The status of the process after its end, or null when `block` is false and it still runs.
    fn waitWith(pid: Pid, block: bool) ?u32 {
        while (true) {
            if (libc) {
                var status: c_int = 0;
                const rc = std.c.waitpid(pid, &status, if (block) 0 else std.c.W.NOHANG);
                if (rc == pid) return @bitCast(status);
                if (rc == 0) return null;
                if (std.c.errno(rc) != .INTR) return 0;
            } else {
                var status: i32 = 0;
                const rc = linux.wait4(pid, &status, if (block) 0 else linux.W.NOHANG, null);
                switch (linux.errno(rc)) {
                    .SUCCESS => return if (rc == 0) null else @bitCast(status),
                    .INTR => {},
                    else => return 0,
                }
            }
        }
    }

    fn wait(pid: Pid) u32 {
        return waitWith(pid, true) orelse 0;
    }

    /// `wait` that gives up at `deadline`.
    fn waitUntil(pid: Pid, deadline: i64) ?u32 {
        // Without a file, `poll` only waits.
        var none = [_]std.posix.pollfd{.{ .fd = -1, .events = 0, .revents = 0 }};
        var tries: usize = 0;
        while (true) : (tries += 1) {
            if (waitWith(pid, false)) |status| return status;
            if (now() >= deadline) return null;
            // Most processes end at once.
            if (tries < 100) std.Thread.yield() catch {} else _ = std.posix.poll(&none, 1) catch 0;
        }
    }

    /// The milliseconds of a clock that never goes back.
    fn now() i64 {
        var ts: std.posix.timespec = undefined;
        _ = if (libc) std.c.clock_gettime(.MONOTONIC, &ts) else linux.clock_gettime(.MONOTONIC, &ts);
        return @as(i64, ts.sec) * 1000 + @divTrunc(@as(i64, ts.nsec), 1_000_000);
    }
};

const Reason = enum(u8) { mismatch, spec_failed, does_not_hold, host_failed, leaked };

/// How the step of a failure ended. The report does not show it, but the search for a smaller
/// input keeps it: another value is no smaller example of a panic.
const End = enum(u8) { value, @"error", crash, timeout };

/// What a failure is about.
const Subject = enum(u8) { requires, refines, model, ensure };

/// A message of the child. `step` comes before a call and tells what it means when the process
/// ends in it; the others are the result of the process.
const Kind = enum(u8) { step, passed, discarded, exhausted, failed };

const Record = extern struct {
    kind: Kind,
    reason: Reason = .mismatch,
    subject: Subject = .model,
    end: End = .value,
    /// The postcondition of `Subject.ensure`.
    ensure: u32 = 0,
    /// The number of inputs that passed before.
    run: u32 = 0,
    len: u32 = 0,
    attempt: u64 = 0,
};

const Outcome = struct {
    record: Record,
    /// The last line of the report. A result without a record of the child has the reason only.
    detail: []const u8,
    started: bool = true,

    fn timedOut(o: Outcome) bool {
        return o.record.end == .timeout;
    }

    fn sameFailure(a: Outcome, b: Outcome) bool {
        return b.started and b.record.kind == .failed and a.record.reason == b.record.reason and
            a.record.end == b.record.end and a.record.subject == b.record.subject and a.record.ensure == b.record.ensure;
    }
};

/// Finds the message of a Zig panic in the standard error output of a child.
const PanicScan = struct {
    line: [1024]u8 = undefined,
    len: usize = 0,
    found: bool = false,

    fn add(s: *PanicScan, bytes: []const u8) void {
        for (bytes) |c| {
            if (s.found) return;
            if (c != '\n') {
                if (s.len < s.line.len) {
                    s.line[s.len] = c;
                    s.len += 1;
                }
                continue;
            }
            s.end();
        }
    }

    fn end(s: *PanicScan) void {
        if (s.found) return;
        const text = s.line[0..s.len];
        s.len = 0;
        // `thread <id> panic: <message>`, and `<signal> at address 0x<address>`. The number of
        // the thread and the address change from run to run.
        const message = blk: {
            if (std.mem.startsWith(u8, text, "panic: ")) break :blk text["panic: ".len..];
            if (std.mem.startsWith(u8, text, "thread ")) {
                const at = std.mem.find(u8, text, " panic: ") orelse return;
                break :blk text[at + " panic: ".len ..];
            }
            for ([_][]const u8{ "Segmentation fault", "Illegal instruction", "Bus error", "Arithmetic exception" }) |name| {
                if (std.mem.startsWith(u8, text, name)) break :blk text[0..name.len];
            }
            return;
        };
        if (message.len == 0) return;
        std.mem.copyForwards(u8, &s.line, message);
        s.len = message.len;
        s.found = true;
    }
};

/// The end of a forked process: runs `child.run(reporter)` in it and returns its last record.
fn isolate(arena: Allocator, timeout_ms: u31, child: anytype) (Allocator.Error || error{ForkFailed})!Outcome {
    const records = sys.pipe() orelse return error.ForkFailed;
    const output = sys.pipe() orelse {
        for (records) |fd| sys.close(fd);
        return error.ForkFailed;
    };
    const pid = sys.fork() orelse {
        for (records ++ output) |fd| sys.close(fd);
        return error.ForkFailed;
    };
    if (pid == 0) {
        // Another thread of the parent may have held a lock.
        lf.rt.heap.resetLocksAfterFork();
        lf.rt.io.resetLocksAfterFork();
        sys.close(records[0]);
        sys.close(output[0]);
        // The standard output of a test runner is its connection to the build system.
        sys.dup2(output[1], 1);
        sys.dup2(output[1], 2);
        if (output[1] > 2) sys.close(output[1]);
        child.run(.{ .fd = records[1] });
        sys.exit(0);
    }
    sys.close(records[1]);
    sys.close(output[1]);
    var reaped = false;
    defer {
        sys.close(records[0]);
        sys.close(output[0]);
        if (!reaped) {
            sys.kill(pid);
            _ = sys.wait(pid);
        }
    }

    var bytes: std.ArrayList(u8) = .empty;
    var last: ?Outcome = null;
    var scan: PanicScan = .{};
    var killed = false;
    var timed_out = false;
    var buf: [4096]u8 = undefined;
    var fds = [_]std.posix.pollfd{
        .{ .fd = records[0], .events = std.posix.POLL.IN, .revents = 0 },
        .{ .fd = output[0], .events = std.posix.POLL.IN, .revents = 0 },
    };
    // Only the records move the deadline. A function that prints without end is stopped too.
    var deadline = sys.now() + timeout_ms;
    while (fds[0].fd >= 0 or fds[1].fd >= 0) {
        const left = deadline - sys.now();
        const ready = if (left > 0) std.posix.poll(&fds, @intCast(left)) catch 0 else 0;
        if (ready == 0) {
            if (left > 0 and sys.now() < deadline) continue;
            timed_out = !killed;
            break;
        }
        for (&fds, 0..) |*p, i| {
            if (p.fd < 0 or p.revents == 0) continue;
            const n = sys.read(p.fd, &buf);
            if (n == 0) {
                p.fd = -1;
                continue;
            }
            if (i == 1) {
                scan.add(buf[0..n]);
                // The stack trace after the message is slow and not used.
                if (scan.found and !killed) {
                    killed = true;
                    sys.kill(pid);
                }
                continue;
            }
            deadline = sys.now() + timeout_ms;
            try bytes.appendSlice(arena, buf[0..n]);
            var at: usize = 0;
            while (bytes.items.len - at >= @sizeOf(Record)) {
                const record = std.mem.bytesToValue(Record, bytes.items[at..][0..@sizeOf(Record)]);
                const start = at + @sizeOf(Record);
                if (bytes.items.len - start < record.len) break;
                last = .{ .record = record, .detail = try arena.dupe(u8, bytes.items[start..][0..record.len]) };
                at = start + record.len;
            }
            std.mem.copyForwards(u8, bytes.items, bytes.items[at..]);
            bytes.shrinkRetainingCapacity(bytes.items.len - at);
        }
    }
    // The process may still run after it closed the pipes.
    const ended = if (timed_out) null else sys.waitUntil(pid, deadline);
    const status = ended orelse blk: {
        timed_out = !killed;
        sys.kill(pid);
        break :blk sys.wait(pid);
    };
    reaped = true;
    if (last) |x| {
        if (x.record.kind != .step) return x;
    }
    scan.end();
    const signal = status & 0x7F;
    const reason = if (timed_out)
        try std.fmt.allocPrint(arena, "no answer in {d} ms", .{timeout_ms})
    else if (scan.found)
        try arena.dupe(u8, scan.line[0..scan.len])
    else if (signal != 0)
        try std.fmt.allocPrint(arena, "trap (signal {d})", .{signal})
    else
        try std.fmt.allocPrint(arena, "exit with status {d}", .{status >> 8 & 0xFF});
    var out = last orelse return .{
        .record = .{ .kind = .failed, .reason = .host_failed },
        .detail = reason,
        .started = false,
    };
    out.record.kind = .failed;
    out.record.end = if (timed_out) .timeout else .crash;
    out.detail = try std.mem.concat(arena, u8, &.{ out.detail, reason });
    return out;
}

/// The child's side of the pipe.
const Reporter = struct {
    fd: sys.Fd,
    run: u32 = 0,
    attempt: u64 = 0,

    fn send(r: Reporter, record: Record, text: []const u8) void {
        var full = record;
        full.run = r.run;
        full.attempt = r.attempt;
        full.len = @intCast(text.len);
        sys.writeAll(r.fd, std.mem.asBytes(&full));
        sys.writeAll(r.fd, text);
    }
};

// Contracts

/// A postcondition: `func` is a generated function of the arguments and the result, `label` the
/// word of the directive and `name` the Lean name.
pub fn Ensure(comptime ensure_label: []const u8, comptime lean_name: []const u8, comptime function: anytype) type {
    return struct {
        pub const label = ensure_label;
        pub const name = lean_name;
        pub const func = function;
    };
}

/// The generated tests have it in the place of a function when the Lean block `block` has no
/// definition `name`. The check of the function fails.
pub const MissingSpec = struct { block: []const u8, name: []const u8 };

/// Why `spec` cannot run with the arguments `args` after its `lf.Call`, or null.
fn specProblem(comptime spec: anytype, comptime args: []const type, comptime condition: bool) ?[]const u8 {
    comptime {
        const S = @TypeOf(spec);
        if (S == MissingSpec) return "the Lean block " ++ spec.block ++ " has no definition " ++ spec.name;
        if (@typeInfo(S) != .@"fn") return "the spec is not a function";
        const info = @typeInfo(S).@"fn";
        const params = info.param_types;
        if (params.len == 0 or params[0] != lf.Call) return "the spec does not take a leanfran.Call first";
        if (params.len - 1 != args.len) {
            return std.fmt.comptimePrint("the spec takes {d} arguments, but gets {d}", .{ params.len - 1, args.len });
        }
        for (params[1..], args, 1..) |P, A, i| {
            const T = P orelse return "the spec has generic parameters";
            if (!sameType(A, T)) return std.fmt.comptimePrint(
                "argument {d} has type {s}, the spec expects {s}",
                .{ i, @typeName(A), @typeName(T) },
            );
        }
        const R = info.return_type orelse return "the spec has a generic result";
        const fits = switch (@typeInfo(R)) {
            .error_union => |u| u.error_set == lf.Error,
            else => true,
        };
        if (!fits or (condition and Payload(R) != bool)) {
            return "the spec returns " ++ @typeName(R) ++ (if (condition) " instead of a condition" else "");
        }
        return null;
    }
}

/// The types of the parameters of `host` without a first `std.mem.Allocator`.
fn hostTypes(comptime host: anytype) []const type {
    comptime {
        const info = @typeInfo(@TypeOf(host)).@"fn";
        var out: []const type = &.{};
        for (info.param_types, 0..) |P, i| {
            const T = P orelse @compileError("leanfran_testing: a function with a contract has no generic parameters");
            if (i == 0 and T == Allocator) continue;
            out = out ++ [_]type{T};
        }
        return out;
    }
}

fn takesAllocator(comptime host: anytype) bool {
    comptime {
        const types = @typeInfo(@TypeOf(host)).@"fn".param_types;
        return types.len > 0 and types[0] == Allocator;
    }
}

fn Payload(comptime T: type) type {
    return switch (@typeInfo(T)) {
        .error_union => |u| u.payload,
        else => T,
    };
}

/// The check of one function.
///
/// - `id`: the name in the report.
/// - `params`: the names of the parameters.
/// - `host`: the Zig function. A first `std.mem.Allocator` parameter gets the allocator of the
///   leak check, and the caller then owns the result.
/// - `contract`: any of `.requires = f`, `.refines = f` and `.ensures = .{ Ensure(..), .. }` with
///   functions `fn (lf.Call, args..) lf.Error!T`.
fn Model(
    comptime id: []const u8,
    comptime params: []const []const u8,
    comptime host: anytype,
    comptime contract: anytype,
) type {
    comptime {
        for (@typeInfo(@TypeOf(contract)).@"struct".field_names) |name| {
            const known = for ([_][]const u8{ "requires", "refines", "ensures" }) |x| {
                if (std.mem.eql(u8, name, x)) break true;
            } else false;
            if (!known) @compileError("leanfran_testing: unknown part " ++ name ++ " of the contract of " ++ id);
        }
        if (hostTypes(host).len != params.len) @compileError("leanfran_testing: wrong number of parameter names of " ++ id);
    }
    return struct {
        const Inputs = @Tuple(hostTypes(host));
        const has_requires = @hasField(@TypeOf(contract), "requires");
        const has_refines = @hasField(@TypeOf(contract), "refines");
        const ensures = if (@hasField(@TypeOf(contract), "ensures")) contract.ensures else .{};
        const edges = blk: {
            var most: u64 = 0;
            for (hostTypes(host)) |T| most = @max(most, Gen(T).edges);
            break :blk most;
        };

        const Result = Payload(@typeInfo(@TypeOf(host)).@"fn".return_type.?);

        const Problem = struct { record: Record, text: []const u8 };

        /// The first part of the contract that cannot run with the function.
        const problem: ?Problem = blk: {
            const args = hostTypes(host);
            var record: Record = .{ .kind = .failed, .reason = .spec_failed, .subject = .requires };
            if (has_requires) {
                if (specProblem(contract.requires, args, true)) |text| break :blk .{ .record = record, .text = text };
            }
            record.subject = .refines;
            if (has_refines) {
                if (specProblem(contract.refines, args, false)) |text| break :blk .{ .record = record, .text = text };
            }
            record.subject = .ensure;
            for (0..ensures.len) |i| {
                record.ensure = i;
                if (specProblem(ensures[i].func, args ++ [_]type{Result}, true)) |text| {
                    break :blk .{ .record = record, .text = text };
                }
            }
            if (!has_refines and ensures.len == 0) {
                break :blk .{
                    .record = .{ .kind = .failed, .reason = .spec_failed, .subject = .model },
                    .text = "the contract has neither refines nor ensures",
                };
            }
            break :blk null;
        };

        /// The first inputs are boundary cases, starting with the first case of each parameter.
        /// Later parameters go through their cases in larger steps, for other combinations.
        fn sample(arena: Allocator, seed: u64, attempt: u64) Allocator.Error!Inputs {
            var r: Random = .init(seed, id, attempt);
            var out: Inputs = undefined;
            inline for (0..params.len) |i| {
                const G = Gen(@TypeOf(out[i]));
                out[i] = try G.value(arena, &r, if (attempt < edges) attempt * comptime stride(i, G.edges) % G.edges else null);
            }
            return out;
        }

        fn label(record: Record) []const u8 {
            switch (record.subject) {
                .requires => return "requires",
                .refines => return "refines",
                .model => return if (ensures.len > 0 and record.reason != .leaked) ensures[0].label else "model",
                .ensure => {
                    inline for (ensures, 0..) |e, i| {
                        if (record.ensure == i) return e.label;
                    }
                    unreachable;
                },
            }
        }

        fn write(w: *Writer, seed: u64, outcome: Outcome, inputs: Inputs) Writer.Error!void {
            const record = outcome.record;
            try w.print("{s} [{s}]: ", .{ id, label(record) });
            switch (record.reason) {
                .mismatch => try w.writeAll("mismatch"),
                .spec_failed => try w.writeAll("the spec failed"),
                .host_failed => try w.writeAll("host failed"),
                .leaked => try w.writeAll("memory leaked"),
                .does_not_hold => inline for (ensures, 0..) |e, i| {
                    if (record.ensure == i) try w.writeAll(e.name ++ " does not hold");
                },
            }
            try w.print(" (seed {d}, run {d})\n  input: ", .{ seed, record.run });
            inline for (params, 0..) |name, i| {
                if (i > 0) try w.writeAll(", ");
                try w.writeAll(name ++ "=");
                try show(w, inputs[i]);
            }
            try w.print("\n  {s}\n", .{outcome.detail});
        }

        /// Runs in the child: checks one input and returns the record of its result.
        fn trial(arena: Allocator, reporter: Reporter, inputs: Inputs) error{ OutOfMemory, WriteFailed }!struct { Record, []const u8 } {
            var safe: std.heap.SafeAllocator = .init(std.heap.page_allocator, .{});
            const gpa = safe.allocator();
            var diag: lf.Diagnostics = .{};
            const cx: lf.Call = .{ .gpa = gpa, .diag = &diag, .on_panic = .fail };

            inline for (0..params.len) |i| {
                if (comptime hasDescriptor(@TypeOf(inputs[i]))) {
                    const step: Record = .{ .kind = .step, .reason = .spec_failed };
                    reporter.send(step, "error: ");
                    validateParts(cx, inputs[i]) catch |err| switch (err) {
                        // The value breaks an invariant of its Lean type.
                        error.Invalid => {
                            _ = safe.deinitLog(false);
                            return .{ .{ .kind = .discarded }, "" };
                        },
                        error.OutOfMemory => return error.OutOfMemory,
                        else => return .{ failed(step, .@"error"), try specError(arena, err, &diag) },
                    };
                }
            }
            if (has_requires) {
                const step: Record = .{ .kind = .step, .reason = .spec_failed, .subject = .requires };
                reporter.send(step, "error: ");
                const holds = @as(lf.Error!bool, @call(.auto, contract.requires, .{cx} ++ inputs)) catch |err|
                    return .{ failed(step, .@"error"), try specError(arena, err, &diag) };
                if (!holds) {
                    _ = safe.deinitLog(false);
                    return .{ .{ .kind = .discarded }, "" };
                }
            }

            const Expected = if (has_refines) Payload(@TypeOf(@call(.auto, contract.refines, .{cx} ++ inputs))) else void;
            var prefix: []const u8 = "got: ";
            const expected: Expected = if (has_refines) blk: {
                const step: Record = .{ .kind = .step, .reason = .spec_failed, .subject = .refines };
                reporter.send(step, "error: ");
                diag.clear();
                const x = @as(lf.Error!Expected, @call(.auto, contract.refines, .{cx} ++ inputs)) catch |err|
                    return .{ failed(step, .@"error"), try specError(arena, err, &diag) };
                prefix = try std.fmt.allocPrint(arena, "expected: {s}, got: ", .{try render(arena, x)});
                break :blk x;
            } else {};

            const step: Record = if (has_refines)
                .{ .kind = .step, .reason = .mismatch, .subject = .refines }
            else
                .{ .kind = .step, .reason = .host_failed };
            const crash = try std.mem.concat(arena, u8, &.{ prefix, "failed: " });
            reporter.send(step, crash);
            const returned = @call(.auto, host, if (comptime takesAllocator(host)) .{gpa} ++ inputs else inputs);
            const actual = if (@typeInfo(@TypeOf(returned)) == .error_union)
                returned catch |err| return .{
                    failed(step, .@"error"),
                    try std.fmt.allocPrint(arena, "{s}error.{s}", .{ crash, @errorName(err) }),
                }
            else
                returned;
            if (has_refines and !same(expected, actual)) {
                const types = if (comptime sameType(Expected, @TypeOf(actual)))
                    ""
                else
                    " of type " ++ @typeName(@TypeOf(actual)) ++ ", the spec returns " ++ @typeName(Expected);
                return .{ failed(step, .value), try std.mem.concat(arena, u8, &.{ prefix, try render(arena, actual), types }) };
            }

            inline for (ensures, 0..) |e, i| {
                const before: Record = .{ .kind = .step, .reason = .spec_failed, .subject = .ensure, .ensure = i };
                reporter.send(before, "error: ");
                diag.clear();
                const holds = @as(lf.Error!bool, @call(.auto, e.func, .{cx} ++ inputs ++ .{actual})) catch |err|
                    return .{ failed(before, .@"error"), try specError(arena, err, &diag) };
                if (!holds) {
                    var record = failed(before, .value);
                    record.reason = .does_not_hold;
                    return .{ record, try std.mem.concat(arena, u8, &.{ "got: ", try render(arena, actual) }) };
                }
            }

            if (has_refines) lf.free(gpa, expected);
            if (comptime takesAllocator(host)) lf.free(gpa, actual);
            const leaks = safe.deinitLog(false);
            if (leaks > 0) return .{
                .{ .kind = .failed, .reason = .leaked },
                try std.fmt.allocPrint(arena, "got: {d} allocations that are not freed", .{leaks}),
            };
            return .{ .{ .kind = .passed }, "" };
        }

        fn failed(step: Record, end: End) Record {
            var out = step;
            out.kind = .failed;
            out.end = end;
            return out;
        }

        /// The child that checks inputs until one fails.
        const Search = struct {
            config: Config,

            fn run(s: Search, reporter: Reporter) void {
                var r = reporter;
                var arena: std.heap.ArenaAllocator = .init(std.heap.page_allocator);
                const most = @as(u64, s.config.runs) * s.config.max_discards_factor;
                var discards: u64 = 0;
                while (r.run < s.config.runs) : (r.attempt += 1) {
                    _ = arena.reset(.retain_capacity);
                    const inputs = sample(arena.allocator(), s.config.seed, r.attempt) catch return;
                    const record, const detail = trial(arena.allocator(), r, inputs) catch return;
                    switch (record.kind) {
                        .passed => r.run += 1,
                        .discarded => {
                            discards += 1;
                            if (discards > most) return r.send(.{ .kind = .exhausted }, "");
                        },
                        else => return r.send(record, detail),
                    }
                }
                r.send(.{ .kind = .passed }, "");
            }
        };

        /// The child that checks one candidate for a simpler input.
        const Candidate = struct {
            inputs: Inputs,

            fn run(c: Candidate, reporter: Reporter) void {
                var arena: std.heap.ArenaAllocator = .init(std.heap.page_allocator);
                const record, const detail = trial(arena.allocator(), reporter, c.inputs) catch return;
                reporter.send(record, detail);
            }
        };

        /// Replaces the input by the first candidate with the same failure until none is left.
        fn shrink(arena: Allocator, config: Config, outcome: *Outcome, inputs: *Inputs) !void {
            const first_run = outcome.record.run;
            var calls: usize = 0;
            var timeouts: usize = @intFromBool(outcome.timedOut());
            var scratch: std.heap.ArenaAllocator = .init(std.heap.page_allocator);
            defer scratch.deinit();
            var changed = true;
            while (changed) {
                changed = false;
                inline for (0..params.len) |i| {
                    search: while (true) {
                        for (try Shrink(@TypeOf(inputs[i])).candidates(arena, inputs[i])) |x| {
                            if (calls == max_shrink_calls or timeouts == max_timeouts) return;
                            calls += 1;
                            _ = scratch.reset(.retain_capacity);
                            var candidate = inputs.*;
                            candidate[i] = x;
                            const next = try isolate(scratch.allocator(), config.timeout_ms, Candidate{ .inputs = candidate });
                            timeouts += @intFromBool(next.timedOut());
                            if (!outcome.sameFailure(next)) continue;
                            outcome.* = next;
                            outcome.record.run = first_run;
                            outcome.detail = try arena.dupe(u8, next.detail);
                            inputs.* = candidate;
                            changed = true;
                            continue :search;
                        }
                        break;
                    }
                }
            }
        }

        /// Whether the function keeps its contract. Writes the smallest counterexample otherwise.
        fn check(gpa: Allocator, config: Config, w: *Writer) (Allocator.Error || Writer.Error || error{ForkFailed})!bool {
            // Nothing else is compiled then, because a call with other types would not compile.
            if (problem) |p| {
                try w.print("{s} [{s}]: the spec failed (seed {d}, run 0)\n  error: {s}\n", .{ id, label(p.record), config.seed, p.text });
                return false;
            } else return checkInputs(gpa, config, w);
        }

        fn checkInputs(gpa: Allocator, config: Config, w: *Writer) (Allocator.Error || Writer.Error || error{ForkFailed})!bool {
            if (config.runs == 0) {
                try w.print("{s} [model]: runs must be positive\n", .{id});
                return false;
            }
            var arena_state: std.heap.ArenaAllocator = .init(gpa);
            defer arena_state.deinit();
            const arena = arena_state.allocator();
            var outcome = try isolate(arena, config.timeout_ms, Search{ .config = config });
            switch (outcome.record.kind) {
                .passed => return true,
                .exhausted => {
                    try w.print("{s} [requires]: too many discarded inputs (seed {d}, run {d})\n", .{ id, config.seed, outcome.record.run });
                    return false;
                },
                else => {},
            }
            if (!outcome.started) {
                try w.print("{s} [model]: the test process failed: {s}\n", .{ id, outcome.detail });
                return false;
            }
            var inputs = try sample(arena, config.seed, outcome.record.attempt);
            try shrink(arena, config, &outcome, &inputs);
            try write(w, config.seed, outcome, inputs);
            return false;
        }
    };
}

const max_shrink_calls = 10_000;
const max_timeouts = 3;

/// The first number from `2 * i + 1` that has no divisor in common with `n`. Steps of this size go
/// through all of the numbers below `n`.
fn stride(comptime i: u64, comptime n: u64) u64 {
    comptime {
        var s = 2 * i + 1;
        while (std.math.gcd(s, n) != 1) s += 1;
        return s;
    }
}

fn isGenerated(comptime T: type) bool {
    return switch (@typeInfo(T)) {
        .@"struct", .@"union", .@"enum" => @hasDecl(T, "leanfran_desc"),
        else => false,
    };
}

/// Whether a value of the type may have a part with a generated type. Only these have invariants.
fn hasDescriptor(comptime T: type) bool {
    if (isGenerated(T)) return true;
    return switch (@typeInfo(T)) {
        .optional => |o| hasDescriptor(o.child),
        .pointer => |p| (p.size == .one or p.size == .slice) and hasDescriptor(p.child),
        .array => |a| hasDescriptor(a.child),
        .@"struct" => |s| s.is_tuple and for (s.field_types) |F| {
            if (hasDescriptor(F)) break true;
        } else false,
        .@"union" => isExcept(T) and (hasDescriptor(@FieldType(T, "err")) or hasDescriptor(@FieldType(T, "ok"))),
        else => false,
    };
}

fn isExcept(comptime T: type) bool {
    comptime {
        if (@typeInfo(T).@"union".field_types.len != 2 or !@hasField(T, "err") or !@hasField(T, "ok")) return false;
        return T == lf.Except(@FieldType(T, "err"), @FieldType(T, "ok"));
    }
}

/// Checks the invariants of the parts with a generated type.
fn validateParts(cx: lf.Call, value: anytype) lf.Error!void {
    const T = @TypeOf(value);
    if (comptime !hasDescriptor(T)) return;
    if (comptime isGenerated(T)) return lf.validate(cx, value);
    switch (@typeInfo(T)) {
        .optional => if (value) |x| try validateParts(cx, x),
        .pointer => |p| if (p.size == .one) {
            try validateParts(cx, value.*);
        } else for (value) |x| try validateParts(cx, x),
        .array => for (value) |x| try validateParts(cx, x),
        .@"struct" => |s| inline for (s.field_names) |name| try validateParts(cx, @field(value, name)),
        .@"union" => switch (value) {
            inline else => |x| try validateParts(cx, x),
        },
        else => comptime unreachable,
    }
}

fn render(arena: Allocator, value: anytype) error{ OutOfMemory, WriteFailed }![]const u8 {
    var w: Writer.Allocating = .init(arena);
    try show(&w.writer, value);
    return w.written();
}

/// The line of an error of a generated function, `error: panic: <message>` for a Lean panic.
fn specError(arena: Allocator, err: lf.Error, diag: *const lf.Diagnostics) Allocator.Error![]const u8 {
    const message = diag.message();
    if (err != error.LeanPanic) {
        if (message.len == 0) return std.fmt.allocPrint(arena, "error: {t}", .{err});
        return std.fmt.allocPrint(arena, "error: {t}: {s}", .{ err, message });
    }
    return std.fmt.allocPrint(arena, "error: panic: {s}", .{panicMessage(message)});
}

/// The text of a Lean panic without `panic: ` and `PANIC at <declaration> <position>: `.
fn panicMessage(message: []const u8) []const u8 {
    var out = message;
    if (std.mem.cutPrefix(u8, out, "panic: ")) |rest| out = rest;
    if (std.mem.startsWith(u8, out, "PANIC at ")) {
        if (std.mem.find(u8, out, ": ")) |colon| out = out[colon + 2 ..];
    }
    return out;
}

// Tests of a program

/// Checks functions one after another and counts the failures.
pub const Tester = struct {
    gpa: Allocator,
    config: Config = .{},
    /// Where the reports go, the standard error output by default.
    out: ?*Writer = null,
    passed: usize = 0,
    failed: usize = 0,

    /// Checks one function and returns whether it keeps its contract. See `run` for the
    /// arguments. A failure does not end the tests.
    pub fn checkFn(
        t: *Tester,
        comptime id: []const u8,
        comptime params: []const []const u8,
        comptime host: anytype,
        comptime contract: anytype,
    ) bool {
        const M = Model(id, params, host, contract);
        var report: Writer.Allocating = .init(t.gpa);
        defer report.deinit();
        const ok = M.check(t.gpa, t.config, &report.writer) catch |err| blk: {
            report.clearRetainingCapacity();
            report.writer.print("{s} [model]: the test failed: {t}\n", .{ id, err }) catch {};
            break :blk false;
        };
        if (ok) t.passed += 1 else t.failed += 1;
        if (t.out) |w| {
            w.writeAll(report.written()) catch {};
        } else sys.writeAll(2, report.written());
        return ok;
    }

    /// The end of a Zig test: an error when a function failed.
    pub fn finish(t: *const Tester) error{ModelFailed}!void {
        if (t.failed > 0) return error.ModelFailed;
    }
};

/// Checks all functions and returns whether each keeps its contract. The generated
/// `_lean/leanfran_model_tests.zig` calls it with a tuple of
/// `.{ .id = "wrong", .params = &.{"x"}, .host = wrong, .contract = .{ .refines = _spec_next } }`,
/// where `.contract` has any of `.requires = f`, `.refines = f` and
/// `.ensures = .{ Ensure("label", "leanName", f), .. }`.
pub fn run(gpa: Allocator, config: Config, comptime models: anytype) bool {
    var t: Tester = .{ .gpa = gpa, .config = config };
    inline for (models) |m| _ = t.checkFn(m.id, m.params, m.host, m.contract);
    return t.failed == 0;
}
