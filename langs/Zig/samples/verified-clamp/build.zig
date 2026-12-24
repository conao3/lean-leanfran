const std = @import("std");
const leanfran_pkg = @import("leanfran");

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});
    const dep = b.dependency("leanfran", .{ .target = target, .optimize = optimize });
    const exe = b.addExecutable(.{ .name = "verified-clamp", .root_module = b.createModule(.{
        .root_source_file = b.path("src/main.zig"),
        .target = target,
        .optimize = optimize,
    }) });
    // Every build first checks that the generated code is that of the Lean blocks.
    leanfran_pkg.setup(b, dep, .{ .compile = &.{exe}, .modules = &.{exe.root_module} });
    b.installArtifact(exe);
    b.step("run", "Run the sample").dependOn(&b.addRunArtifact(exe).step);
}
