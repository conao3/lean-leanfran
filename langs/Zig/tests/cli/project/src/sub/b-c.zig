const leanfran = @import("leanfran");

pub const deep = leanfran.leanWith(@import("_lean/deep.zig"), .{ .uses = &.{} }, "def deep := 1\ndef zeroSpec : UInt8 := 0");

// leanfran:model refines=deep.zeroSpec
pub fn zero() u8 {
    return 0;
}
