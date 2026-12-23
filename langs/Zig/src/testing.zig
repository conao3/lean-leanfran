const builtin = @import("builtin");

comptime {
    if (builtin.mode == .fast or builtin.mode == .small) {
        @compileError("leanfran_testing requires Debug or ReleaseSafe so Zig safety checks remain active");
    }
}
