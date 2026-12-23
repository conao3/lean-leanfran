const std = @import("std");
const builtin = @import("builtin");

comptime {
    const v = builtin.zig_version;
    if (v.major != 0 or v.minor != 17) {
        @compileError("leanfran requires Zig 0.17.x");
    }
}

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});
    const rc_check = b.option(bool, "leanfran_rc_check", "Verify Heap.live == 0 on normal return") orelse false;

    const options = b.addOptions();
    options.addOption(bool, "rc_check", rc_check);

    const leanfran_mod = b.addModule("leanfran", .{
        .root_source_file = b.path("src/leanfran.zig"),
        .target = target,
        .optimize = optimize,
    });
    leanfran_mod.addOptions("leanfran_options", options);

    const testing_mod = b.addModule("leanfran_testing", .{
        .root_source_file = b.path("src/testing.zig"),
        .target = target,
        .optimize = optimize,
        .imports = &.{
            .{ .name = "leanfran", .module = leanfran_mod },
        },
    });
    if (target.result.os.tag == .macos) {
        testing_mod.link_libc = true;
    }

    const cli_mod = b.createModule(.{
        .root_source_file = b.path("cli/main.zig"),
        .target = b.graph.host,
        .optimize = .Debug,
        .imports = &.{
            .{ .name = "leanfran_version", .module = b.createModule(.{
                .root_source_file = b.path("src/version.zig"),
                .target = b.graph.host,
                .optimize = .Debug,
            }) },
        },
    });

    const cli_exe = b.addExecutable(.{
        .name = "leanfran-zig",
        .root_module = cli_mod,
    });
    b.installArtifact(cli_exe);

    const cli_install = b.addInstallArtifact(cli_exe, .{});
    const cli_step = b.step("leanfran-cli", "Build and install the leanfran-zig CLI");
    cli_step.dependOn(&cli_install.step);

    const test_step = b.step("test", "Run leanfran Zig unit tests");

    const rt_tests = b.addTest(.{
        .root_module = b.createModule(.{
            .root_source_file = b.path("src/leanfran.zig"),
            .target = target,
            .optimize = optimize,
            .imports = &.{
                .{ .name = "leanfran_options", .module = options.createModule() },
            },
        }),
    });
    test_step.dependOn(&b.addRunArtifact(rt_tests).step);

    const rt_public_tests = b.addTest(.{
        .name = "rt-test",
        .root_module = b.createModule(.{
            .root_source_file = b.path("tests/rt/tests.zig"),
            .target = target,
            .optimize = optimize,
            .imports = &.{
                .{ .name = "leanfran", .module = leanfran_mod },
            },
        }),
    });
    test_step.dependOn(&b.addRunArtifact(rt_public_tests).step);

    const json_tests = b.addTest(.{
        .name = "json-test",
        .root_module = b.createModule(.{
            .root_source_file = b.path("tests/json/tests.zig"),
            .target = target,
            .optimize = optimize,
            .imports = &.{
                .{ .name = "leanfran", .module = leanfran_mod },
            },
        }),
    });
    const run_json_tests = b.addRunArtifact(json_tests);
    test_step.dependOn(&run_json_tests.step);
    const json_step = b.step("test-json", "Run the tests of conversions, JSON and JSON Schemas");
    json_step.dependOn(&run_json_tests.step);

    const schema_exe = b.addExecutable(.{
        .name = "json-schema-samples",
        .root_module = b.createModule(.{
            .root_source_file = b.path("tests/json/samples.zig"),
            .target = target,
            .optimize = optimize,
            .imports = &.{
                .{ .name = "leanfran", .module = leanfran_mod },
            },
        }),
    });
    const samples_step = b.step("json-samples", "Print JSON Schemas and values for maint/Zig/test-json.sh");
    samples_step.dependOn(&b.addRunArtifact(schema_exe).step);

    const cli_tests = b.addTest(.{
        .root_module = cli_mod,
    });
    test_step.dependOn(&b.addRunArtifact(cli_tests).step);
}
