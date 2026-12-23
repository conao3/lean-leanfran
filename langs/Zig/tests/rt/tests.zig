//! Tests of the runtime through its public module.

comptime {
    _ = @import("public.zig");
    _ = @import("heap.zig");
    _ = @import("constants.zig");
    _ = @import("numbers.zig");
    _ = @import("floats.zig");
    _ = @import("text.zig");
    _ = @import("arrays.zig");
    _ = @import("closures.zig");
    _ = @import("io.zig");
    _ = @import("failures.zig");
}
