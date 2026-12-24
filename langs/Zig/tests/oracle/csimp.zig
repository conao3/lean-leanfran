//! Calls functions that a host function replaces, and their copies that run Lean code only.

const std = @import("std");
const lf = @import("leanfran");
const gen = @import("gen");

pub fn main(init: std.process.Init) !void {
    var h: lf.rt.Heap = .init(.{ .gpa = init.gpa });
    defer h.deinit();
    const expectEqual = std.testing.expectEqual;
    try expectEqual(1015, try gen.raw.triple(&h, 5));
    try expectEqual(15, try gen.raw._spec_triple(&h, 5));
    try expectEqual(2035, try gen.raw.twice(&h, 5));
    try expectEqual(35, try gen.raw._spec_twice(&h, 5));
    try expectEqual(1015, try gen.raw.direct(&h, 5));
    try expectEqual(12, try gen.raw.alone(&h, 5));
    try expectEqual(false, @hasField(@TypeOf(gen.raw), "_spec_alone"));
    h.checkLiveZero();
}
