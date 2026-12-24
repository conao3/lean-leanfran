const std = @import("std");
const builtin = @import("builtin");
const leanfran = @import("leanfran");
const support = @import("support.zig");
const rt = leanfran.rt;
const object = rt.object;
const testing = std.testing;
const V = rt.V;
const Heap = rt.Heap;
const box = rt.box;

test "constructors keep their fields and scalars" {
    var h = support.heap();
    const s = support.str(&h, "field");
    const c = try object.lean_alloc_ctor(&h, 3, 2, 8 + 8 + 4 + 2 + 1);
    object.lean_ctor_set(c, 0, s);
    object.lean_ctor_set(c, 1, box(7));
    object.lean_ctor_set_usize(c, 2, 0xFFFF_FFFF_FFFF_FFFE);
    object.lean_ctor_set_float(c, 24, -1.5);
    object.lean_ctor_set_uint32(c, 32, 0xDEADBEEF);
    object.lean_ctor_set_uint16(c, 36, 0xABCD);
    object.lean_ctor_set_uint8(c, 38, 0xEF);
    try testing.expectEqual(3, object.lean_obj_tag(c));
    try testing.expectEqual(2, object.lean_ctor_num_objs(c));
    try testing.expectEqual(s, object.lean_ctor_get(c, 0));
    try testing.expectEqual(7, object.lean_unbox(object.lean_ctor_get(c, 1)));
    try testing.expectEqual(0xFFFF_FFFF_FFFF_FFFE, object.lean_ctor_get_usize(c, 2));
    try testing.expectEqual(-1.5, object.lean_ctor_get_float(c, 24));
    try testing.expectEqual(0xDEADBEEF, object.lean_ctor_get_uint32(c, 32));
    try testing.expectEqual(0xABCD, object.lean_ctor_get_uint16(c, 36));
    try testing.expectEqual(0xEF, object.lean_ctor_get_uint8(c, 38));
    // The layout of lean.h: a header of 8 bytes, the fields, then the scalars.
    const raw: [*]const u8 = @ptrCast(rt.value.ptr(c));
    try testing.expectEqual(0xDEADBEEF, std.mem.readInt(u32, raw[8 + 32 ..][0..4], .native));
    try testing.expectEqual(1, std.mem.readInt(i32, raw[0..4], .native));
    try testing.expectEqual(2, raw[6]);
    try testing.expectEqual(3, raw[7]);
    h.dec(c);
    try support.finish(&h);
}

test "boxed scalars" {
    var h = support.heap();
    const a = try object.lean_box_uint64(&h, std.math.maxInt(u64));
    const b = try object.lean_box_float(&h, -0.0);
    const c = try object.lean_box_float32(&h, 0.1);
    const d = object.lean_box_uint32(std.math.maxInt(u32));
    try testing.expectEqual(std.math.maxInt(u64), object.lean_unbox_uint64(a));
    try testing.expectEqual(1 << 63, @as(u64, @bitCast(object.lean_unbox_float(b))));
    try testing.expectEqual(@as(f32, 0.1), object.lean_unbox_float32(c));
    try testing.expectEqual(std.math.maxInt(u32), object.lean_unbox_uint32(d));
    for ([_]V{ a, b, c, d }) |v| h.dec(v);
    try support.finish(&h);
}

test "reset and reuse keep the memory of an exclusive object" {
    var h = support.heap();
    const s = support.str(&h, "x");
    object.lean_inc(s);
    const a = try object.ctor(&h, 1, &.{ s, box(1) });
    const mem = object.reset(&h, a);
    try testing.expectEqual(a, mem);
    try testing.expectEqual(1, rt.value.ptr(s).rc);
    const b = try object.reuse(&h, mem, 2, 2, 0);
    try testing.expectEqual(a, b);
    object.lean_ctor_set(b, 0, s);
    object.lean_ctor_set(b, 1, box(2));
    try testing.expectEqual(2, object.lean_obj_tag(b));

    // A shared object stays as it is, and `reuse` makes a new one.
    object.lean_inc(b);
    const shared = object.reset(&h, b);
    try testing.expect(rt.isScalar(shared));
    const c = try object.reuse(&h, shared, 1, 2, 0);
    try testing.expect(b != c);
    object.lean_ctor_set(c, 0, box(0));
    object.lean_ctor_set(c, 1, box(0));
    try testing.expectEqual(s, object.lean_ctor_get(b, 0));
    try testing.expectEqual(2, object.lean_unbox(object.lean_ctor_get(b, 1)));
    h.dec(b);
    h.dec(c);

    // Memory that is not reused is freed.
    const e = object.reset(&h, try object.ctor(&h, 0, &.{ support.str(&h, "y"), box(0) }));
    object.lean_dec(&h, e);
    try support.finish(&h);
}

test "freed blocks are used again" {
    var h = support.heap();
    const a = try object.ctor(&h, 0, &.{ box(1), box(2) });
    h.dec(a);
    const b = try object.ctor(&h, 0, &.{ box(3), box(4) });
    try testing.expectEqual(a, b);
    h.dec(b);
    try support.finish(&h);
}

const list_len = 1_000_000;

test "dec of a list with a million elements needs no stack" {
    var h = support.heap();
    var list = box(0);
    for (0..list_len) |i| list = try support.cons(&h, box(i), list);
    try testing.expectEqual(list_len, h.live);
    // A budget of 16 KiB would not hold a frame for each element.
    const entry = @frameAddress();
    h.dec(list);
    try testing.expectEqual(entry, @frameAddress());
    try support.finish(&h);
}

test "dec of a million objects that are linked by their first and last fields" {
    var h = support.heap();
    var left = box(0);
    for (0..list_len) |i| {
        const s = if (i % 1000 == 0) support.str(&h, "leaf") else box(i);
        left = if (i % 2 == 0) try object.ctor(&h, 0, &.{ left, s, box(0) }) else try object.ctor(&h, 0, &.{ box(0), s, left });
    }
    const SmallStack = struct {
        fn run(heap: *Heap, v: V) leanfran.Error!void {
            heap.dec(v);
        }
    };
    try leanfran.callOnStack(256 << 10, SmallStack.run, .{ &h, left });
    try support.finish(&h);
}

test "dec of nested arrays, closures, thunks and references" {
    const Local = struct {
        fn first(a: V, _: V) V {
            return a;
        }
    };
    var h = support.heap();
    var v = support.str(&h, "end");
    for (0..200_000) |i| v = switch (i % 5) {
        0 => try rt.array.mkArray(&h, &.{ box(1), v, box(2) }),
        1 => try rt.closure.mkClosure(&h, rt.closure.entry(Local.first), 2, &.{v}),
        2 => try rt.thunk.lean_thunk_pure(&h, v),
        3 => try rt.io.lean_st_mk_ref(&h, v),
        else => try object.ctor(&h, 0, &.{ v, box(0) }),
    };
    h.dec(try rt.thunk.lean_mk_thunk(&h, try rt.closure.mkClosure(&h, rt.closure.entry(Local.first), 2, &.{v})));
    try support.finish(&h);
}

test "a heap frees what a failed call leaves" {
    var h = support.heap();
    defer h.deinit();
    for (0..100) |i| {
        const s = support.str(&h, "left");
        _ = try rt.array.mkArray(&h, &.{ s, box(i) });
        _ = try rt.array.lean_mk_array(&h, box(100 * i), box(0));
    }
    try testing.expect(h.live > 0);
}

/// Recursion that is no tail call, with a frame of at least 256 bytes.
noinline fn deep(h: *Heap, n: usize) leanfran.Error!usize {
    try h.checkStack();
    var frame: [32]usize = @splat(n);
    std.mem.doNotOptimizeAway(&frame);
    if (n == 0) return 0;
    const r = try deep(h, n - 1);
    std.mem.doNotOptimizeAway(&frame);
    return r + @min(frame[n % 32], 1);
}

fn callDeep(gpa: std.mem.Allocator, n: usize) leanfran.Error!usize {
    var h: Heap = .init(.{ .gpa = gpa });
    defer h.deinit();
    return deep(&h, n);
}

test "a recursion that is too deep fails and the next call works" {
    const Both = struct {
        fn run(gpa: std.mem.Allocator) leanfran.Error!usize {
            if (callDeep(gpa, 100_000_000)) |_| return error.Invalid else |err| {
                if (err != error.StackOverflow) return err;
            }
            return callDeep(gpa, 100);
        }
    };
    try testing.expectEqual(100, try leanfran.callOnStack(1 << 20, Both.run, .{testing.allocator}));
    try testing.expectError(error.StackOverflow, leanfran.callOnStack(1 << 20, callDeep, .{ testing.allocator, 100_000_000 }));
    // The default budget of this thread.
    try testing.expectError(error.StackOverflow, callDeep(testing.allocator, 100_000_000));
    try testing.expectEqual(100, try callDeep(testing.allocator, 100));
}

test "callOnStack gives the calls a larger budget" {
    // 4000 frames of 256 bytes need more than the default budget of 384 KiB.
    try testing.expectError(error.StackOverflow, callDeep(testing.allocator, 4000));
    try testing.expectEqual(4000, try leanfran.callOnStack(16 << 20, callDeep, .{ testing.allocator, 4000 }));
    try testing.expectEqual(null, leanfran.tls_stack_limit);
}

/// The stack from this frame down to the limit of a new call.
fn budget(cx: leanfran.Call) leanfran.Error!usize {
    var h: Heap = .init(cx);
    defer h.deinit();
    if (leanfran.tls_stack_limit != h.stack_limit) return error.Invalid;
    return @frameAddress() -| h.stack_limit;
}

fn nothing() void {}

test "a stack that is not larger than the reserve" {
    const cx: leanfran.Call = .{ .gpa = testing.allocator };
    inline for (.{ 0, (128 << 10) - 1, 128 << 10 }) |size| {
        try testing.expectError(error.StackOverflow, leanfran.callOnStack(size, nothing, .{}));
    }
    try leanfran.callOnStack((128 << 10) + 1, nothing, .{});
    try testing.expect(try leanfran.callOnStack((128 << 10) + 1, budget, .{cx}) <= 1);
    const left = try leanfran.callOnStack(256 << 10, budget, .{cx});
    try testing.expect(left <= 128 << 10 and left > 120 << 10);
    try testing.expectError(error.StackOverflow, leanfran.callOnStack(256 << 10, callDeep, .{ testing.allocator, 4000 }));
    try testing.expectEqual(100, try leanfran.callOnStack(256 << 10, callDeep, .{ testing.allocator, 100 }));
}

test "a stack that is not a whole number of pages" {
    const cx: leanfran.Call = .{ .gpa = testing.allocator };
    inline for (.{ (256 << 10) - 1, (256 << 10) + 1 }) |size| {
        const left = try leanfran.callOnStack(size, budget, .{cx});
        try testing.expect(left <= size - (128 << 10) and left > 120 << 10);
        try testing.expectError(error.StackOverflow, leanfran.callOnStack(size, callDeep, .{ testing.allocator, 4000 }));
        try testing.expectEqual(100, try leanfran.callOnStack(size, callDeep, .{ testing.allocator, 100 }));
    }
}

test "a stack that no address space holds" {
    const max = std.math.maxInt(usize);
    inline for (.{ max, max - (64 << 10), (max >> 1) + 1, max >> 1 }) |size| {
        try testing.expectError(error.OutOfMemory, leanfran.callOnStack(size, nothing, .{}));
    }
}

/// Goes down 20 frames, and then starts a call that asks for more stack than is left.
noinline fn nestedCall(h: *Heap, n: usize, outer: usize) !void {
    var frame: [32]usize = @splat(n);
    std.mem.doNotOptimizeAway(&frame);
    if (n > 0) {
        try nestedCall(h, n - 1, outer);
    } else {
        for ([_]?usize{ null, 64 << 20 }) |stack_bytes| {
            var inner: Heap = .init(.{ .gpa = testing.allocator, .stack_bytes = stack_bytes });
            defer inner.deinit();
            try testing.expectEqual(outer, inner.stack_limit);
            try testing.expectError(error.StackOverflow, deep(&inner, 100_000_000));
        }
        // A smaller budget counts.
        var small: Heap = .init(.{ .gpa = testing.allocator, .stack_bytes = 4096 });
        try testing.expect(small.stack_limit > outer);
        small.deinit();
        try testing.expectEqual(outer, leanfran.tls_stack_limit.?);
    }
    std.mem.doNotOptimizeAway(&frame);
}

test "a call inside another one keeps its limit" {
    try testing.expectEqual(null, leanfran.tls_stack_limit);
    {
        var h: Heap = .init(.{ .gpa = testing.allocator, .stack_bytes = 96 << 10 });
        defer h.deinit();
        try nestedCall(&h, 20, h.stack_limit);
    }
    try testing.expectEqual(null, leanfran.tls_stack_limit);
}

test "panics follow the policy of the call" {
    var diag: leanfran.Diagnostics = .{};
    {
        var h: Heap = .init(.{ .gpa = testing.allocator, .diag = &diag });
        defer h.deinit();
        const msg = support.str(&h, "PANIC at f Main:3:4: index out of bounds");
        try testing.expectError(error.LeanPanic, rt.heap.lean_panic_fn(&h, box(1), msg));
        try testing.expectEqualStrings("f Main:3:4", diag.path());
        try testing.expectEqualStrings("index out of bounds", diag.message());
    }
    diag.clear();
    var h: Heap = .init(.{ .gpa = testing.allocator, .diag = &diag, .on_panic = .proceed });
    try testing.expectEqual(box(1), try rt.heap.lean_panic_fn(&h, box(1), support.str(&h, "first")));
    try testing.expectEqual(box(2), try rt.heap.lean_panic_fn(&h, box(2), support.str(&h, "second")));
    try testing.expectEqualStrings("first", diag.message());
    try testing.expectError(error.LeanPanic, rt.heap.lean_sorry(&h, 0));
    try testing.expectError(error.LeanPanic, @as(leanfran.Error!V, rt.heap.lean_internal_panic_unreachable(&h)));
    try testing.expectError(error.OutOfMemory, @as(leanfran.Error!V, rt.heap.lean_internal_panic_out_of_memory(&h)));
    try support.finish(&h);
}

/// Steps with 20 arguments, more than the fixed buffer has, and with 2.
fn countDown(h: *Heap) leanfran.Error!rt.Step {
    const args = h.stepArgs();
    const n = object.lean_unbox(args[0]);
    const total = object.lean_unbox(args[1]);
    if (n == 0) return .{ .done = box(total) };
    var next: [20]V = @splat(box(0));
    next[0] = box(n - 1);
    next[1] = box(total + n);
    return h.tailCall(countDown, next[0..if (n % 2 == 0) 20 else 2]);
}

test "the trampoline runs a million tail calls" {
    var h = support.heap();
    const r = try h.runTrampoline(countDown, &.{ box(1_000_000), box(0) });
    try testing.expectEqual(500_000_500_000, object.lean_unbox(r));
    try support.finish(&h);
}

test "ext finds the externs of all files" {
    try testing.expectEqual(3, rt.ext("lean_uint8_add")(1, 2));
    try testing.expectEqual(2.0, rt.ext("sqrt")(4.0));
}
