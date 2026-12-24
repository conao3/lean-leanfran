# Sourced by maint/test-csimp.sh in a fresh directory.
source "$root/maint/block-project.sh"
sample="$root/langs/Zig/samples/verified-clamp"
cp "$sample/src/main.zig" src/
cp "$sample/lean/Proofs/Pricing.lean" lean/Proofs/
host='@import("../main.zig").clamp'
expect 0 sync
if grep -Fq "$host" src/_lean/facts.zig; then fail 'unproved replacement'; fi
expect 0 check --require proved
grep -Fq "$host" src/_lean/facts.zig || fail 'missing proved replacement'
grep -Fq '@import("facts.zig")._spec_clamp' src/_lean/leanfran_model_tests.zig ||
    fail 'the random tests do not run the spec without the replacement'

# Alter only the host after generation. Its caller changes, and its original does not.
sed -i.bak 's/^    return x;$/    return x + 42;/; /^pub fn main/,$d' src/main.zig
rm src/main.zig.bak
cat >>src/main.zig <<'ZIG'
pub fn main(init: std.process.Init) !void {
    const cx: leanfran.Call = .{ .gpa = init.gpa };
    try std.testing.expectEqual(94, try facts.twice(cx, 5));
    try std.testing.expectEqual(10, try facts._spec_twice(cx, 5));
    try std.testing.expectEqual(200, try facts.twice(cx, 101));
    // The random tests compare the function with its spec, not with itself.
    if (leanfran_model_tests.run(init.io, init.gpa)) return error.MissedCounterexample;
}
ZIG
zig build run >out 2>err || fail 'the program with a changed host'
grep -Fq 'src/main.zig#clamp [refines]: mismatch' err || fail 'the counterexample of a changed host'
expect 1 status
grep -Fxq 'src/main.zig#clamp [refines]: stale' out || fail 'changed Zig host'
expect 0 sync
if grep -Fq "$host" src/_lean/facts.zig; then fail 'stale replacement'; fi

# Every type of the bridge, with functions of the host in another file that share the names of the generated functions.
cat >src/main.zig <<'ZIG'
const std = @import("std");
const leanfran = @import("leanfran");
const calc = @import("calc.zig");

pub const facts = leanfran.lean(@import("_lean/facts.zig"),
    \\@[noinline] def invert (x : Bool) : Bool := !x
    \\@[noinline] def less (x : Int8) (y : UInt64) (z : Bool) : Bool := x < 0 && y > 9 && z
    \\@[noinline] def sameI8 (x : Int8) : Int8 := x
    \\@[noinline] def sameI16 (x : Int16) : Int16 := x
    \\@[noinline] def sameI32 (x : Int32) : Int32 := x
    \\@[noinline] def sameI64 (x : Int64) : Int64 := x
    \\@[noinline] def sameU8 (x : UInt8) : UInt8 := x
    \\@[noinline] def sameU16 (x : UInt16) : UInt16 := x
    \\@[noinline] def sameU32 (x : UInt32) : UInt32 := x
    \\@[noinline] def sameU64 (x : UInt64) : UInt64 := x
    \\def callsInvert (x : Bool) : Bool := invert x
    \\def callsLess (x : Int8) (y : UInt64) (z : Bool) : Bool := less x y z
    \\def callsI8 (x : Int8) : Int8 := sameI8 x
    \\def callsI16 (x : Int16) : Int16 := sameI16 x
    \\def callsI32 (x : Int32) : Int32 := sameI32 x
    \\def callsI64 (x : Int64) : Int64 := sameI64 x
    \\def callsU8 (x : UInt8) : UInt8 := sameU8 x
    \\def callsU16 (x : UInt16) : UInt16 := sameU16 x
    \\def callsU32 (x : UInt32) : UInt32 := sameU32 x
    \\def callsU64 (x : UInt64) : UInt64 := sameU64 x
);

// leanfran:model refines=facts.invert
pub fn invert(x: bool) bool {
    return !x;
}

pub fn main(init: std.process.Init) !void {
    const cx: leanfran.Call = .{ .gpa = init.gpa };
    const eql = std.testing.expectEqual;
    for ([_]bool{ false, true }) |x| {
        try eql(invert(x), try facts.invert(cx, x));
        try eql(invert(x), try facts.callsInvert(cx, x));
        for ([_]i8{ -128, -1, 0, 127 }) |a| for ([_]u64{ 0, 9, 10, std.math.maxInt(u64) }) |b| {
            try eql(calc.less(a, b, x), try facts.callsLess(cx, a, b, x));
        };
    }
    inline for (.{ i8, i16, i32, i64, u8, u16, u32, u64 }, .{
        facts.callsI8, facts.callsI16, facts.callsI32, facts.callsI64,
        facts.callsU8, facts.callsU16, facts.callsU32, facts.callsU64,
    }) |T, call| {
        for ([_]T{ std.math.minInt(T), 0, 1, @bitCast(~@as(@Int(.unsigned, @bitSizeOf(T)), 0)), std.math.maxInt(T) }) |x| {
            try eql(x, try call(cx, x));
        }
    }
    if (!@import("_lean/leanfran_model_tests.zig").run(init.io, init.gpa)) return error.ModelTestsFailed;
}
ZIG
{
    printf '// leanfran:model refines=facts.less\npub fn less(x: i8, y: u64, z: bool) bool {\n    return x < 0 and y > 9 and z;\n}\n'
    for type in i8 i16 i32 i64 u8 u16 u32 u64; do
        printf '\n// leanfran:model refines=facts.same%s\npub fn same%s(x: %s) %s {\n    return x;\n}\n' \
            "$(tr a-z A-Z <<<"$type")" "$(tr a-z A-Z <<<"$type")" "$type" "$type"
    done
} >src/calc.zig
{
    printf 'import LeanZigModels\n'
    printf 'theorem LeanZigModel.src.main.invert.proof.refines : LeanZigModel.src.main.invert.obligation.refines := by\n'
    printf '  intro x; cases x <;> rfl\n'
    printf 'theorem LeanZigModel.src.calc.less.proof.refines : LeanZigModel.src.calc.less.obligation.refines := by\n'
    printf '  intro x y z; simp only [LeanZigModel.src.calc.less, _root_.less]; grind\n'
    for type in I8 I16 I32 I64 U8 U16 U32 U64; do
        printf 'theorem LeanZigModel.src.calc.same%s.proof.refines : LeanZigModel.src.calc.same%s.obligation.refines := by\n' "$type" "$type"
        printf '  intro x; rfl\n'
    done
} >lean/Proofs/Pricing.lean
expect 0 check --require proved
grep -Fq '@intFromBool(@import("../main.zig").invert(x_1 != 0))' src/_lean/facts.zig || fail 'missing replacement of invert'
[[ $(grep -c '@import("../calc.zig")\.' src/_lean/facts.zig) == 9 ]] || fail 'missing replacements of another file'
zig build run >out 2>err || fail 'the program with replaced functions of every type'

# A constant keeps its Lean code, although the function proves it.
cat >src/main.zig <<'ZIG'
const leanfran = @import("leanfran");

pub const facts = leanfran.lean(@import("_lean/facts.zig"),
    \\def zero : UInt32 := 0
);

// leanfran:model refines=facts.zero
pub fn zero() u32 {
    return 0;
}

pub fn main() void {}
ZIG
rm src/calc.zig
cat >lean/Proofs/Pricing.lean <<'LEAN'
import LeanZigModels
theorem LeanZigModel.src.main.zero.proof.refines : LeanZigModel.src.main.zero.obligation.refines := rfl
LEAN
expect 0 check --require proved
if grep -Fq '@import("../main.zig").zero' src/_lean/facts.zig; then fail 'replacement of a constant'; fi
zig build run >out 2>err || fail 'the program with a constant'

# A spec with other types, and one that its block does not have: each fails its own test, and the other tests run.
cat >src/main.zig <<'ZIG'
const std = @import("std");
const leanfran = @import("leanfran");

pub const facts = leanfran.lean(@import("_lean/facts.zig"),
    \\def wide (x : UInt32) : UInt32 := x
    \\def same (x : UInt8) : UInt8 := x
    \\def positive (x : UInt8) : Bool := x > 0
);

// leanfran:model refines=facts.wide
pub fn argument(x: u8) u8 {
    return x;
}

// leanfran:model refines=facts.gone
pub fn missing(x: u8) u8 {
    return x;
}

// leanfran:model refines=facts.same
pub fn valid(x: u8) u8 {
    return x;
}

// leanfran:model refines=facts.same requires=facts.positive
pub fn wrong(x: u8) u8 {
    return x - 1;
}

pub fn main(init: std.process.Init) !void {
    if (@import("_lean/leanfran_model_tests.zig").run(init.io, init.gpa)) return error.MissedErrors;
}
ZIG
rm lean/Proofs/Pricing.lean
"$leanfran" --lang zig check >out 2>err || true
grep -Fq 'the Lean block src/facts has no definition gone' err out || fail 'the message of a missing spec'
zig build run >out 2>err || fail 'the program with specs of other types'
cat >expected <<'TEXT'
src/main.zig#argument [refines]: the spec failed (seed 1, run 0)
  error: argument 1 has type u8, the spec expects u32
src/main.zig#missing [refines]: the spec failed (seed 1, run 0)
  error: the Lean block src/facts has no definition gone
src/main.zig#wrong [refines]: mismatch (seed 1, run 0)
  input: x=1
  expected: 1, got: 0
TEXT
diff -u expected err || fail 'the reports of specs of other types'
echo 'test-csimp.sh: zig passed'
exit 0
