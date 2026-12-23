const std = @import("std");
const ver = @import("leanfran_version");

pub fn main(init: std.process.Init) !u8 {
    const gpa = init.gpa;
    const io = init.io;
    const args = try init.minimal.args.toSlice(gpa);
    defer gpa.free(args);

    var stdout_buf: [4096]u8 = undefined;
    var stdout_writer = std.Io.File.stdout().writer(io, &stdout_buf);
    const stdout = &stdout_writer.interface;

    if (args.len == 2 and std.mem.eql(u8, args[1], "--version")) {
        try stdout.print("{s}\n", .{ver.version});
        try stdout.flush();
        return 0;
    }

    var stderr_buf: [1024]u8 = undefined;
    var stderr_writer = std.Io.File.stderr().writer(io, &stderr_buf);
    const stderr = &stderr_writer.interface;
    try stderr.writeAll("leanfran: usage: leanfran-zig <scan|translate|guard|--version>\n");
    try stderr.flush();
    return 252;
}

test "version string" {
    try std.testing.expect(ver.version.len > 0);
}
