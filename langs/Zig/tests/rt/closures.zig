const std = @import("std");
const leanfran = @import("leanfran");
const support = @import("support.zig");
const rt = leanfran.rt;
const object = rt.object;
const closure = rt.closure;
const testing = std.testing;
const V = rt.V;
const Heap = rt.Heap;
const Error = leanfran.Error;
const box = rt.box;

fn digits3(a: V, b: V, c: V) V {
    return box(100 * object.lean_unbox(a) + 10 * object.lean_unbox(b) + object.lean_unbox(c));
}

/// Appends 20 strings, more arguments than the inline buffer has.
fn append20(h: *Heap, args: [*]const V) Error!V {
    var r = args[0];
    for (args[1..20]) |x| {
        r = try rt.string.lean_string_append(h, r, x);
        h.dec(x);
    }
    return r;
}

fn adder(h: *Heap, a: V) Error!V {
    return closure.mkClosure(h, closure.entry(digits3), 3, &.{ a, box(0) });
}

test "partial, exact and extra arguments" {
    var h = support.heap();
    const f = try closure.lean_alloc_closure(&h, closure.entry(digits3), 3, 0);
    object.lean_inc_n(f, 2);
    try testing.expectEqual(box(123), try closure.lean_apply_3(&h, f, box(1), box(2), box(3)));
    const g = try closure.lean_apply_1(&h, f, box(4));
    object.lean_inc(g);
    try testing.expectEqual(box(456), try closure.lean_apply_2(&h, g, box(5), box(6)));
    const k = try closure.lean_apply_1(&h, g, box(7));
    try testing.expectEqual(box(478), try closure.lean_apply_1(&h, k, box(8)));
    h.dec(f);
    // `adder` returns a closure, which takes the second argument.
    const outer = try closure.lean_alloc_closure(&h, closure.entry(adder), 1, 0);
    try testing.expectEqual(box(209), try closure.lean_apply_2(&h, outer, box(2), box(9)));
    // An erased function ignores its arguments.
    try testing.expectEqual(box(0), try closure.lean_apply_1(&h, box(0), support.str(&h, "dropped")));
    try support.finish(&h);
}

test "a closure with more than 16 arguments" {
    for ([_]usize{ 0, 1, 7, 16, 19 }) |split| {
        for ([_]bool{ false, true }) |shared| {
            var h = support.heap();
            const f = try closure.lean_alloc_closure(&h, append20, 20, 0);
            var args: [20]V = undefined;
            var expected: [20]u8 = undefined;
            for (&args, &expected, 'a'..) |*a, *e, c| {
                e.* = @intCast(c);
                a.* = support.str(&h, e[0..1]);
            }
            const g = if (split == 0) f else try closure.apply(&h, f, args[0..split]);
            if (shared) object.lean_inc(g);
            const r = try if (split == 0)
                closure.lean_apply_m(&h, g, 20, &args)
            else
                closure.lean_apply_n(&h, g, @intCast(20 - split), args[split..].ptr);
            try support.expectStr(&h, &expected, r);
            if (shared) h.dec(g);
            try support.finish(&h);
        }
    }
}

/// `loop n f acc`: `n` times `acc + 1`, then `f acc` as the last tail call.
fn loop(h: *Heap) Error!rt.Step {
    const args = h.stepArgs();
    const n = object.lean_unbox(args[0]);
    const f = args[1];
    const acc = args[2];
    if (n == 0) return closure.applyStep(h, f, &.{acc});
    return h.tailCall(loop, &.{ box(n - 1), f, box(object.lean_unbox(acc) + 1) });
}

test "step closures run in the trampoline" {
    var h = support.heap();
    // A chain of closures, each the last tail call of the one before.
    var f = try closure.mkClosure(&h, closure.entry(digits3), 3, &.{ box(0), box(0) });
    for (0..10_000) |_| {
        const g = try closure.allocStepClosure(&h, loop, 3, 2);
        closure.lean_closure_set(g, 0, box(10));
        closure.lean_closure_set(g, 1, f);
        f = g;
    }
    try testing.expectEqual(box(100_005), try closure.lean_apply_1(&h, f, box(5)));
    try support.finish(&h);
}

const Counter = struct {
    var runs: usize = 0;
    fn body(h: *Heap, s: V, _: V) Error!V {
        runs += 1;
        return rt.string.lean_string_push(h, s, '!');
    }
    fn failing(h: *Heap, s: V, unit: V) Error!V {
        if (runs == 0) {
            runs += 1;
            return error.StackOverflow;
        }
        return body(h, s, unit);
    }
};

test "a thunk runs once" {
    var h = support.heap();
    Counter.runs = 0;
    const t = try rt.thunk.lean_mk_thunk(&h, try closure.mkClosure(&h, closure.entry(Counter.body), 2, &.{support.str(&h, "v")}));
    const a = try rt.thunk.lean_thunk_get(&h, t);
    try testing.expectEqual(a, try rt.thunk.lean_thunk_get(&h, t));
    const own = try rt.thunk.lean_thunk_get_own(&h, t);
    try testing.expectEqual(1, Counter.runs);
    h.dec(t);
    try support.expectStr(&h, "v!", own);
    const p = try rt.thunk.lean_thunk_pure(&h, box(3));
    try testing.expectEqual(box(3), try rt.thunk.lean_thunk_get(&h, p));
    h.dec(p);
    try support.finish(&h);
}

test "a thunk that failed can be forced again" {
    var h = support.heap();
    defer h.deinit();
    Counter.runs = 0;
    const t = try rt.thunk.lean_mk_thunk(&h, try closure.mkClosure(&h, closure.entry(Counter.failing), 2, &.{support.str(&h, "v")}));
    try testing.expectError(error.StackOverflow, rt.thunk.lean_thunk_get(&h, t));
    try testing.expectEqualStrings("v!", rt.string.bytes(try rt.thunk.lean_thunk_get(&h, t)));
}
