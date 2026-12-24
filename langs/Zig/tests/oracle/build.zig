//! Builds a driver of this directory with a module that leanfran generated.

const std = @import("std");

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});
    const rc_check = b.option(bool, "leanfran_rc_check", "Verify Heap.live == 0 on normal return") orelse false;
    const driver = b.option([]const u8, "driver", "Name of the driver") orelse "diff";
    const generated = b.option([]const u8, "generated", "Path of the generated module") orelse
        @panic("-Dgenerated is required");

    const leanfran = b.dependency("leanfran", .{
        .target = target,
        .optimize = optimize,
        .leanfran_rc_check = rc_check,
    }).module("leanfran");
    const gen = b.createModule(.{
        .root_source_file = .{ .cwd_relative = generated },
        .target = target,
        .optimize = optimize,
        .imports = &.{.{ .name = "leanfran", .module = leanfran }},
    });
    b.installArtifact(b.addExecutable(.{
        .name = driver,
        .root_module = b.createModule(.{
            .root_source_file = b.path(b.fmt("{s}.zig", .{driver})),
            .target = target,
            .optimize = optimize,
            .imports = &.{
                .{ .name = "leanfran", .module = leanfran },
                .{ .name = "gen", .module = gen },
            },
        }),
    }));
}
