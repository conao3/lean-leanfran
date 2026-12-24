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

    const cli_tests = b.addTest(.{
        .root_module = cli_mod,
    });
    test_step.dependOn(&b.addRunArtifact(cli_tests).step);

    // The published package has no `tests`.
    b.root.access(b.graph.io, "tests", .{}) catch return;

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

    // With libc and without it: the processes of `leanfran_testing` differ.
    const testing_step = b.step("test-testing", "Run the tests of leanfran_testing");
    for ([_]bool{ false, true }) |link_libc| {
        const testing_tests = b.addTest(.{
            .name = if (link_libc) "testing-libc-test" else "testing-test",
            .root_module = b.createModule(.{
                .root_source_file = b.path("tests/testing/tests.zig"),
                .target = target,
                .optimize = optimize,
                .link_libc = if (link_libc) true else null,
                .imports = &.{
                    .{ .name = "leanfran", .module = leanfran_mod },
                    .{ .name = "leanfran_testing", .module = testing_mod },
                },
            }),
        });
        const run_testing_tests = b.addRunArtifact(testing_tests);
        testing_step.dependOn(&run_testing_tests.step);
        test_step.dependOn(&run_testing_tests.step);
    }

    const parity_exe = b.addExecutable(.{
        .name = "testing-parity",
        .root_module = b.createModule(.{
            .root_source_file = b.path("tests/testing/parity.zig"),
            .target = target,
            .optimize = optimize,
            .imports = &.{
                .{ .name = "leanfran", .module = leanfran_mod },
                .{ .name = "leanfran_testing", .module = testing_mod },
            },
        }),
    });
    const parity_step = b.step("testing-parity", "Install the program of maint/Zig/test-testing.sh");
    parity_step.dependOn(&b.addInstallArtifact(parity_exe, .{}).step);
}

pub const SetupOptions = struct {
    /// The programs and tests that are compiled after the check of the Lean blocks.
    compile: []const *std.Build.Step.Compile = &.{},
    /// The modules that get the imports `leanfran` and `leanfran_testing`.
    modules: []const *std.Build.Module = &.{},
    /// The directory of the Lean blocks, from the build root unless it is absolute. The default
    /// is the build root.
    root: ?[]const u8 = null,
};

/// Connects the `build.zig` of a project to leanfran, where `dep` is its dependency on this
/// package. Every build first checks that the generated code is that of the Lean blocks, and
/// runs `leanfran sync` with `LEANFRAN_AUTO_SYNC=1`. The step `leanfran-cli` installs
/// `leanfran-zig` without that check.
pub fn setup(b: *std.Build, dep: *std.Build.Dependency, opts: SetupOptions) void {
    for (opts.modules) |module| {
        for ([_][]const u8{ "leanfran", "leanfran_testing" }) |name| {
            if (!module.import_table.contains(name)) module.addImport(name, dep.module(name));
        }
    }

    const cli = dep.artifact("leanfran-zig");
    if (!b.top_level_steps.contains("leanfran-cli")) {
        const step = b.step("leanfran-cli", "Build and install the leanfran-zig CLI");
        step.dependOn(&b.addInstallArtifact(cli, .{}).step);
    }

    // Zig keeps the configuration of a build and does not see changes of the environment.
    b.graph.poisonCache();
    const configured = b.graph.environ_map.get("LEANFRAN_ZIG_CLI") orelse "";
    const guard = if (configured.len > 0)
        b.addSystemCommand(&.{configured})
    else
        b.addRunArtifact(cli);
    guard.setName("leanfran guard");
    guard.addArgs(&.{ "guard", "--root" });
    const root = opts.root orelse ".";
    if (std.fs.path.isAbsolute(root)) {
        guard.addArg(root);
    } else {
        guard.addDirectoryArg2(b.path(root), .{ .make_absolute = true });
    }
    // The sources and `LEANFRAN_AUTO_SYNC` are not inputs that Zig knows of.
    guard.has_side_effects = true;
    // Zig then prints the messages of a failed guard itself. An inherited standard error output
    // that is a file loses them.
    guard.expectExitCode(0);
    for (opts.compile) |compile| compile.step.dependOn(&guard.step);
}
