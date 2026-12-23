//! 日本語 before the blocks: columns count bytes.
const lf = @import("leanfran");
const std = @import("std");

/// The text `lf.lean(x)` in a comment or in a string is not a block.
const text = "pub const fake = lf.lean(x);";

pub const myFacts = lf.lean(@import("_lean/my_facts.zig"),
    \\def same (x : Int32) : Int32 := x
    \\-- é😀 then \n stays
        \\
    \\def positive (x r : Int32) : Bool := x ≤ r
);

pub const one = lf.lean(@import("_lean/one.zig"), "def one := \"é\\n\u{1F600}\"\ndef two := 2");

pub const two = lf.leanWith(@import("_lean/two.zig"), .{ .uses = &.{ "one", "./sub/deep" } }, "def three := two");

pub const tuple = lf.leanWith(
    @import("_lean/tuple.zig"),
    .{ .uses = .{"one"} },
    \\import LeanZigModels
    \\
);

// leanfran:model refines=myFacts.same ensures=low:myFacts.positive
pub fn same(x: i32) i32 {
    return helper(x);
}

fn helper(x: i32) i32 {
    return x;
}

// A function without a translation still has what the random tests need.
// leanfran:model refines=myFacts.same
pub fn counted(x: i32) i32 {
    count += 1;
    return x;
}

var count: u32 = 0;

test {
    try std.testing.expect(text.len > 0);
}
