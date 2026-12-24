const std = @import("std");
const leanfran = @import("leanfran");
const SumTo = @import("generated/sum_to.zig");

pub fn main(init: std.process.Init) !void {
    const cx: leanfran.Call = .{ .gpa = init.gpa };
    var sum = try SumTo.sumTo(cx, .fromU64(100_000));
    defer sum.deinit(init.gpa);
    if (sum.toU64() != 5_000_050_000) return error.UnexpectedSum;

    const digits = try sum.formatDecimal(init.gpa);
    defer init.gpa.free(digits);
    var stdout = std.Io.File.stdout().writerStreaming(init.io, &.{});
    try stdout.interface.print("{s}\n", .{digits});
}
