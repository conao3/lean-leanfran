//! `Thunk`. A persistent thunk is evaluated once for all threads, like a constant.

const std = @import("std");
const lf = @import("../leanfran.zig");
const value = @import("value.zig");
const object = @import("object.zig");
const heap = @import("heap.zig");
const closure = @import("closure.zig");
const string = @import("string.zig");

const Error = lf.Error;
const V = value.V;
const none = value.none;
const Heap = heap.Heap;
const Thunk = object.Thunk;

/// `Header.other` of a persistent thunk.
const State = enum(u8) {
    normal,
    evaluating,
    /// The closure slot holds the text of the panic, its path and its message with a NUL between.
    panicked,
    /// `panicked` without a value to go on with.
    failed,
};

fn alloc(h: *Heap, v: V, c: V) Error!V {
    const p = try h.alloc(@sizeOf(Thunk));
    object.setHeader(p, object.tag_thunk, 0, 0);
    const t = value.fromPtr(p);
    object.as(Thunk, t).value = v;
    object.as(Thunk, t).closure = c;
    return t;
}

/// `Thunk.mk`; consumes the closure.
pub fn lean_mk_thunk(h: *Heap, c: V) Error!V {
    return alloc(h, none, c);
}

/// `Thunk.pure`; consumes the value.
pub fn lean_thunk_pure(h: *Heap, v: V) Error!V {
    return alloc(h, v, none);
}

/// The value of the borrowed `t`, which `t` owns.
pub inline fn lean_thunk_get(h: *Heap, t: V) Error!V {
    const th = object.as(Thunk, t);
    if (th.header.rc != 0) return if (th.value != none) th.value else force(h, t);
    const v = @atomicLoad(V, &th.value, .acquire);
    if (v != none and th.header.other == @backingInt(State.normal)) return v;
    return forcePersistent(h, t, std.heap.page_allocator);
}

/// The value of the borrowed `t` as a new reference.
pub fn lean_thunk_get_own(h: *Heap, t: V) Error!V {
    const v = try lean_thunk_get(h, t);
    object.lean_inc(v);
    return v;
}

fn force(h: *Heap, t: V) Error!V {
    const th = object.as(Thunk, t);
    const c = th.closure;
    if (c == none) return h.internalPanic("a thunk depends on itself");
    th.closure = none;
    // The closure stays valid, so that a thunk whose evaluation fails can be forced again.
    object.lean_inc(c);
    const v = closure.lean_apply_1(h, c, value.box(0)) catch |err| {
        th.closure = c;
        return err;
    };
    th.value = v;
    h.dec(c);
    return v;
}

/// `lean_thunk_get` of a persistent thunk, with the allocator of the persistent heap.
pub fn forcePersistent(h: *Heap, t: V, gpa: std.mem.Allocator) Error!V {
    const cx: Context = .{ .t = t };
    if (@atomicLoad(V, &object.as(Thunk, t).value, .acquire) != none) return (try cx.lookup(h)).?;
    return heap.Once(Context).run(h, cx, gpa);
}

const Context = struct {
    t: V,

    fn state(cx: Context) State {
        return @fromBackingInt(@intCast(value.ptr(cx.t).other));
    }

    fn setState(cx: Context, s: State) void {
        value.ptr(cx.t).other = @backingInt(s);
    }

    pub fn eval(h: *Heap, cx: Context) Error!V {
        return closure.lean_apply_1(h, object.as(Thunk, cx.t).closure, value.box(0));
    }

    pub fn lookup(cx: Context, h: *Heap) Error!?V {
        const th = object.as(Thunk, cx.t);
        const v = @atomicLoad(V, &th.value, .acquire);
        if (v == none) {
            // Only the thread that evaluates the thunk gets here with the lock.
            if (cx.state() == .evaluating) return h.internalPanic("a thunk depends on itself");
            return null;
        }
        if (cx.state() == .normal) return v;
        const text = string.bytes(th.closure);
        const split = std.mem.findScalar(u8, text, 0).?;
        return try heap.replayPanic(h, text[0..split], text[split + 1 ..], if (cx.state() == .failed) none else v);
    }

    pub fn begin(cx: Context) void {
        cx.setState(.evaluating);
    }

    pub fn abandon(cx: Context) void {
        cx.setState(.normal);
    }

    pub fn store(cx: Context, gpa: std.mem.Allocator, r: heap.Evaluated) Error!void {
        const th = object.as(Thunk, cx.t);
        if (r.panicked) {
            var buf: [800]u8 = undefined;
            const text = std.fmt.bufPrint(&buf, "{s}\x00{s}", .{ r.diag.path(), r.diag.message() }) catch unreachable;
            th.closure = try heap.persistentString(gpa, text);
            cx.setState(if (r.value == none) .failed else .panicked);
        } else {
            th.closure = none;
            cx.setState(.normal);
        }
        @atomicStore(V, &th.value, if (r.value == none) value.box(0) else r.value, .release);
    }
};

test {
    std.testing.refAllDecls(@This());
}
