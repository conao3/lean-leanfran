//! Every allocation of these functions fails once. The heap must free all memory, and the error
//! must reach the caller.

const std = @import("std");
const leanfran = @import("leanfran");
const support = @import("support.zig");
const rt = leanfran.rt;
const object = rt.object;
const testing = std.testing;
const V = rt.V;
const Heap = rt.Heap;
const Error = leanfran.Error;
const box = rt.box;

fn check(comptime func: fn (*Heap) Error!V) !void {
    const Local = struct {
        fn run(gpa: std.mem.Allocator) Error!void {
            var h: Heap = .init(.{ .gpa = gpa });
            defer h.deinit();
            const v = try func(&h);
            h.dec(v);
            h.checkLiveZero();
        }
    };
    try testing.checkAllAllocationFailures(testing.allocator, Local.run, .{});
}

fn makeTree(h: *Heap, depth: usize) Error!V {
    if (depth == 0) return rt.string.mk(h, "leaf");
    return object.ctor(h, 1, &.{ try makeTree(h, depth - 1), try makeTree(h, depth - 1) });
}

fn ctors(h: *Heap) Error!V {
    const wide = try object.lean_alloc_ctor(h, 0, 100, 0);
    for (0..100) |i| object.lean_ctor_set(wide, i, box(i));
    return object.ctor(h, 0, &.{ try makeTree(h, 10), wide });
}

fn arrays(h: *Heap) Error!V {
    var a = try rt.array.lean_mk_empty_array(h);
    for (0..200) |i| a = try rt.array.lean_array_push(h, a, try object.ctor(h, 0, &.{ box(i), box(0) }));
    object.lean_inc(a);
    var b = try rt.array.lean_array_push(h, a, box(0));
    b = try rt.array.lean_array_push(h, b, a);
    var bytes = try rt.array.mkBytes(h, "abc");
    for (0..1000) |_| bytes = try rt.array.lean_byte_array_push(h, bytes, 1);
    b = try rt.array.lean_array_push(h, b, bytes);
    return rt.array.lean_array_to_list(h, b);
}

fn strings(h: *Heap) Error!V {
    var s = try rt.string.mk(h, "");
    for (0..500) |_| s = try rt.string.lean_string_push(h, s, 0x3042);
    object.lean_inc(s);
    const t = try rt.string.lean_string_append(h, s, s);
    const list = try support.cons(h, s, try support.cons(h, t, box(0)));
    const joined = try rt.string.lean_string_intercalate(h, try rt.string.mk(h, ", "), list);
    return rt.string.lean_string_data(h, joined);
}

fn bigints(h: *Heap) Error!V {
    const b = rt.bigint;
    const e = box(5000);
    const p = try b.lean_nat_pow(h, box(7), e);
    const q = try b.lean_nat_pow(h, box(3), e);
    const m = try b.lean_nat_mul(h, p, q);
    const d = try b.lean_nat_div(h, m, q);
    const g = try b.lean_nat_gcd(h, m, p);
    const x = try b.lean_nat_lxor(h, d, g);
    h.dec(d);
    h.dec(g);
    const i = try b.lean_int_neg_succ_of_nat(h, q);
    const j = try b.lean_int_ediv(h, i, box(10));
    h.dec(i);
    const s = try b.lean_int_to_string(h, j);
    const n = try b.lean_nat_to_string(h, m);
    const back = try b.lean_cstr_to_nat(h, rt.string.bytes(n));
    std.debug.assert(b.lean_nat_dec_eq(back, m) == 1);
    h.dec(m);
    h.dec(n);
    return rt.array.mkArray(h, &.{ p, x, j, s, back });
}

fn join(h: *Heap, args: [*]const V) Error!V {
    return rt.array.mkArray(h, args[0..40]);
}

fn closures(h: *Heap) Error!V {
    var f = try rt.closure.lean_alloc_closure(h, join, 40, 0);
    for (0..39) |i| f = try rt.closure.lean_apply_1(h, f, try object.ctor(h, 0, &.{ box(i), box(0) }));
    object.lean_inc(f);
    const a = try rt.closure.lean_apply_1(h, f, box(0));
    const thunk = try rt.thunk.lean_mk_thunk(h, f);
    const b = try rt.thunk.lean_thunk_get_own(h, thunk);
    return rt.array.mkArray(h, &.{ a, b, thunk });
}

fn steps(h: *Heap) Error!V {
    var args: [100]V = undefined;
    for (&args, 0..) |*a, i| a.* = box(i);
    const Local = struct {
        fn step(heap: *Heap) Error!rt.Step {
            const n = heap.stepArgs().len;
            var next: [100]V = undefined;
            for (next[0 .. n - 1], 0..) |*a, i| a.* = box(i);
            if (n == 1) return .{ .done = try object.ctor(heap, 0, &.{ box(0), box(1) }) };
            return heap.tailCall(step, next[0 .. n - 1]);
        }
    };
    return h.runTrampoline(Local.step, &args);
}

test "constructors" {
    try check(ctors);
}
test "arrays" {
    try check(arrays);
}
test "strings" {
    try check(strings);
}
test "bigints" {
    try check(bigints);
}
test "closures and thunks" {
    try check(closures);
}
test "trampoline" {
    try check(steps);
}
