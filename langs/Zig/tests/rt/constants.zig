//! Constants and persistent thunks, which outlive a call and are shared by threads. Their memory
//! never comes from `std.testing.allocator`, which frees everything at the end of a test.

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

const thread_count = 12;
const page_allocator = std.heap.page_allocator;

/// Runs `func(result, start)` on 12 threads, which wait for each other at `start`.
fn onThreads(comptime func: fn (*Error!V, *std.atomic.Value(usize)) void) ![thread_count]Error!V {
    var results: [thread_count]Error!V = undefined;
    var start: std.atomic.Value(usize) = .init(0);
    var threads: [thread_count]std.Thread = undefined;
    for (&threads, &results) |*t, *r| t.* = try std.Thread.spawn(.{}, func, .{ r, &start });
    for (threads) |t| t.join();
    return results;
}

fn meet(start: *std.atomic.Value(usize)) void {
    _ = start.fetchAdd(1, .acq_rel);
    while (start.load(.acquire) < thread_count) std.Thread.yield() catch {};
}

const Shared = struct {
    var runs: std.atomic.Value(usize) = .init(0);
    var inner: rt.Lazy = .{};
    var outer: rt.Lazy = .{};

    fn initInner(h: *Heap) Error!V {
        _ = runs.fetchAdd(1, .monotonic);
        var list = box(0);
        for (0..1000) |i| list = try support.cons(h, try rt.string.mk(h, "item"), try support.cons(h, box(i), list));
        return list;
    }

    // Takes the lock of the constants again on the same thread.
    fn initOuter(h: *Heap) Error!V {
        _ = runs.fetchAdd(1, .monotonic);
        const list = try inner.getOrInit(h, initInner);
        object.lean_inc(list);
        return object.ctor(h, 0, &.{ list, box(5) });
    }

    fn run(result: *Error!V, start: *std.atomic.Value(usize)) void {
        var h: Heap = .init(.{ .gpa = page_allocator });
        defer h.deinit();
        meet(start);
        result.* = outer.getOrInit(&h, initOuter);
        const v = result.* catch return;
        // The counts of a persistent object do not change.
        for (0..1000) |_| {
            object.lean_inc(v);
            h.dec(v);
        }
    }
};

test "12 threads initialize a constant once" {
    const results = try onThreads(Shared.run);
    const v = try results[0];
    for (results) |r| try testing.expectEqual(v, try r);
    try testing.expectEqual(2, Shared.runs.load(.monotonic));
    try testing.expectEqual(0, rt.value.ptr(v).rc);
    try testing.expect(!object.isExclusive(v));
    var n: usize = 0;
    var l = object.lean_ctor_get(v, 0);
    while (!rt.isScalar(l)) : (l = object.lean_ctor_get(l, 1)) {
        try testing.expectEqual(0, rt.value.ptr(l).rc);
        n += 1;
    }
    try testing.expectEqual(2000, n);
}

const Forced = struct {
    var runs: std.atomic.Value(usize) = .init(0);
    var constant: rt.Lazy = .{};

    fn body(h: *Heap, prefix: V, _: V) Error!V {
        _ = runs.fetchAdd(1, .monotonic);
        return rt.string.lean_string_append(h, prefix, try rt.string.mk(h, " forced"));
    }

    fn init(h: *Heap) Error!V {
        const f = try rt.closure.mkClosure(h, rt.closure.entry(body), 2, &.{try rt.string.mk(h, "thunk")});
        return rt.thunk.lean_mk_thunk(h, f);
    }

    fn run(result: *Error!V, start: *std.atomic.Value(usize)) void {
        var h: Heap = .init(.{ .gpa = page_allocator });
        defer h.deinit();
        const t = constant.getOrInit(&h, init) catch |err| {
            result.* = err;
            _ = start.fetchAdd(1, .acq_rel);
            return;
        };
        meet(start);
        result.* = rt.thunk.lean_thunk_get_own(&h, t);
    }
};

test "12 threads force a persistent thunk once" {
    const results = try onThreads(Forced.run);
    const v = try results[0];
    for (results) |r| try testing.expectEqual(v, try r);
    try testing.expectEqual(1, Forced.runs.load(.monotonic));
    try testing.expectEqual(0, rt.value.ptr(v).rc);
    try testing.expectEqualStrings("thunk forced", rt.string.bytes(v));
}

fn self(h: *Heap) Error!V {
    return cyclic.getOrInit(h, self);
}
var cyclic: rt.Lazy = .{};

test "a constant that depends on itself panics" {
    var diag: leanfran.Diagnostics = .{};
    var h: Heap = .init(.{ .gpa = testing.allocator, .diag = &diag });
    defer h.deinit();
    for (0..2) |_| {
        diag.clear();
        h.panicked = false;
        try testing.expectError(error.LeanPanic, cyclic.getOrInit(&h, self));
        try testing.expectEqualStrings("a constant depends on itself", diag.message());
    }
}

test "every call gets the panic of a constant" {
    const Local = struct {
        var constant: rt.Lazy = .{};
        fn init(h: *Heap) Error!V {
            return rt.heap.lean_panic_fn(h, try rt.string.mk(h, "default"), try rt.string.mk(h, "PANIC at c M:1:2: bad"));
        }
    };
    for (0..2) |_| {
        for ([_]leanfran.OnPanic{ .fail, .proceed }) |policy| {
            var diag: leanfran.Diagnostics = .{};
            var h: Heap = .init(.{ .gpa = testing.allocator, .diag = &diag, .on_panic = policy });
            const r = Local.constant.getOrInit(&h, Local.init);
            if (policy == .fail) {
                try testing.expectError(error.LeanPanic, r);
            } else {
                try testing.expectEqualStrings("default", rt.string.bytes(try r));
            }
            try testing.expectEqualStrings("c M:1:2", diag.path());
            try testing.expectEqualStrings("bad", diag.message());
            try support.finish(&h);
        }
    }
}

const Flaky = struct {
    var fail: bool = true;

    fn initMemory(h: *Heap) Error!V {
        const s = try rt.string.mk(h, "ready");
        if (fail) return error.OutOfMemory;
        return object.ctor(h, 0, &.{s});
    }

    fn initStack(h: *Heap) Error!V {
        const s = try rt.string.mk(h, "ready");
        if (fail) return error.StackOverflow;
        return s;
    }
};

test "a failed evaluation frees its heap and runs again" {
    var h = support.heap();
    // The failures use the testing allocator, which would report what they leave.
    Flaky.fail = true;
    var a: rt.Lazy = .{};
    var b: rt.Lazy = .{};
    try testing.expectError(error.OutOfMemory, a.getOrInitSlow(&h, Flaky.initMemory, testing.allocator));
    try testing.expectError(error.StackOverflow, b.getOrInitSlow(&h, Flaky.initStack, testing.allocator));
    Flaky.fail = false;
    try testing.expectEqualStrings("ready", rt.string.bytes(object.lean_ctor_get(try a.getOrInit(&h, Flaky.initMemory), 0)));
    try testing.expectEqualStrings("ready", rt.string.bytes(try b.getOrInit(&h, Flaky.initStack)));
    try support.finish(&h);
}

/// A constant whose evaluation calls a function of the host, which starts a call of its own.
const Reentrant = struct {
    var inner: rt.Lazy = .{};
    var outer: rt.Lazy = .{};

    fn initInner(h: *Heap) Error!V {
        return rt.string.mk(h, "inner");
    }

    fn host() Error!usize {
        var h: Heap = .init(.{ .gpa = page_allocator });
        defer h.deinit();
        return rt.string.bytes(try inner.getOrInit(&h, initInner)).len;
    }

    fn initOuter(_: *Heap) Error!V {
        return box(try host());
    }
};

test "a constant may start another call that needs a constant" {
    var h = support.heap();
    try testing.expectEqual(box(5), try Reentrant.outer.getOrInit(&h, Reentrant.initOuter));
    // The lock is free again for other threads.
    const thread = try std.Thread.spawn(.{}, struct {
        fn run() void {
            var other: rt.Lazy = .{};
            var g: Heap = .init(.{ .gpa = page_allocator });
            defer g.deinit();
            _ = other.getOrInit(&g, Reentrant.initInner) catch unreachable;
        }
    }.run, .{});
    thread.join();
    try support.finish(&h);
}

const Panicking = struct {
    fn proceeds(h: *Heap, _: V) Error!V {
        var list = box(0);
        for (0..300) |i| list = try support.cons(h, try rt.string.mk(h, "item"), try support.cons(h, box(i), list));
        return rt.heap.lean_panic_fn(h, list, try rt.string.mk(h, "PANIC at t M:1:2: bad"));
    }

    fn fails(h: *Heap, _: V) Error!V {
        _ = try rt.string.mk(h, "left");
        return h.internalPanic("no value");
    }
};

test "a persistent thunk that panics fails at every allocation without a leak" {
    inline for (.{ Panicking.proceeds, Panicking.fails }) |body| {
        var diag: leanfran.Diagnostics = .{};
        var h: Heap = .init(.{ .gpa = testing.allocator, .diag = &diag, .on_panic = .proceed });
        const t = try rt.thunk.lean_mk_thunk(&h, try rt.closure.mkClosure(&h, rt.closure.entry(body), 1, &.{}));
        try h.markPersistent(t);
        // The arena stands for the memory that stays after the last run.
        var arena: std.heap.ArenaAllocator = .init(testing.allocator);
        defer arena.deinit();
        var n: usize = 0;
        while (true) : (n += 1) {
            var failing: std.testing.FailingAllocator = .init(arena.allocator(), .{ .fail_index = n });
            const r = rt.thunk.forcePersistent(&h, t, failing.allocator());
            if (r) |v| {
                try testing.expect(body == Panicking.proceeds);
                try testing.expectEqual(1, object.lean_obj_tag(v));
                break;
            } else |err| if (err == error.LeanPanic) {
                try testing.expect(body == Panicking.fails);
                break;
            } else try testing.expectEqual(error.OutOfMemory, err);
            try testing.expect(failing.has_induced_failure);
            try testing.expectEqual(failing.allocated_bytes, failing.freed_bytes);
        }
        // The heap, the list of objects to mark and the text of the panic.
        try testing.expect(n >= 2);
        try testing.expectEqualStrings(if (body == Panicking.proceeds) "bad" else "no value", diag.message());
        h.deinit();
    }
}

test "a constant fails at every allocation without a leak" {
    var h = support.heap();
    var n: usize = 0;
    while (true) : (n += 1) {
        var lazy: rt.Lazy = .{};
        // The arena stands for the memory that stays, and frees it here.
        var failing: std.testing.FailingAllocator = .init(testing.allocator, .{ .fail_index = n });
        if (lazy.getOrInitSlow(&h, Shared.initInner, failing.allocator())) |_| {
            unreachable;
        } else |err| try testing.expectEqual(error.OutOfMemory, err);
        try testing.expectEqual(failing.allocated_bytes, failing.freed_bytes);
        if (n == 3) break;
    }
    try support.finish(&h);
}
