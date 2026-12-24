//! The five functions of `maint/test-property-parity.sh`. `maint/Zig/test-testing.sh` runs this
//! program, which has the form of a generated `_lean/leanfran_model_tests.zig`.

const std = @import("std");
const lf = @import("leanfran");
const lt = @import("leanfran_testing");
const Heap = lf.rt.Heap;

// The specs, in the form of the generated functions.

fn _spec_next(cx: lf.Call, x: i32) lf.Error!i32 {
    _ = cx;
    return if (x > 100) 103 else x + 1;
}

fn _spec_even(cx: lf.Call, x: i32) lf.Error!bool {
    _ = cx;
    return @rem(x, 2) == 0;
}

fn _spec_fails(cx: lf.Call, x: i32) lf.Error!i32 {
    var h: Heap = .init(cx);
    defer h.deinit();
    if (x > 100) {
        h.recordPanic("PANIC at fails facts:3:47: bad specification");
        if (cx.on_panic == .fail) return error.LeanPanic;
        return 0;
    }
    return x + 1;
}

fn _spec_zLast(cx: lf.Call, x: i32, r: i32) lf.Error!bool {
    _ = .{ cx, x, r };
    return false;
}

fn _spec_aFirst(cx: lf.Call, x: i32, r: i32) lf.Error!bool {
    _ = .{ cx, x, r };
    return false;
}

fn _spec_sameBool(cx: lf.Call, x: bool) lf.Error!bool {
    _ = cx;
    return x;
}

fn wrong(x: i32) i32 {
    return if (x > 100) 102 else x + 1;
}

fn host_panic(x: i32) i32 {
    if (x > 100) @panic("bad function");
    return x + 1;
}

fn spec_panic(x: i32) i32 {
    return if (x > 100) 103 else x + 1;
}

fn ordered(x: i32) i32 {
    return x;
}

fn counted(x: bool) bool {
    var threaded: std.Io.Threaded = .init_single_threaded;
    const io = threaded.io();
    const log = std.Io.Dir.cwd().createFile(io, "calls", .{ .truncate = false }) catch @panic("calls");
    defer log.close(io);
    const line = if (x) "true\n" else "false\n";
    const size = (log.stat(io) catch @panic("calls")).size;
    log.writePositionalAll(io, line, size) catch @panic("calls");
    return x;
}

pub fn main(init: std.process.Init) !void {
    const config = lt.Config.fromEnvironMap(init.environ_map) catch std.process.exit(2);
    const from_process = lt.Config.fromEnv(init.gpa, init.io) catch std.process.exit(2);
    if (!std.meta.eql(config, from_process)) @panic("the two ways to read the environment differ");
    const ok = lt.run(init.gpa, config, .{
        .{ .id = "wrong", .params = &.{"x"}, .host = wrong, .contract = .{ .requires = _spec_even, .refines = _spec_next } },
        .{ .id = "host_panic", .params = &.{"x"}, .host = host_panic, .contract = .{ .requires = _spec_even, .refines = _spec_next } },
        .{ .id = "spec_panic", .params = &.{"x"}, .host = spec_panic, .contract = .{ .requires = _spec_even, .refines = _spec_fails } },
        .{ .id = "ordered", .params = &.{"x"}, .host = ordered, .contract = .{
            .ensures = .{ lt.Ensure("z_last", "zLast", _spec_zLast), lt.Ensure("a_first", "aFirst", _spec_aFirst) },
        } },
        .{ .id = "counted", .params = &.{"x"}, .host = counted, .contract = .{ .refines = _spec_sameBool } },
    });
    if (!ok) std.process.exit(1);
}
