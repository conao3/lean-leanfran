//! The runtime that generated code calls. Every extern is a `pub fn` named by its C symbol in one
//! of these files; `ext` finds it by name.

pub const value = @import("value.zig");
pub const heap = @import("heap.zig");
pub const object = @import("object.zig");
pub const int = @import("int.zig");
pub const bigint = @import("bigint.zig");
pub const float = @import("float.zig");
pub const cmath = @import("cmath.zig");
pub const string = @import("string.zig");
pub const array = @import("array.zig");
pub const closure = @import("closure.zig");
pub const thunk = @import("thunk.zig");
pub const io = @import("io.zig");

pub const V = value.V;
pub const none = value.none;
pub const box = value.box;
pub const unbox = value.unbox;
pub const isScalar = value.isScalar;
pub const Heap = heap.Heap;
pub const Lazy = heap.Lazy;
pub const Step = heap.Step;
pub const StepFn = heap.StepFn;

const modules = .{ heap, object, int, bigint, float, cmath, string, array, closure, thunk, io };

fn moduleOf(comptime name: []const u8) type {
    for (modules) |m| {
        if (@hasDecl(m, name)) return m;
    }
    @compileError("leanfran: the runtime has no extern '" ++ name ++ "'");
}

/// The extern `name`, such as `ext("lean_nat_add")(h, a, b)`.
pub fn ext(comptime name: []const u8) @TypeOf(@field(moduleOf(name), name)) {
    return @field(moduleOf(name), name);
}

test {
    _ = value;
    _ = modules;
    inline for (modules) |m| _ = m;
}
