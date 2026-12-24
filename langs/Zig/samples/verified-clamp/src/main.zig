const std = @import("std");
const leanfran = @import("leanfran");
const leanfran_model_tests = @import("_lean/leanfran_model_tests.zig");

pub const facts = leanfran.lean(@import("_lean/facts.zig"),
    \\@[noinline] def clamp (x lo hi : Int64) : Int64 :=
    \\  if x < lo then lo else if x > hi then hi else x
    \\def twice (x : Int64) : Int64 := 2 * clamp x 0 100
);

// leanfran:model refines=facts.clamp
pub fn clamp(x: i64, lo: i64, hi: i64) i64 {
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}

pub fn main(init: std.process.Init) !void {
    // `twice` calls the function `clamp` of this file, which Lean proves to be the same as that of the block.
    if (try facts.twice(.{ .gpa = init.gpa }, 5) != 10) return error.UnexpectedValue;
    if (!leanfran_model_tests.run(init.io, init.gpa)) return error.ModelTestsFailed;

    var stdout = std.Io.File.stdout().writerStreaming(init.io, &.{});
    try stdout.interface.writeAll("verified clamp passed\n");
}
