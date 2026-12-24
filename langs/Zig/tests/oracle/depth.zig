//! Deep recursion, long lists and constants that threads share.

const std = @import("std");
const lf = @import("leanfran");
const gen = @import("gen");
const rt = lf.rt;
const expectEqual = std.testing.expectEqual;

const Fn = @TypeOf(gen.raw.self);

/// `func(n)` on a heap of its own, with nothing left after a call that succeeds.
fn call(gpa: std.mem.Allocator, func: *const Fn, n: usize) lf.Error!usize {
    return callWith(.{ .gpa = gpa }, func, n);
}

fn callWith(cx: lf.Call, func: *const Fn, n: usize) lf.Error!usize {
    var h: rt.Heap = .init(cx);
    defer h.deinit();
    const r = try func(&h, rt.box(n));
    std.debug.assert(rt.isScalar(r));
    h.checkLiveZero();
    return rt.unbox(r);
}

const thread_count = 12;

fn sum(result: *lf.Error!usize, start: *std.atomic.Value(usize), k: usize) void {
    _ = start.fetchAdd(1, .acq_rel);
    while (start.load(.acquire) < thread_count) std.Thread.yield() catch {};
    result.* = call(std.heap.page_allocator, gen.raw.tableSum, k);
}

/// The call that uses up its stack fails, and the next one on the same thread works.
fn overflowAndRecover(gpa: std.mem.Allocator, func: *const Fn, expected: usize) !void {
    for (0..3) |_| {
        try std.testing.expectError(error.StackOverflow, call(gpa, func, 1_000_000));
        try expectEqual(expected, try call(gpa, func, 100));
    }
}

pub fn main(init: std.process.Init) !void {
    const gpa = init.gpa;
    const n = 100_000;
    // Tail calls take no stack, so the default budget is enough.
    try expectEqual(n, try call(gpa, gen.raw.self, n));
    try expectEqual(5 * n / 2, try call(gpa, gen.raw.mutualTail, n));
    try expectEqual(3 * n, try call(gpa, gen.raw.chain, n));
    try expectEqual(n, try call(gpa, gen.raw.cps, n));
    try expectEqual(1, try call(gpa, gen.raw.dropList, n));

    var start: std.atomic.Value(usize) = .init(0);
    var results: [thread_count]lf.Error!usize = undefined;
    var threads: [thread_count]std.Thread = undefined;
    for (&threads, &results, 0..) |*t, *r, k| t.* = try std.Thread.spawn(.{}, sum, .{ r, &start, k });
    for (threads) |t| t.join();
    for (results, 0..) |r, k| try expectEqual(n * (n - 1) / 2 * k + 4 * n, try r);

    const cases = .{
        .{ gen.raw.deepCall, 103 },
        .{ gen.raw.deepEven, 100 },
        .{ gen.raw.deepClosure, 99 * 50 + 100 },
        .{ gen.raw.mixedClosure, 100 + 50 },
    };
    inline for (cases) |case| {
        try overflowAndRecover(gpa, case[0], case[1]);
        try lf.callOnStack(1 << 20, overflowAndRecover, .{ gpa, case[0], case[1] });
        // More stack takes the same recursion further.
        _ = try lf.callOnStack(64 << 20, call, .{ gpa, case[0], 20_000 });
    }
    // A small budget counts for closures too, and those with tail calls only stay within it.
    const small: lf.Call = .{ .gpa = gpa, .stack_bytes = 32 << 10 };
    try expectEqual(n, try callWith(small, gen.raw.cps, n));
    try expectEqual(10 + 5, try callWith(small, gen.raw.mixedClosure, 10));
    for ([_]*const Fn{ gen.raw.deepClosure, gen.raw.mixedClosure }) |func| {
        try std.testing.expectError(error.StackOverflow, callWith(small, func, 500));
    }
    std.debug.print("depth: passed\n", .{});
}
