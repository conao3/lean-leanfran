const std = @import("std");
const leanfran = @import("leanfran");

pub const range_check = leanfran.lean(@import("_lean/range_check.zig"),
    \\def inRange (n : UInt32) : Bool := n >= 10 && n <= 20
    \\theorem includesLower : inRange 10 = true := by decide
);

pub fn main(init: std.process.Init) !void {
    const cx: leanfran.Call = .{ .gpa = init.gpa };
    const inside = try range_check.inRange(cx, 10);
    const outside = try range_check.inRange(cx, 21);
    if (!inside or outside) return error.UnexpectedRange;

    var stdout = std.Io.File.stdout().writerStreaming(init.io, &.{});
    try stdout.interface.writeAll("range passed\n");
}
