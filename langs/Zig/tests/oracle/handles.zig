//! A call that ends early closes the files that it opened.

const std = @import("std");
const lf = @import("leanfran");
const gen = @import("gen");
const rt = lf.rt;

/// The number of open files of this process with the one that lists them, or null on a system without the list.
fn openFiles(io: std.Io) !?usize {
    const path = switch (@import("builtin").os.tag) {
        .linux => "/proc/self/fd",
        .macos => "/dev/fd",
        else => return null,
    };
    var dir = try std.Io.Dir.cwd().openDir(io, path, .{ .iterate = true });
    defer dir.close(io);
    var it = dir.iterate();
    var n: usize = 0;
    while (try it.next(io)) |entry| {
        _ = std.fmt.parseInt(std.posix.fd_t, entry.name, 10) catch continue;
        n += 1;
    }
    return n;
}

fn call(init: std.process.Init, diag: *lf.Diagnostics, how: usize) lf.IoError!usize {
    var h: rt.Heap = .initIo(.{ .gpa = init.gpa, .io = init.io, .diag = diag });
    defer h.deinit();
    const v = try rt.io.takeResult(&h, try gen.raw.leaveOpen(&h, rt.box(how)));
    h.checkLiveZero();
    return rt.unbox(v);
}

pub fn main(init: std.process.Init) !void {
    const failures = [_]struct { lf.IoError, []const u8 }{
        .{ error.LeanIo, "thrown" },
        .{ error.LeanPanic, "panicked" },
        .{ error.StackOverflow, "" },
    };
    // The first calls can open files that the process keeps.
    _ = try openFiles(init.io);
    for (0..failures.len + 1) |how| {
        var diag: lf.Diagnostics = .{};
        _ = call(init, &diag, how) catch {};
    }
    const before = try openFiles(init.io);
    for (failures, 0..) |failure, how| {
        for (0..3) |_| {
            var diag: lf.Diagnostics = .{};
            try std.testing.expectError(failure[0], call(init, &diag, how));
            try std.testing.expectEqualStrings(failure[1], diag.message());
            try std.testing.expectEqual(before, try openFiles(init.io));
        }
    }
    var diag: lf.Diagnostics = .{};
    try std.testing.expectEqual(10, try call(init, &diag, 9));
    try std.testing.expectEqual(before, try openFiles(init.io));
    std.debug.print("handles: passed\n", .{});
}
