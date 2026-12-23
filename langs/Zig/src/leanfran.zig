const std = @import("std");
const builtin = @import("builtin");

comptime {
    const v = builtin.zig_version;
    if (v.major != 0 or v.minor != 17) {
        @compileError("leanfran requires Zig 0.17.x");
    }
    if (@bitSizeOf(usize) != 64) {
        @compileError("leanfran requires a 64-bit target (@bitSizeOf(usize) == 64)");
    }
    if (builtin.cpu.arch != .x86_64 and builtin.cpu.arch != .aarch64) {
        @compileError("leanfran supports x86_64 and aarch64 targets");
    }
}

pub const ver = @import("version.zig");
pub const version = ver.version;
pub const generator_version = ver.generator_version;
pub const lean_version = ver.lean_version;

test "version constants" {
    try std.testing.expectEqualStrings("0.28.1", version);
    try std.testing.expectEqual(@as(u32, 1), generator_version);
    try std.testing.expectEqualStrings("4.35.0", lean_version);
}
