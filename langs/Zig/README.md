# Zig

Compile a Lean block into Zig and call it from a Zig program. Lean and Lake run at build time.

## Install

Use Zig 0.17.1, Lean 4.35.0 with Lake and the [leanfran compiler](https://github.com/conao3/lean-leanfran#get-started). The package supports x86_64 and aarch64 on Linux and macOS. Match its version to `leanfran --version`. This example targets 0.29.0.

```sh
zig init --minimal
zig fetch --save git+https://github.com/conao3/leanfran-zig#v0.29.0
```

`zig init --minimal` creates `build.zig` and `build.zig.zon`, and `zig fetch --save` writes the URL and the hash of the package to `build.zig.zon`. Leave out the first command in a project that has these files. Replace `build.zig`, or add the call of `setup` to yours.

```zig
const std = @import("std");
const leanfran_pkg = @import("leanfran");

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});
    const dep = b.dependency("leanfran", .{ .target = target, .optimize = optimize });
    const exe = b.addExecutable(.{ .name = "example", .root_module = b.createModule(.{
        .root_source_file = b.path("src/main.zig"),
        .target = target,
        .optimize = optimize,
    }) });
    leanfran_pkg.setup(b, dep, .{ .compile = &.{exe}, .modules = &.{exe.root_module} });
    b.installArtifact(exe);
    b.step("run", "Run the program").dependOn(&b.addRunArtifact(exe).step);
}
```

`setup` gives the modules the imports `leanfran` and `leanfran_testing`, and every build then checks that the generated code is up to date.

To build from a source checkout, write the dependency by hand instead of running `zig fetch`: `.dependencies = .{ .leanfran = .{ .path = "../lean-leanfran/langs/Zig" } }`. The path is relative to `build.zig.zon`. Build the compiler from the same checkout.

## First Lean block

Save the project file `leanfran.toml` next to `build.zig`.

```toml
[embed.zig]
paths = ["src"]
```

Create `src/main.zig`.

```zig
const std = @import("std");
const leanfran = @import("leanfran");

pub const range_check = leanfran.lean(@import("_lean/range_check.zig"),
    \\def inRange (n : UInt32) : Bool := n >= 10 && n <= 20
    \\theorem includesLower : inRange 10 = true := by decide
);

pub fn main(init: std.process.Init) !void {
    const inside = try range_check.inRange(.{ .gpa = init.gpa }, 10);

    var stdout = std.Io.File.stdout().writerStreaming(init.io, &.{});
    try stdout.interface.print("{}\n", .{inside});
}
```

Run these commands from the project root. The program prints `true`.

```sh
leanfran --lang zig sync
zig build run
leanfran --lang zig check --require proved
```

## Next steps

`sync` builds a Lake workspace in `.leanfran/zig/workspace` and writes generated code to `src/_lean/range_check.zig`. Edit the Lean block and rerun `sync` to change the function. Commit the generated code, `leanfran.manifest.json` and `leanfran.lock`.

Follow the [Zig guide](https://github.com/conao3/lean-leanfran/blob/master/docs/zig-guide.md#verifying-functions) to translate a Zig function into a Lean model and prove its refinement obligation. See the [samples](https://github.com/conao3/lean-leanfran/tree/master/langs/Zig/samples) for standalone generation and verified calls.
