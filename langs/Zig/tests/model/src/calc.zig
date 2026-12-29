//! The functions whose translation maint/Zig/test-model.sh compares with this code.
const leanfran = @import("leanfran");

pub const facts = leanfran.lean(@import("_lean/facts.zig"),
    \\def clamp (x lo hi : Int32) : Int32 := if x < lo then lo else if x > hi then hi else x
    \\def sumTo (n : UInt32) : UInt32 := UInt32.ofNat (n.toNat * (n.toNat + 1) / 2)
    \\def small (n : UInt32) : Bool := n.toNat ≤ 1000
    \\def atMost (n : UInt32) (r : UInt32) : Bool := r ≤ n
    \\def any0 {α : Type} (_ : α) : Bool := true
    \\def any1 {α β : Type} (_ : α) (_ : β) : Bool := true
    \\def any2 {α β γ : Type} (_ : α) (_ : β) (_ : γ) : Bool := true
    \\def any3 {α β γ δ : Type} (_ : α) (_ : β) (_ : γ) (_ : δ) : Bool := true
);

// leanfran:model refines=facts.clamp
pub fn clamp(x: i32, lo: i32, hi: i32) i32 {
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}

// leanfran:model refines=facts.sumTo requires=facts.small
pub fn sum_to(n: u32) u32 {
    var s: u32 = 0;
    var i: u32 = 1;
    // The comparison bounds the time for an argument outside `small`.
    while (i <= n) : (i += 1) {
        s += i;
    }
    return s;
}

// leanfran:model ensures=le:facts.atMost
pub fn half(n: u32) u32 {
    return n / 2;
}

// leanfran:model ensures=any:facts.any0
pub fn no_arguments() i16 {
    var x: i16 = -300;
    x *%= 1000;
    return x;
}

/// A doc comment may be between the directive and the function.
// leanfran:model ensures=any:facts.any2
/// Another one.
pub fn checked(a: i8, b: i8) i8 {
    const x: i8 = a + b;
    var y: i8 = x - 3;
    y *= 2;
    y -= b;
    return -y;
}

// leanfran:model ensures=any:facts.any2
pub fn wrapped(a: u16, b: u16) u16 {
    var x: u16 = a +% b;
    x -%= 77;
    x *%= b;
    x +|= 9;
    x -|= a;
    x *|= 3;
    x ^= 0xff;
    x |= b & ~a;
    x &= 0b1010_1111_0000_1111;
    return -%x;
}

// leanfran:model ensures=any:facts.any2
pub fn unsigned_division(a: u8, b: u8) u8 {
    var q: u8 = a / b;
    q %= 7;
    q /= 1;
    return q + a % b + @divTrunc(a, b) -% @divFloor(a, b) -% @mod(a, 9) -% @rem(200, b);
}

// leanfran:model ensures=any:facts.any2
pub fn signed_division(a: i16, b: i16) i16 {
    return @divTrunc(a, b) ^ @divFloor(a, b) *% 3 ^ @mod(a, b) *% 5 ^ @rem(a, b) *% 7;
}

// leanfran:model ensures=any:facts.any2
pub fn shifts(a: i32, k: u8) i32 {
    var x: i32 = a << @intCast(k);
    x >>= 3;
    x <<= @intCast(k);
    return x ^ (a >> @intCast(k)) ^ a << 31;
}

// leanfran:model ensures=any:facts.any1
pub fn casts(a: i64) u8 {
    const low: i16 = @truncate(a);
    const wide: i64 = @as(i64, @intCast(low)) +% 1;
    const n: u32 = @intCast(wide);
    return @truncate(n >> 4);
}

// leanfran:model ensures=any:facts.any3
pub fn extremes(a: u32, b: u32, c: i8) u32 {
    const m: u32 = @min(a, 10);
    const n: u32 = @as(u32, @max(b, 7)) * 2;
    const k: i8 = @min(@max(c, -c), 5 - c);
    return m + n + @max(a, b) / 2 + @as(u32, @intCast(k));
}

// leanfran:model ensures=any:facts.any2
pub fn logic(a: u8, b: u8) bool {
    // The right operand divides by zero unless the left one decides.
    const p: bool = b != 0 and a / b > 2;
    const q: bool = b == 0 or a % b == 1;
    const r: bool = !(a < b) == (a >= b);
    return (p or q) and r != (a <= 3) and !(p and !q);
}

// leanfran:model ensures=any:facts.any3
pub fn choose(a: u32, b: u32, c: bool) u32 {
    const x: u32 = if (c) a - b else if (b == 3) unreachable else b;
    const y: u32 = if (a > b) x else a +% 1;
    return if (c and y != 5) y / b else @panic("a \"quoted\"\n\\message é");
}

fn optional_identity(x: ?i8) ?i8 {
    return switch (x == null) {
        true => null,
        false => x.?,
    };
}

// leanfran:model ensures=any:facts.any2
pub fn optional_cases(a: u8, b: i8) i8 {
    const value: ?i8 = switch (a) {
        0, 2...5 => null,
        1 => b + 1,
        else => b,
    };
    return switch (a) {
        0 => value.?,
        else => optional_identity(value) orelse (b - 1),
    };
}

// leanfran:model ensures=any:facts.any2
pub fn cases(a: u8, b: i8) i8 {
    var x: i8 = b;
    switch (a) {
        0 => return 1,
        1, 3, 10...20 => x = 2,
        21 => {},
        22 => {
            x -= 100;
            if (b == 9) return x;
        },
        200...255 => @panic("large"),
        else => x +%= 1,
    }
    switch (x) {
        else => x ^= 1,
        -128...-1 => return -x,
    }
    return x;
}

// leanfran:model ensures=any:facts.any1
pub fn only_else(a: u8) u8 {
    switch (a) {
        else => return a,
    }
}

// leanfran:model ensures=any:facts.any2
pub fn nested(a: u8, b: u8) u32 {
    var total: u32 = 0;
    var i: u8 = 0;
    while (i < a) : (i += 1) {
        if (i == 7) continue;
        if (i > 40) break;
        var j: u8 = i;
        while (j < b) : ({
            j += 2;
            total +%= 1;
        }) {
            if (j == 33) continue;
            if (total > 900) return total * 2;
            if (i == j) {
                total += 5;
            } else if (j > 100) break;
        }
        total ^= @intCast(j);
    }
    return total;
}

// leanfran:model ensures=any:facts.any1
pub fn forever(a: u8) u8 {
    var x: u8 = a;
    while (true) {
        if (x % 5 == 3) return x;
        x += 1;
        if (x == 77) unreachable;
    }
}

// leanfran:model ensures=any:facts.any1
pub fn leaves(a: u8) u8 {
    var x: u8 = a;
    while (true) : (x -= 3) {
        if (x < 9) break;
        switch (x) {
            50 => return 1,
            60 => {
                x = 5;
                continue;
            },
            else => {},
        }
    }
    {
        // The name is free again after a block.
        const y: u8 = x;
        x = y +% 1;
    }
    const y: u8 = x;
    return y;
}

// leanfran:model ensures=any:facts.any1
pub fn stateless(a: u8) u8 {
    while (a > 9) {
        if (a > 100) return a;
        break;
    }
    while (a == 200) {}
    return 3;
}

fn square(x: i32) i32 {
    return x * x;
}

fn distance(x: i32, y: i32) i32 {
    return square(x) + square(y);
}

// leanfran:model ensures=any:facts.any2
pub fn calls(x: i32, y: i32) i32 {
    const r: i32 = clamp(distance(x, square(y)), -7, 1000);
    return r -% clamp(x, y, y);
}

// leanfran:model ensures=any:facts.any2
pub fn discards(a: u8, _: u8) u8 {
    _ = a + 1;
    return a;
}

// leanfran:model ensures=any:facts.any2
pub fn keywords(def: u8, end: u8) u8 {
    return end -| def;
}
