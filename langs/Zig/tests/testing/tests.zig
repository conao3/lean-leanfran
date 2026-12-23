//! Tests of `leanfran_testing`. The reports go to a buffer instead of the standard error output.

const std = @import("std");
const lf = @import("leanfran");
const lt = @import("leanfran_testing");
const testing = std.testing;
const Call = lf.Call;
const Error = lf.Error;

fn expectReport(
    config: lt.Config,
    comptime params: []const []const u8,
    comptime host: anytype,
    comptime contract: anytype,
    expected: []const u8,
) !void {
    var out: std.Io.Writer.Allocating = .init(testing.allocator);
    defer out.deinit();
    var t: lt.Tester = .{ .gpa = testing.allocator, .config = config, .out = &out.writer };
    try testing.expectEqual(expected.len == 0, t.checkFn("f", params, host, contract));
    // The run of the first failure depends on the random inputs, so most tests leave it out.
    const report = out.written();
    if (std.mem.find(u8, expected, "run ") == null) {
        if (std.mem.find(u8, report, ", run ")) |at| {
            const end = std.mem.findPos(u8, report, at, ")").?;
            const without = try std.mem.concat(testing.allocator, u8, &.{ report[0..at], report[end..] });
            defer testing.allocator.free(without);
            return testing.expectEqualStrings(expected, without);
        }
    }
    try testing.expectEqualStrings(expected, report);
    if (expected.len == 0) try t.finish() else try testing.expectError(error.ModelFailed, t.finish());
}

// 1000 is not a boundary case, so only the search for a smaller input can find 1002.

fn even(_: Call, x: i32) Error!bool {
    return @rem(x, 2) == 0;
}

fn next(_: Call, x: i32) Error!i32 {
    return x +% 1;
}

fn wrongAbove(x: i32) i32 {
    return if (x > 1000) 7 else x +% 1;
}

fn panicsAbove(x: i32) i32 {
    if (x > 1000) @panic("bad function");
    return x +% 1;
}

fn overflows(x: i32) i32 {
    return x + 1;
}

fn wrongBelow(x: i32) i32 {
    return if (x < -1000) 7 else x +% 1;
}

test "a mismatch shrinks over inputs without the precondition" {
    try expectReport(.{}, &.{"x"}, wrongAbove, .{ .requires = even, .refines = next },
        \\f [refines]: mismatch (seed 1)
        \\  input: x=1002
        \\  expected: 1003, got: 7
        \\
    );
    try expectReport(.{}, &.{"x"}, wrongBelow, .{ .requires = even, .refines = next },
        \\f [refines]: mismatch (seed 1)
        \\  input: x=-1002
        \\  expected: -1001, got: 7
        \\
    );
}

test "a panic of the function shrinks in processes of its own" {
    for ([_]u64{ 1, 2, 3 }) |seed| {
        const expected = try std.fmt.allocPrint(testing.allocator,
            \\f [refines]: mismatch (seed {d})
            \\  input: x=1002
            \\  expected: 1003, got: failed: bad function
            \\
        , .{seed});
        defer testing.allocator.free(expected);
        try expectReport(.{ .seed = seed }, &.{"x"}, panicsAbove, .{ .requires = even, .refines = next }, expected);
    }
}

test "a safety check" {
    try expectReport(.{}, &.{"x"}, overflows, .{ .refines = next },
        \\f [refines]: mismatch (seed 1)
        \\  input: x=2147483647
        \\  expected: -2147483648, got: failed: integer overflow
        \\
    );
}

fn aborts(x: u8) u8 {
    if (x > 9) std.process.abort();
    return x;
}

fn exits(x: u8) u8 {
    if (x > 9) std.process.exit(0);
    return x;
}

fn hangs(x: u8) u8 {
    var y: u8 = x;
    while (x > 9) std.mem.doNotOptimizeAway(&y);
    return y;
}

fn fails(x: u8) error{Bad}!u8 {
    return if (x > 9) error.Bad else x;
}

fn sameByte(_: Call, x: u8) Error!u8 {
    return x;
}

fn anyByte(_: Call, _: u8, _: u8) Error!bool {
    return true;
}

test "other ends of the function" {
    try expectReport(.{}, &.{"x"}, aborts, .{ .refines = sameByte },
        \\f [refines]: mismatch (seed 1)
        \\  input: x=10
        \\  expected: 10, got: failed: trap (signal 6)
        \\
    );
    try expectReport(.{}, &.{"x"}, exits, .{ .refines = sameByte },
        \\f [refines]: mismatch (seed 1)
        \\  input: x=10
        \\  expected: 10, got: failed: exit with status 0
        \\
    );
    try expectReport(.{}, &.{"x"}, fails, .{ .refines = sameByte },
        \\f [refines]: mismatch (seed 1)
        \\  input: x=10
        \\  expected: 10, got: failed: error.Bad
        \\
    );
    try expectReport(.{}, &.{"x"}, fails, .{ .ensures = .{lt.Ensure("any", "anyByte", anyByte)} },
        \\f [any]: host failed (seed 1)
        \\  input: x=10
        \\  got: failed: error.Bad
        \\
    );
    // The search stops after three processes without an answer.
    var out: std.Io.Writer.Allocating = .init(testing.allocator);
    defer out.deinit();
    var t: lt.Tester = .{ .gpa = testing.allocator, .config = .{ .timeout_ms = 300 }, .out = &out.writer };
    try testing.expect(!t.checkFn("f", &.{"x"}, hangs, .{ .refines = sameByte }));
    try testing.expect(std.mem.endsWith(u8, out.written(), "got: failed: no answer in 300 ms\n"));
}

fn prints(x: u8) u8 {
    // More than a pipe holds, on both streams.
    var threaded: std.Io.Threaded = .init_single_threaded;
    const line: [1024]u8 = @splat('x');
    std.Io.File.stdout().writeStreamingAll(threaded.io(), &line) catch @panic("stdout");
    std.debug.print("{s}\n", .{&line});
    return x;
}

test "the output of the function does not reach the test runner" {
    try expectReport(.{}, &.{"x"}, prints, .{ .refines = sameByte }, "");
}

fn panicSpec(cx: Call, x: u8) Error!u8 {
    if (x <= 9) return x;
    cx.diag.?.set("spec 1:2", "bad specification");
    return error.LeanPanic;
}

fn prefixedSpec(cx: Call, x: u8) Error!bool {
    if (x <= 9) return true;
    cx.diag.?.set("", "PANIC at spec 1:2: bad specification");
    return error.LeanPanic;
}

fn overflowSpec(_: Call, _: u8, r: u8) Error!bool {
    return if (r > 9) error.StackOverflow else true;
}

fn same(x: u8) u8 {
    return x;
}

test "a failure of the spec" {
    try expectReport(.{}, &.{"x"}, same, .{ .refines = panicSpec },
        \\f [refines]: the spec failed (seed 1)
        \\  input: x=10
        \\  error: panic: bad specification
        \\
    );
    try expectReport(.{}, &.{"x"}, same, .{ .requires = prefixedSpec, .refines = sameByte },
        \\f [requires]: the spec failed (seed 1)
        \\  input: x=10
        \\  error: panic: bad specification
        \\
    );
    try expectReport(.{}, &.{"x"}, same, .{ .ensures = .{lt.Ensure("low", "low", overflowSpec)} },
        \\f [low]: the spec failed (seed 1)
        \\  input: x=10
        \\  error: StackOverflow
        \\
    );
}

fn no(_: Call, _: u8, _: u8) Error!bool {
    return false;
}

fn small(_: Call, _: u8, r: u8) Error!bool {
    return r <= 9;
}

fn large(_: Call, _: u8, r: u8) Error!bool {
    return r < 3 or r > 9;
}

fn never(_: Call, _: u8) Error!bool {
    return false;
}

test "postconditions run in the order of their declaration" {
    try expectReport(.{}, &.{"x"}, same, .{ .ensures = .{ lt.Ensure("z_last", "zLast", no), lt.Ensure("a_first", "aFirst", no) } },
        \\f [z_last]: zLast does not hold (seed 1, run 0)
        \\  input: x=0
        \\  got: 0
        \\
    );
    // The smaller inputs fail too, but for the other postcondition.
    try expectReport(.{}, &.{"x"}, same, .{ .ensures = .{ lt.Ensure("low", "small", small), lt.Ensure("large", "large", large) } },
        \\f [low]: small does not hold (seed 1)
        \\  input: x=10
        \\  got: 10
        \\
    );
}

test "a precondition that never holds" {
    try expectReport(.{ .runs = 5, .max_discards_factor = 3 }, &.{"x"}, same, .{ .requires = never, .refines = sameByte },
        \\f [requires]: too many discarded inputs (seed 1, run 0)
        \\
    );
}

fn sum(_: Call, x: i64, y: i64) Error!i64 {
    return x +% y;
}

fn wrongSum(x: i64, y: i64) i64 {
    return if (x > 5000 and y < -7000) 0 else x +% y;
}

test "each parameter shrinks" {
    try expectReport(.{}, &.{ "x", "y" }, wrongSum, .{ .refines = sum },
        \\f [refines]: mismatch (seed 1)
        \\  input: x=5001, y=-7001
        \\  expected: -2000, got: 0
        \\
    );
}

fn copy(cx: Call, text: []const u8) Error![]const u8 {
    return cx.gpa.dupe(u8, text);
}

fn copies(gpa: std.mem.Allocator, text: []const u8) error{OutOfMemory}![]u8 {
    return gpa.dupe(u8, text);
}

fn leaks(gpa: std.mem.Allocator, text: []const u8) error{OutOfMemory}![]u8 {
    _ = try gpa.alloc(u8, text.len);
    return gpa.dupe(u8, text);
}

fn cuts(text: []const u8) []const u8 {
    return text[0..@min(text.len, 3)];
}

test "the memory of the function and the spec" {
    try expectReport(.{}, &.{"text"}, copies, .{ .refines = copy }, "");
    try expectReport(.{}, &.{"text"}, leaks, .{ .refines = copy },
        \\f [model]: memory leaked (seed 1)
        \\  input: text="a"
        \\  got: 1 allocations that are not freed
        \\
    );
    try expectReport(.{}, &.{"text"}, cuts, .{ .refines = copy },
        \\f [refines]: mismatch (seed 1)
        \\  input: text="𐀀"
        \\  expected: "𐀀", got: { 240, 144, 128 }
        \\
    );
}

const Shape = union(enum) { dot, line: u16, box: struct { w: u8, h: ?u8 } };
const Many = struct {
    n: lf.Nat,
    i: lf.Int,
    c: lf.Char,
    f: f64,
    fin: lf.Fin(5),
    list: []const u16,
    shape: Shape,
    pair: struct { bool, enum { red, green } },
};

fn low(_: Call, x: Many, _: bool) Error!bool {
    return x.n.toU64() != null and x.fin.value < 5;
}

fn yes(_: Many) bool {
    return true;
}

test "values of other types" {
    try expectReport(.{}, &.{"x"}, yes, .{ .ensures = .{lt.Ensure("low", "low", low)} },
        \\f [low]: low does not hold (seed 1)
        \\  input: x=.{ .n = 18446744073709551616, .i = 0, .c = U+0061, .f = 0, .fin = 0, .list = {}, .shape = .{ .dot = {} }, .pair = .{ false, .red } }
        \\  got: true
        \\
    );
}

test "boundary cases come first" {
    var arena: std.heap.ArenaAllocator = .init(testing.allocator);
    defer arena.deinit();
    var r: lt.Random = .init(1, "f", 0);
    const G = lt.Gen(i32);
    for ([_]i32{ 0, 1, -1, 2, -2, 100, 101, 102, -2147483648, -2147483647, 2147483646, 2147483647 }, 0..) |n, i| {
        try testing.expectEqual(n, try G.value(arena.allocator(), &r, i));
    }
    try testing.expectEqualSlices(u8, &.{ 0, 1, 2, 100, 101, 102, 254, 255, 127, 128 }, &blk: {
        var out: [lt.Gen(u8).edges]u8 = undefined;
        for (&out, 0..) |*n, i| n.* = try lt.Gen(u8).value(arena.allocator(), &r, i);
        break :blk out;
    });
    inline for (.{ bool, u8, u16, u32, u64, i8, i16, i32, i64, i1, u1, i128, f32 }) |T| {
        for (0..1000) |_| _ = try lt.Gen(T).value(arena.allocator(), &r, null);
    }
}

/// The end of a search from `start`, as in a failing test.
fn smallest(comptime T: type, start: T, comptime bad: fn (T) bool) !T {
    var arena: std.heap.ArenaAllocator = .init(testing.allocator);
    defer arena.deinit();
    var x = start;
    search: while (true) {
        for (try lt.Shrink(T).candidates(arena.allocator(), x)) |y| {
            try testing.expect(y != x);
            if (bad(y)) {
                x = y;
                continue :search;
            }
        }
        return x;
    }
}

fn Cases(comptime T: type) type {
    return struct {
        fn above(x: T) bool {
            return x > 100 and @rem(x, 2) == 0;
        }
        fn below(x: T) bool {
            return x < -100 and @rem(x, 2) == 0;
        }
        fn all(_: T) bool {
            return true;
        }
    };
}

test "every start leads to the smallest input" {
    var x: i32 = 102;
    while (x <= 5000) : (x += 2) {
        try testing.expectEqual(102, try smallest(i32, x, Cases(i32).above));
        try testing.expectEqual(-102, try smallest(i32, -x, Cases(i32).below));
    }
    inline for (.{ i8, u8, i16, u16, i32, u32, i64, u64 }) |T| {
        const max = std.math.maxInt(T);
        try testing.expectEqual(102, try smallest(T, max - 1, Cases(T).above));
        try testing.expectEqual(0, try smallest(T, max, Cases(T).all));
        const min = std.math.minInt(T);
        try testing.expectEqual(0, try smallest(T, min, Cases(T).all));
        if (min < 0) try testing.expectEqual(-102, try smallest(T, min, Cases(T).below));
    }
}

test "the environment" {
    var map: std.process.Environ.Map = .init(testing.allocator);
    defer map.deinit();
    try testing.expectEqual(lt.Config{}, try lt.Config.fromEnvironMap(&map));
    try map.put("LEANFRAN_RUNS", "");
    try map.put("LEANFRAN_SEED", "9223372036854775807");
    try testing.expectEqual(lt.Config{ .seed = 9223372036854775807 }, try lt.Config.fromEnvironMap(&map));
    try map.put("LEANFRAN_RUNS", "2147483647");
    try testing.expectEqual(2147483647, (try lt.Config.fromEnvironMap(&map)).runs);
    _ = try lt.Config.fromEnv(testing.allocator, testing.io);
}
