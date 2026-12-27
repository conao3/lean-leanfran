//! `Nat` and `Int`. A `Nat` below 2^63 and an `Int` in the range of `i32` are scalars, as in
//! `lean.h`; all other values are big numbers with normalized limbs, so equal values have equal
//! representations. Arguments are borrowed unless a function says otherwise.

const std = @import("std");
const lf = @import("../leanfran.zig");
const value = @import("value.zig");
const object = @import("object.zig");
const string = @import("string.zig");
const Heap = @import("heap.zig").Heap;

const big = std.math.big;
const Limb = big.Limb;
const Const = big.int.Const;
const Mutable = big.int.Mutable;
const Error = lf.Error;
const V = value.V;
const Mpz = object.Mpz;
const box = value.box;
const unbox = value.unbox;
const isScalar = value.isScalar;

pub const max_small_nat = std.math.maxInt(usize) >> 1;

const Kind = enum { nat, int };

// Representation

pub inline fn boxSmallInt(n: i32) V {
    return box(@as(u32, @bitCast(n)));
}

inline fn unboxInt(v: V) i64 {
    return @as(i32, @bitCast(@as(u32, @truncate(unbox(v)))));
}

fn mpzConst(v: V) Const {
    const m = object.as(Mpz, v);
    std.debug.assert(m.header.tag == object.tag_mpz);
    const limbs: [*]const Limb = @ptrCast(object.tail(Mpz, v));
    return .{ .limbs = limbs[0..m.len], .positive = m.header.other == 0 };
}

/// The value of `v`; `buf` holds a scalar.
pub fn natConst(v: V, buf: *[1]Limb) Const {
    if (!isScalar(v)) return mpzConst(v);
    buf[0] = unbox(v);
    return .{ .limbs = buf, .positive = true };
}

pub fn intConst(v: V, buf: *[1]Limb) Const {
    if (!isScalar(v)) return mpzConst(v);
    const n = unboxInt(v);
    buf[0] = @abs(n);
    return .{ .limbs = buf, .positive = n >= 0 };
}

inline fn toConst(comptime kind: Kind, v: V, buf: *[1]Limb) Const {
    return if (kind == .nat) natConst(v, buf) else intConst(v, buf);
}

/// The low 64 bits of a `Nat`.
pub inline fn natLow(v: V) u64 {
    return if (isScalar(v)) unbox(v) else mpzConst(v).limbs[0];
}

/// The low 64 bits of an `Int` in two's complement.
pub inline fn intLow(v: V) u64 {
    if (isScalar(v)) return @bitCast(unboxInt(v));
    const c = mpzConst(v);
    return if (c.positive) c.limbs[0] else 0 -% c.limbs[0];
}

/// The value of a `Nat` if it fits.
pub inline fn natToUsize(v: V) ?usize {
    if (isScalar(v)) return unbox(v);
    const c = mpzConst(v);
    return if (c.limbs.len == 1) c.limbs[0] else null;
}

/// A big number under construction, with room for `capacity` limbs.
const Builder = struct {
    v: V,
    m: Mutable,

    fn init(h: *Heap, capacity: usize) Error!Builder {
        const cap = std.math.cast(u32, capacity) orelse return error.OutOfMemory;
        const p = try h.alloc(@sizeOf(Mpz) + 8 * capacity);
        object.setHeader(p, object.tag_mpz, 0, 0);
        const v = value.fromPtr(p);
        object.as(Mpz, v).capacity = cap;
        object.as(Mpz, v).len = 0;
        const limbs: [*]Limb = @ptrCast(object.tail(Mpz, v));
        limbs[0] = 0;
        return .{ .v = v, .m = .{ .limbs = limbs[0..capacity], .len = 1, .positive = true } };
    }

    /// The finished value, as a scalar if it is small.
    fn finish(b: *Builder, h: *Heap, comptime kind: Kind) V {
        b.m.normalize(b.m.len);
        const p = value.ptr(b.v);
        if (b.m.len == 1) {
            const n = b.m.limbs[0];
            const small: ?V = switch (kind) {
                .nat => if (n <= max_small_nat) box(n) else null,
                .int => if (n < 1 << 31)
                    boxSmallInt(@intCast(if (b.m.positive) @as(i64, @intCast(n)) else -@as(i64, @intCast(n))))
                else if (n == 1 << 31 and !b.m.positive) boxSmallInt(std.math.minInt(i32)) else null,
            };
            if (small) |s| {
                h.free(p);
                return s;
            }
        }
        object.as(Mpz, b.v).len = @intCast(b.m.len);
        p.other = @intFromBool(!b.m.positive);
        return b.v;
    }
};

fn fromConst(h: *Heap, comptime kind: Kind, c: Const) Error!V {
    var b: Builder = try .init(h, c.limbs.len);
    b.m.copy(c);
    return b.finish(h, kind);
}

fn fromU64(h: *Heap, comptime kind: Kind, negative: bool, n: u64) Error!V {
    return fromConst(h, kind, .{ .limbs = &.{n}, .positive = !negative });
}

/// A copy of the `Nat` `v` with limbs of `gpa`.
pub fn natToPublic(gpa: std.mem.Allocator, v: V) Error!lf.Nat {
    var buf: [1]Limb = undefined;
    return .fromLimbs(gpa, natConst(v, &buf).limbs);
}

pub fn natFromPublic(h: *Heap, n: lf.Nat) Error!V {
    var buf: [1]Limb = undefined;
    return fromConst(h, .nat, n.toConst(&buf));
}

/// A copy of the `Int` `v` with limbs of `gpa`.
pub fn intToPublic(gpa: std.mem.Allocator, v: V) Error!lf.Int {
    var buf: [1]Limb = undefined;
    const c = intConst(v, &buf);
    return .fromLimbs(gpa, !c.positive, c.limbs);
}

pub fn intFromPublic(h: *Heap, n: lf.Int) Error!V {
    var buf: [1]Limb = undefined;
    return fromConst(h, .int, n.toConst(&buf));
}

fn parse(h: *Heap, comptime kind: Kind, text: []const u8) Error!V {
    const negative = kind == .int and text.len > 0 and text[0] == '-';
    const digits = text[@intFromBool(negative)..];
    if (digits.len == 0) return error.Invalid;
    for (digits) |c| {
        if (!std.ascii.isDigit(c)) return error.Invalid;
    }
    // 19 digits fit a limb.
    var b: Builder = try .init(h, digits.len / 19 + 2);
    b.m.setString(10, digits) catch unreachable;
    b.m.positive = !negative or b.m.eqlZero();
    return b.finish(h, kind);
}

/// A `Nat` from its decimal digits.
pub fn lean_cstr_to_nat(h: *Heap, text: []const u8) Error!V {
    return parse(h, .nat, text);
}

/// An `Int` from its decimal digits after an optional `-`.
pub fn lean_cstr_to_int(h: *Heap, text: []const u8) Error!V {
    return parse(h, .int, text);
}

fn decimal(h: *Heap, c: Const) Error!V {
    const limbs = try h.gpa.alloc(Limb, big.int.calcToStringLimbsBufferLen(c.limbs.len, 10));
    defer h.gpa.free(limbs);
    const text = try h.gpa.alloc(u8, c.sizeInBaseUpperBound(10));
    defer h.gpa.free(text);
    return string.mkAscii(h, text[0..c.toString(text, 10, .lower, limbs)]);
}

fn smallDecimal(h: *Heap, n: anytype) Error!V {
    var buf: [24]u8 = undefined;
    return string.mkAscii(h, std.fmt.bufPrint(&buf, "{d}", .{n}) catch unreachable);
}

pub fn lean_nat_to_string(h: *Heap, a: V) Error!V {
    return if (isScalar(a)) smallDecimal(h, unbox(a)) else decimal(h, mpzConst(a));
}

pub fn lean_int_to_string(h: *Heap, a: V) Error!V {
    return if (isScalar(a)) smallDecimal(h, unboxInt(a)) else decimal(h, mpzConst(a));
}

pub fn lean_nat_repr(h: *Heap, a: V) Error!V {
    return lean_nat_to_string(h, a);
}

pub fn lean_int_repr(h: *Heap, a: V) Error!V {
    return lean_int_to_string(h, a);
}

pub fn lean_string_of_usize(h: *Heap, n: usize) Error!V {
    return smallDecimal(h, n);
}

// Conversions

pub inline fn lean_usize_to_nat(h: *Heap, n: usize) Error!V {
    return if (n <= max_small_nat) box(n) else fromU64(h, .nat, false, n);
}

pub inline fn lean_unsigned_to_nat(n: u32) V {
    return box(n);
}

pub inline fn lean_int64_to_int(h: *Heap, n: i64) Error!V {
    if (std.math.cast(i32, n)) |small| return boxSmallInt(small);
    return fromU64(h, .int, n < 0, @abs(n));
}

/// `Int.ofNat`; consumes `a`.
pub fn lean_nat_to_int(h: *Heap, a: V) Error!V {
    if (!isScalar(a) or unbox(a) <= std.math.maxInt(i32)) return a;
    return fromU64(h, .int, false, unbox(a));
}

/// `Int.negSucc`; consumes `a`.
pub fn lean_int_neg_succ_of_nat(h: *Heap, a: V) Error!V {
    var buf: [1]Limb = undefined;
    const c = natConst(a, &buf);
    var b: Builder = try .init(h, c.limbs.len + 1);
    b.m.addScalar(c, 1);
    b.m.negate();
    h.dec(a);
    return b.finish(h, .int);
}

/// `Int.toNat` of a number that is not negative; consumes `a`.
pub fn lean_int_to_nat(h: *Heap, a: V) Error!V {
    if (isScalar(a)) return a;
    const r = try fromConst(h, .nat, mpzConst(a).abs());
    h.dec(a);
    return r;
}

/// `Int.natAbs`.
pub fn lean_nat_abs(h: *Heap, a: V) Error!V {
    if (isScalar(a)) return box(@abs(unboxInt(a)));
    return fromConst(h, .nat, mpzConst(a).abs());
}

// Comparisons

fn order(comptime kind: Kind, a: V, b: V) std.math.Order {
    var x: [1]Limb = undefined;
    var y: [1]Limb = undefined;
    return toConst(kind, a, &x).order(toConst(kind, b, &y));
}

pub fn lean_nat_big_eq(a: V, b: V) u8 {
    return @intFromBool(order(.nat, a, b) == .eq);
}
pub fn lean_nat_big_le(a: V, b: V) u8 {
    return @intFromBool(order(.nat, a, b) != .gt);
}
pub fn lean_nat_big_lt(a: V, b: V) u8 {
    return @intFromBool(order(.nat, a, b) == .lt);
}
pub inline fn lean_nat_dec_eq(a: V, b: V) u8 {
    if (isScalar(a) or isScalar(b)) return @intFromBool(a == b);
    return lean_nat_big_eq(a, b);
}
pub inline fn lean_nat_dec_le(a: V, b: V) u8 {
    if (isScalar(a) and isScalar(b)) return @intFromBool(unbox(a) <= unbox(b));
    return lean_nat_big_le(a, b);
}
pub inline fn lean_nat_dec_lt(a: V, b: V) u8 {
    if (isScalar(a) and isScalar(b)) return @intFromBool(unbox(a) < unbox(b));
    return lean_nat_big_lt(a, b);
}
pub fn lean_int_big_eq(a: V, b: V) u8 {
    return @intFromBool(order(.int, a, b) == .eq);
}
pub fn lean_int_big_le(a: V, b: V) u8 {
    return @intFromBool(order(.int, a, b) != .gt);
}
pub fn lean_int_big_lt(a: V, b: V) u8 {
    return @intFromBool(order(.int, a, b) == .lt);
}
pub inline fn lean_int_dec_eq(a: V, b: V) u8 {
    if (isScalar(a) or isScalar(b)) return @intFromBool(a == b);
    return lean_int_big_eq(a, b);
}
pub inline fn lean_int_dec_le(a: V, b: V) u8 {
    if (isScalar(a) and isScalar(b)) return @intFromBool(unboxInt(a) <= unboxInt(b));
    return lean_int_big_le(a, b);
}
pub inline fn lean_int_dec_lt(a: V, b: V) u8 {
    if (isScalar(a) and isScalar(b)) return @intFromBool(unboxInt(a) < unboxInt(b));
    return lean_int_big_lt(a, b);
}
pub inline fn lean_int_dec_nonneg(a: V) u8 {
    return @intFromBool(if (isScalar(a)) unboxInt(a) >= 0 else mpzConst(a).positive);
}

// Operations on big numbers

const Op = enum { add, sub, mul, land, lor, lxor };

fn bigOp(h: *Heap, comptime kind: Kind, comptime op: Op, a: V, b: V) Error!V {
    @branchHint(.unlikely);
    var x_buf: [1]Limb = undefined;
    var y_buf: [1]Limb = undefined;
    const x = toConst(kind, a, &x_buf);
    const y = toConst(kind, b, &y_buf);
    if (kind == .nat and op == .sub and x.order(y) != .gt) return box(0);
    const most = @max(x.limbs.len, y.limbs.len);
    var r: Builder = try .init(h, if (op == .mul) x.limbs.len + y.limbs.len else most + 1);
    switch (op) {
        .add => r.m.add(x, y),
        .sub => r.m.sub(x, y),
        // Without an allocator the product never depends on free memory.
        .mul => r.m.mulNoAlias(x, y, null),
        .land => r.m.bitAnd(x, y),
        .lor => r.m.bitOr(x, y),
        .lxor => r.m.bitXor(x, y),
    }
    return r.finish(h, kind);
}

const Division = enum { quotient, remainder, euclidean_quotient, euclidean_remainder };

fn bigDiv(h: *Heap, comptime kind: Kind, comptime op: Division, a: V, b: V) Error!V {
    @branchHint(.unlikely);
    const is_quotient = op == .quotient or op == .euclidean_quotient;
    var x_buf: [1]Limb = undefined;
    var y_buf: [1]Limb = undefined;
    const x = toConst(kind, a, &x_buf);
    const y = toConst(kind, b, &y_buf);
    if (y.eqlZero()) {
        if (is_quotient) return box(0);
        object.lean_inc(a);
        return a;
    }
    // Room for the quotient, the remainder, a correction by one of each, and the division.
    const q_len = x.limbs.len + 1;
    const r_len = @max(x.limbs.len, y.limbs.len) + 1;
    const buf = try h.gpa.alloc(Limb, q_len + r_len + big.int.calcDivLimbsBufferLen(x.limbs.len, y.limbs.len));
    defer h.gpa.free(buf);
    var q: Mutable = .{ .limbs = buf[0..q_len], .len = 1, .positive = true };
    var r: Mutable = .{ .limbs = buf[q_len..][0..r_len], .len = 1, .positive = true };
    if (x.orderAbs(y) == .lt) {
        q.set(0);
        r.copy(x);
    } else {
        q.divTrunc(&r, x, y, buf[q_len + r_len ..]);
    }
    const adjust = (op == .euclidean_quotient or op == .euclidean_remainder) and !r.positive and !r.eqlZero();
    if (is_quotient) {
        if (adjust) q.addScalar(q.toConst(), @as(i2, if (y.positive) -1 else 1));
        return fromConst(h, kind, canonicalZero(q.toConst()));
    }
    if (adjust) r.add(r.toConst(), y.abs());
    return fromConst(h, kind, canonicalZero(r.toConst()));
}

fn canonicalZero(c: Const) Const {
    return if (c.eqlZero()) c.abs() else c;
}

// Nat

pub inline fn lean_nat_succ(h: *Heap, a: V) Error!V {
    return lean_nat_add(h, a, box(1));
}

pub inline fn lean_nat_pred(h: *Heap, a: V) Error!V {
    return lean_nat_sub(h, a, box(1));
}

pub inline fn lean_nat_add(h: *Heap, a: V, b: V) Error!V {
    if (isScalar(a) and isScalar(b)) return lean_usize_to_nat(h, unbox(a) +% unbox(b));
    return bigOp(h, .nat, .add, a, b);
}

pub inline fn lean_nat_sub(h: *Heap, a: V, b: V) Error!V {
    if (isScalar(a) and isScalar(b)) return box(unbox(a) -| unbox(b));
    return bigOp(h, .nat, .sub, a, b);
}

pub inline fn lean_nat_mul(h: *Heap, a: V, b: V) Error!V {
    if (isScalar(a) and isScalar(b)) {
        const r = @mulWithOverflow(unbox(a), unbox(b));
        if (r[1] == 0 and r[0] <= max_small_nat) return box(r[0]);
    }
    return bigOp(h, .nat, .mul, a, b);
}

pub inline fn lean_nat_div(h: *Heap, a: V, b: V) Error!V {
    if (isScalar(a) and isScalar(b)) return box(if (unbox(b) == 0) 0 else unbox(a) / unbox(b));
    return bigDiv(h, .nat, .quotient, a, b);
}

pub inline fn lean_nat_div_exact(h: *Heap, a: V, b: V) Error!V {
    return lean_nat_div(h, a, b);
}

pub inline fn lean_nat_mod(h: *Heap, a: V, b: V) Error!V {
    if (isScalar(a) and isScalar(b)) return if (unbox(b) == 0) a else box(unbox(a) % unbox(b));
    return bigDiv(h, .nat, .remainder, a, b);
}

pub inline fn lean_nat_land(h: *Heap, a: V, b: V) Error!V {
    if (isScalar(a) and isScalar(b)) return box(unbox(a) & unbox(b));
    return bigOp(h, .nat, .land, a, b);
}

pub inline fn lean_nat_lor(h: *Heap, a: V, b: V) Error!V {
    if (isScalar(a) and isScalar(b)) return box(unbox(a) | unbox(b));
    return bigOp(h, .nat, .lor, a, b);
}

pub inline fn lean_nat_lxor(h: *Heap, a: V, b: V) Error!V {
    if (isScalar(a) and isScalar(b)) return box(unbox(a) ^ unbox(b));
    return bigOp(h, .nat, .lxor, a, b);
}

fn shiftLeft(h: *Heap, comptime kind: Kind, c: Const, shift: usize) Error!V {
    var b: Builder = try .init(h, c.limbs.len + shift / 64 + 1);
    b.m.shiftLeft(c, shift);
    return b.finish(h, kind);
}

pub fn lean_nat_shiftl(h: *Heap, a: V, b: V) Error!V {
    if (a == box(0)) return a;
    if (!isScalar(b) or unbox(b) > std.math.maxInt(u32)) return h.internalPanic("Nat.shiftl exponent is too big");
    var buf: [1]Limb = undefined;
    return shiftLeft(h, .nat, natConst(a, &buf), unbox(b));
}

pub fn lean_nat_shiftr(h: *Heap, a: V, b: V) Error!V {
    if (!isScalar(b)) return box(0);
    const shift = unbox(b);
    if (isScalar(a)) return box(if (shift < 64) unbox(a) >> @intCast(shift) else 0);
    const c = mpzConst(a);
    if (shift / 64 >= c.limbs.len) return box(0);
    var r: Builder = try .init(h, c.limbs.len);
    r.m.shiftRight(c, shift);
    return r.finish(h, .nat);
}

fn power(h: *Heap, comptime kind: Kind, a: V, b: V) Error!V {
    var buf: [1]Limb = undefined;
    const c = toConst(kind, a, &buf);
    const exponent = natToUsize(b) orelse std.math.maxInt(usize);
    if (exponent == 0) return box(1);
    if (c.limbs.len == 1 and c.limbs[0] <= 1) {
        const negative = !c.positive and natLow(b) & 1 == 1;
        return if (negative or c.positive) a else box(1);
    }
    if (exponent > std.math.maxInt(u32)) return h.internalPanic(@tagName(kind) ++ " exponent is too big");
    if (kind == .nat and c.limbs.len == 1 and std.math.isPowerOfTwo(c.limbs[0])) {
        const bits = std.math.mul(usize, @ctz(c.limbs[0]), exponent) catch return error.OutOfMemory;
        return shiftLeft(h, .nat, .{ .limbs = &.{1}, .positive = true }, bits);
    }
    const bits = std.math.mul(usize, c.bitCountAbs(), exponent) catch return error.OutOfMemory;
    const len = 2 + bits / 64 + 1;
    var r: Builder = try .init(h, len);
    const tmp = try h.gpa.alloc(Limb, len);
    defer h.gpa.free(tmp);
    r.m.pow(c, @intCast(exponent), tmp);
    return r.finish(h, kind);
}

pub fn lean_nat_pow(h: *Heap, a: V, b: V) Error!V {
    return power(h, .nat, a, b);
}

/// `Nat.powMod a e m`: `a ^ e % m`, with numbers no larger than `m * m`.
pub fn lean_nat_powmod(h: *Heap, a: V, e: V, m: V) Error!V {
    if (m == box(0)) return lean_nat_pow(h, a, e);
    var r = try lean_nat_mod(h, box(1), m);
    var buf: [1]Limb = undefined;
    const c = natConst(e, &buf);
    const base = try lean_nat_mod(h, a, m);
    var i = c.bitCountAbs();
    while (i > 0) {
        i -= 1;
        r = try mulMod(h, r, r, m);
        if (c.limbs[i / 64] >> @intCast(i % 64) & 1 != 0) r = try mulMod(h, r, base, m);
    }
    h.dec(base);
    return r;
}

/// `x * y % m`; consumes `x`, which may be `y`.
fn mulMod(h: *Heap, x: V, y: V, m: V) Error!V {
    const p = try lean_nat_mul(h, x, y);
    h.dec(x);
    defer h.dec(p);
    return lean_nat_mod(h, p, m);
}

pub fn lean_nat_gcd(h: *Heap, a: V, b: V) Error!V {
    if (a == box(0) or b == box(0)) {
        const r = if (a == box(0)) b else a;
        object.lean_inc(r);
        return r;
    }
    if (isScalar(a) and isScalar(b)) return box(std.math.gcd(unbox(a), unbox(b)));
    var x_buf: [1]Limb = undefined;
    var y_buf: [1]Limb = undefined;
    const x = natConst(a, &x_buf);
    const y = natConst(b, &y_buf);
    var r: Builder = try .init(h, @max(x.limbs.len, y.limbs.len) + 1);
    var tmp: std.array_list.Managed(Limb) = .init(h.gpa);
    defer tmp.deinit();
    try r.m.gcd(x, y, &tmp);
    return r.finish(h, .nat);
}

pub fn lean_nat_extended_gcd(h: *Heap, a: V, b: V) Error!V {
    // A remainder with its coefficients, and those of the step before.
    var row: [3]V = .{ a, box(1), box(0) };
    var last: [3]V = .{ b, box(0), box(1) };
    object.lean_inc(a);
    object.lean_inc(b);
    while (row[0] != box(0)) {
        const nat_q = try lean_nat_div(h, last[0], row[0]);
        const r = try lean_nat_mod(h, last[0], row[0]);
        h.dec(last[0]);
        last[0] = row[0];
        row[0] = r;
        const q = try lean_nat_to_int(h, nat_q);
        defer h.dec(q);
        for (row[1..], last[1..]) |*x, *y| {
            const p = try lean_int_mul(h, q, x.*);
            defer h.dec(p);
            const next = try lean_int_sub(h, y.*, p);
            h.dec(y.*);
            y.* = x.*;
            x.* = next;
        }
    }
    h.dec(row[1]);
    h.dec(row[2]);
    return object.ctor(h, 0, &last);
}

fn trailingZeros(c: Const) V {
    for (c.limbs, 0..) |limb, i| {
        if (limb != 0) return box(64 * i + @ctz(limb));
    }
    return box(0);
}

pub fn lean_nat_trailing_zeros(a: V) V {
    var buf: [1]Limb = undefined;
    return trailingZeros(natConst(a, &buf));
}

pub fn lean_int_trailing_zeros(a: V) V {
    var buf: [1]Limb = undefined;
    return trailingZeros(intConst(a, &buf));
}

pub fn lean_nat_log2(a: V) V {
    if (isScalar(a)) return box(if (unbox(a) == 0) 0 else 63 - @as(usize, @clz(unbox(a))));
    return box(mpzConst(a).bitCountAbs() - 1);
}

// Int

pub inline fn lean_int_neg(h: *Heap, a: V) Error!V {
    if (isScalar(a)) return lean_int64_to_int(h, -unboxInt(a));
    return fromConst(h, .int, mpzConst(a).negate());
}

pub inline fn lean_int_add(h: *Heap, a: V, b: V) Error!V {
    if (isScalar(a) and isScalar(b)) return lean_int64_to_int(h, unboxInt(a) + unboxInt(b));
    return bigOp(h, .int, .add, a, b);
}

pub inline fn lean_int_sub(h: *Heap, a: V, b: V) Error!V {
    if (isScalar(a) and isScalar(b)) return lean_int64_to_int(h, unboxInt(a) - unboxInt(b));
    return bigOp(h, .int, .sub, a, b);
}

pub inline fn lean_int_mul(h: *Heap, a: V, b: V) Error!V {
    if (isScalar(a) and isScalar(b)) return lean_int64_to_int(h, unboxInt(a) * unboxInt(b));
    return bigOp(h, .int, .mul, a, b);
}

/// `Int.tdiv`: rounds toward zero.
pub inline fn lean_int_div(h: *Heap, a: V, b: V) Error!V {
    if (isScalar(a) and isScalar(b)) {
        const d = unboxInt(b);
        return if (d == 0) box(0) else lean_int64_to_int(h, @divTrunc(unboxInt(a), d));
    }
    return bigDiv(h, .int, .quotient, a, b);
}

pub inline fn lean_int_div_exact(h: *Heap, a: V, b: V) Error!V {
    return lean_int_div(h, a, b);
}

/// `Int.tmod`: has the sign of `a`.
pub inline fn lean_int_mod(h: *Heap, a: V, b: V) Error!V {
    if (isScalar(a) and isScalar(b)) {
        const d = unboxInt(b);
        return if (d == 0) a else lean_int64_to_int(h, @rem(unboxInt(a), d));
    }
    return bigDiv(h, .int, .remainder, a, b);
}

/// `Int.div`: the quotient whose remainder is not negative.
pub inline fn lean_int_ediv(h: *Heap, a: V, b: V) Error!V {
    if (isScalar(a) and isScalar(b)) {
        const n = unboxInt(a);
        const d = unboxInt(b);
        if (d == 0) return box(0);
        const q = @divTrunc(n, d);
        const fix: i64 = if (@rem(n, d) >= 0) 0 else if (d > 0) -1 else 1;
        return lean_int64_to_int(h, q + fix);
    }
    return bigDiv(h, .int, .euclidean_quotient, a, b);
}

/// `Int.emod`: never negative.
pub inline fn lean_int_emod(h: *Heap, a: V, b: V) Error!V {
    if (isScalar(a) and isScalar(b)) {
        const d = unboxInt(b);
        if (d == 0) return a;
        const r = @rem(unboxInt(a), d);
        return lean_int64_to_int(h, if (r < 0) r + @as(i64, @intCast(@abs(d))) else r);
    }
    return bigDiv(h, .int, .euclidean_remainder, a, b);
}

pub fn lean_int_pow(h: *Heap, a: V, b: V) Error!V {
    return power(h, .int, a, b);
}

pub fn lean_int_land(h: *Heap, a: V, b: V) Error!V {
    if (isScalar(a) and isScalar(b)) return lean_int64_to_int(h, unboxInt(a) & unboxInt(b));
    return bigOp(h, .int, .land, a, b);
}

pub fn lean_int_lor(h: *Heap, a: V, b: V) Error!V {
    if (isScalar(a) and isScalar(b)) return lean_int64_to_int(h, unboxInt(a) | unboxInt(b));
    return bigOp(h, .int, .lor, a, b);
}

pub fn lean_int_xor(h: *Heap, a: V, b: V) Error!V {
    if (isScalar(a) and isScalar(b)) return lean_int64_to_int(h, unboxInt(a) ^ unboxInt(b));
    return bigOp(h, .int, .lxor, a, b);
}

/// `~a`, which is `-1 - a`.
pub fn lean_int_lnot(h: *Heap, a: V) Error!V {
    return lean_int_sub(h, boxSmallInt(-1), a);
}

/// Shifts by a `Nat` and rounds toward negative infinity.
pub fn lean_int_shift_right(h: *Heap, a: V, b: V) Error!V {
    const shift = natToUsize(b) orelse std.math.maxInt(usize);
    if (isScalar(a)) return boxSmallInt(@intCast(unboxInt(a) >> @intCast(@min(shift, 63))));
    const c = mpzConst(a);
    var r: Builder = try .init(h, c.limbs.len + 1);
    r.m.shiftRight(c, shift);
    return r.finish(h, .int);
}

test {
    std.testing.refAllDecls(@This());
}
