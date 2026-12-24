//! Runs the generated `main` with the arguments of the process, as the native oracle does.

const std = @import("std");
const lf = @import("leanfran");
const gen = @import("gen");

pub fn main(init: std.process.Init) !u8 {
    const args = try init.minimal.args.toSlice(init.arena.allocator());
    var diag: lf.Diagnostics = .{};
    const cx: lf.IoCall = .{ .gpa = init.gpa, .io = init.io, .diag = &diag };
    return lf.callOnStack(64 << 20, gen.runMain, .{ cx, @as([]const []const u8, @ptrCast(args[1..])) }) catch |err| {
        std.debug.print("{t}: {s} {s}\n", .{ err, diag.path(), diag.message() });
        return 3;
    };
}
