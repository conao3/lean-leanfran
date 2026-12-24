//! Closures and their application. A closure owns its fixed arguments, and an application consumes
//! the closure and the arguments.

const std = @import("std");
const lf = @import("../leanfran.zig");
const value = @import("value.zig");
const object = @import("object.zig");
const heap = @import("heap.zig");

const Error = lf.Error;
const V = value.V;
const Heap = heap.Heap;
const Step = heap.Step;
const StepFn = heap.StepFn;
const Closure = object.Closure;

/// The function of a closure, which gets all its arguments as owned references. `entry` makes one
/// from a function with separate parameters.
pub const EntryFn = *const fn (h: *Heap, args: [*]const V) Error!V;

/// `Header.other` of a closure whose function is a `StepFn`.
const kind_step = 1;

/// Arguments that need no allocation.
const inline_args = 16;

/// `f` as the function of a closure. The parameters of `f` are a `*Heap`, which it may leave out,
/// and then values; it returns `V` or `Error!V`.
pub fn entry(comptime f: anytype) EntryFn {
    const Args = std.meta.ArgsTuple(@TypeOf(f));
    return struct {
        fn call(h: *Heap, args: [*]const V) Error!V {
            var all: Args = undefined;
            comptime var next = 0;
            inline for (0..all.len) |i| {
                if (@TypeOf(all[i]) == *Heap) {
                    all[i] = h;
                } else {
                    all[i] = args[next];
                    next += 1;
                }
            }
            return @call(.auto, f, all);
        }
    }.call;
}

fn alloc(h: *Heap, fun: *const anyopaque, kind: u8, arity: u16, num_fixed: u16) Error!V {
    std.debug.assert(num_fixed < arity);
    const p = try h.alloc(@sizeOf(Closure) + 8 * @as(usize, arity));
    object.setHeader(p, object.tag_closure, kind, 0);
    const v = value.fromPtr(p);
    const c = object.as(Closure, v);
    c.fun = fun;
    c.arity = arity;
    c.num_fixed = num_fixed;
    return v;
}

/// A closure whose `num_fixed` arguments the caller must set before the next allocation or `dec`.
pub fn lean_alloc_closure(h: *Heap, fun: EntryFn, arity: u16, num_fixed: u16) Error!V {
    return alloc(h, @ptrCast(fun), 0, arity, num_fixed);
}

/// `lean_alloc_closure` for a function that ends in tail calls.
pub fn allocStepClosure(h: *Heap, fun: StepFn, arity: u16, num_fixed: u16) Error!V {
    return alloc(h, @ptrCast(fun), kind_step, arity, num_fixed);
}

/// A closure with the owned arguments `fixed`.
pub fn mkClosure(h: *Heap, fun: EntryFn, arity: u16, fixed: []const V) Error!V {
    const v = try lean_alloc_closure(h, fun, arity, @intCast(fixed.len));
    @memcpy(object.tail(Closure, v)[0..fixed.len], fixed);
    return v;
}

pub inline fn lean_closure_get(v: V, i: usize) V {
    std.debug.assert(i < object.as(Closure, v).num_fixed);
    return object.tail(Closure, v)[i];
}

pub inline fn lean_closure_set(v: V, i: usize, x: V) void {
    std.debug.assert(i < object.as(Closure, v).num_fixed);
    object.tail(Closure, v)[i] = x;
}

/// Moves the fixed arguments of the owned `f` to `out` and drops `f`.
fn takeFixed(h: *Heap, f: V, out: []V) void {
    @memcpy(out, object.tail(Closure, f)[0..out.len]);
    if (object.isExclusive(f)) {
        h.free(value.ptr(f));
    } else {
        for (out) |x| object.lean_inc(x);
        h.dec(f);
    }
}

fn addArgs(h: *Heap, f: V, args: []const V) Error!V {
    const c = object.as(Closure, f);
    const fixed = c.num_fixed;
    const r = try alloc(h, c.fun, c.header.other, c.arity, @intCast(fixed + args.len));
    const slots = object.tail(Closure, r);
    takeFixed(h, f, slots[0..fixed]);
    @memcpy(slots[fixed..][0..args.len], args);
    return r;
}

/// Calls `f` with exactly the arguments that it still needs.
fn callFull(h: *Heap, f: V, args: []const V) Error!V {
    const c = object.as(Closure, f);
    const fixed = c.num_fixed;
    if (c.header.other == kind_step) return h.finishSteps(try stepFull(h, f, args));
    try h.checkStack();
    const fun: EntryFn = @ptrCast(@alignCast(c.fun));
    const total = fixed + args.len;
    if (total <= inline_args) {
        var all: [inline_args]V = undefined;
        takeFixed(h, f, all[0..fixed]);
        @memcpy(all[fixed..total], args);
        return fun(h, &all);
    }
    const all = try h.gpa.alloc(V, total);
    defer h.gpa.free(all);
    takeFixed(h, f, all[0..fixed]);
    @memcpy(all[fixed..], args);
    return fun(h, all.ptr);
}

/// The first step of `f`. It checks the stack, because a step function that calls a closure which
/// is no tail call starts a trampoline inside that of its caller.
fn stepFull(h: *Heap, f: V, args: []const V) Error!Step {
    try h.checkStack();
    const c = object.as(Closure, f);
    const fixed = c.num_fixed;
    const fun: StepFn = @ptrCast(@alignCast(c.fun));
    const all = try h.stepBuffer(fixed + args.len);
    takeFixed(h, f, all[0..fixed]);
    @memcpy(all[fixed..], args);
    return .{ .call = fun };
}

/// Applies the owned `f` to the owned `args`. Too few arguments make a new closure, and the result
/// of a call takes the arguments that are left over.
pub fn apply(h: *Heap, f: V, args: []const V) Error!V {
    return h.finishSteps(try applyStep(h, f, args));
}

/// `apply` as the tail call of a step. The last call runs in the trampoline of the caller if the
/// closure has a `StepFn`. `args` must not be the arguments of the running step.
pub fn applyStep(h: *Heap, f: V, args: []const V) Error!Step {
    var fun = f;
    var rest = args;
    while (true) {
        if (value.isScalar(fun)) {
            // An erased proof takes any arguments.
            for (rest) |x| h.dec(x);
            return .{ .done = fun };
        }
        const c = object.as(Closure, fun);
        std.debug.assert(c.header.tag == object.tag_closure);
        const missing = c.arity - c.num_fixed;
        if (rest.len < missing) return .{ .done = try addArgs(h, fun, rest) };
        if (rest.len == missing and c.header.other == kind_step) return stepFull(h, fun, rest);
        fun = try callFull(h, fun, rest[0..missing]);
        rest = rest[missing..];
        if (rest.len == 0) return .{ .done = fun };
    }
}

pub fn lean_apply_n(h: *Heap, f: V, n: usize, args: [*]const V) Error!V {
    return apply(h, f, args[0..n]);
}

/// `lean_apply_n` for more than 16 arguments.
pub fn lean_apply_m(h: *Heap, f: V, n: usize, args: [*]const V) Error!V {
    return apply(h, f, args[0..n]);
}

pub fn lean_apply_1(h: *Heap, f: V, a1: V) Error!V {
    return apply(h, f, &.{a1});
}

pub fn lean_apply_2(h: *Heap, f: V, a1: V, a2: V) Error!V {
    return apply(h, f, &.{ a1, a2 });
}

pub fn lean_apply_3(h: *Heap, f: V, a1: V, a2: V, a3: V) Error!V {
    return apply(h, f, &.{ a1, a2, a3 });
}

pub fn lean_apply_4(h: *Heap, f: V, a1: V, a2: V, a3: V, a4: V) Error!V {
    return apply(h, f, &.{ a1, a2, a3, a4 });
}

pub fn lean_apply_5(h: *Heap, f: V, a1: V, a2: V, a3: V, a4: V, a5: V) Error!V {
    return apply(h, f, &.{ a1, a2, a3, a4, a5 });
}

pub fn lean_apply_6(h: *Heap, f: V, a1: V, a2: V, a3: V, a4: V, a5: V, a6: V) Error!V {
    return apply(h, f, &.{ a1, a2, a3, a4, a5, a6 });
}

pub fn lean_apply_7(h: *Heap, f: V, a1: V, a2: V, a3: V, a4: V, a5: V, a6: V, a7: V) Error!V {
    return apply(h, f, &.{ a1, a2, a3, a4, a5, a6, a7 });
}

pub fn lean_apply_8(h: *Heap, f: V, a1: V, a2: V, a3: V, a4: V, a5: V, a6: V, a7: V, a8: V) Error!V {
    return apply(h, f, &.{ a1, a2, a3, a4, a5, a6, a7, a8 });
}

pub fn lean_apply_9(h: *Heap, f: V, a1: V, a2: V, a3: V, a4: V, a5: V, a6: V, a7: V, a8: V, a9: V) Error!V {
    return apply(h, f, &.{ a1, a2, a3, a4, a5, a6, a7, a8, a9 });
}

pub fn lean_apply_10(h: *Heap, f: V, a1: V, a2: V, a3: V, a4: V, a5: V, a6: V, a7: V, a8: V, a9: V, a10: V) Error!V {
    return apply(h, f, &.{ a1, a2, a3, a4, a5, a6, a7, a8, a9, a10 });
}

pub fn lean_apply_11(h: *Heap, f: V, a1: V, a2: V, a3: V, a4: V, a5: V, a6: V, a7: V, a8: V, a9: V, a10: V, a11: V) Error!V {
    return apply(h, f, &.{ a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11 });
}

pub fn lean_apply_12(h: *Heap, f: V, a1: V, a2: V, a3: V, a4: V, a5: V, a6: V, a7: V, a8: V, a9: V, a10: V, a11: V, a12: V) Error!V {
    return apply(h, f, &.{ a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12 });
}

pub fn lean_apply_13(h: *Heap, f: V, a1: V, a2: V, a3: V, a4: V, a5: V, a6: V, a7: V, a8: V, a9: V, a10: V, a11: V, a12: V, a13: V) Error!V {
    return apply(h, f, &.{ a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13 });
}

pub fn lean_apply_14(h: *Heap, f: V, a1: V, a2: V, a3: V, a4: V, a5: V, a6: V, a7: V, a8: V, a9: V, a10: V, a11: V, a12: V, a13: V, a14: V) Error!V {
    return apply(h, f, &.{ a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14 });
}

pub fn lean_apply_15(h: *Heap, f: V, a1: V, a2: V, a3: V, a4: V, a5: V, a6: V, a7: V, a8: V, a9: V, a10: V, a11: V, a12: V, a13: V, a14: V, a15: V) Error!V {
    return apply(h, f, &.{ a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15 });
}

pub fn lean_apply_16(h: *Heap, f: V, a1: V, a2: V, a3: V, a4: V, a5: V, a6: V, a7: V, a8: V, a9: V, a10: V, a11: V, a12: V, a13: V, a14: V, a15: V, a16: V) Error!V {
    return apply(h, f, &.{ a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16 });
}

test {
    std.testing.refAllDecls(@This());
}
