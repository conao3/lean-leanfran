//! `leanfran-zig guard --root <dir>`: whether the generated code of every Lean block is that of the block.
const std = @import("std");
const project = @import("project.zig");
const blocks = @import("blocks.zig");
const json = @import("json_io.zig");
const toml = @import("toml.zig");
const Context = project.Context;
const Fail = project.Fail;

const key_prefix = "// leanfran:key ";

fn read(ctx: *Context) Fail![]const blocks.Block {
    const text = ctx.root.readFileAlloc(ctx.io, "leanfran.toml", ctx.gpa, .unlimited) catch |err| switch (err) {
        error.OutOfMemory => return error.OutOfMemory,
        error.FileNotFound => "",
        else => return ctx.fail("could not read leanfran.toml: {t}", .{err}),
    };
    const paths = toml.paths(ctx.gpa, text) catch |err| switch (err) {
        error.OutOfMemory => return error.OutOfMemory,
        error.Syntax => return ctx.fail("leanfran.toml is not TOML", .{}),
    };
    return blocks.read(ctx, try project.read(ctx, try project.scope(ctx, paths)));
}

/// The key is on the third line of the generated file. The generator version is not a part of it.
pub fn keyOf(text: []const u8) ?[]const u8 {
    var lines = std.mem.splitScalar(u8, text, '\n');
    _ = lines.next();
    _ = lines.next();
    const line = std.mem.trimEnd(u8, lines.next() orelse return null, "\r");
    return std.mem.cutPrefix(u8, line, key_prefix);
}

fn stale(ctx: *Context) Fail![]const []const u8 {
    var out: std.ArrayList([]const u8) = .empty;
    for (try read(ctx)) |block| {
        const text = ctx.root.readFileAlloc(ctx.io, block.output, ctx.gpa, .unlimited) catch |err| switch (err) {
            error.OutOfMemory => return error.OutOfMemory,
            else => "",
        };
        const key = keyOf(text) orelse "";
        if (!std.mem.eql(u8, key, block.hash)) try out.append(ctx.gpa, block.id);
    }
    return out.items;
}

fn report(ctx: *Context, ids: []const []const u8, stderr: *std.Io.Writer) !u8 {
    _ = ctx;
    for (ids) |id| try stderr.print("leanfran: the Lean block {s} is out of date; run 'leanfran --lang zig sync'\n", .{id});
    return if (ids.len == 0) 0 else 1;
}

/// `root` is the argument of `--root`, as the user writes it.
pub fn run(ctx: *Context, root: []const u8, environment: *const std.process.Environ.Map, stderr: *std.Io.Writer) !u8 {
    const before = try stale(ctx);
    if (before.len == 0) return 0;
    if (!std.mem.eql(u8, environment.get("LEANFRAN_AUTO_SYNC") orelse "", "1")) return report(ctx, before, stderr);
    var child_environment = try environment.clone(ctx.gpa);
    try child_environment.put("LEANFRAN_AUTO_SYNC", "0");
    try child_environment.put("LEANFRAN_SYNC_MODELS", "0");
    try child_environment.put("LEANFRAN_ZIG_CLI", try std.process.executablePathAlloc(ctx.io, ctx.gpa));
    const configured = environment.get("LEANFRAN_CLI") orelse "";
    const cli = if (configured.len == 0) "leanfran" else configured;
    const code: u32 = blk: {
        // The output of the build stays free of that of the compiler.
        var child = std.process.spawn(ctx.io, .{
            .argv = &.{ cli, "--lang", "zig", "sync", "--dir", root },
            .environ_map = &child_environment,
            .stdin = .ignore,
            .stdout = .{ .file = std.Io.File.stderr() },
        }) catch |err| {
            try stderr.print("leanfran: could not run {s} ({t}); set LEANFRAN_CLI\n", .{ cli, err });
            break :blk 127;
        };
        break :blk switch (try child.wait(ctx.io)) {
            .exited => |code| code,
            .signal, .stopped => |signal| 128 + @as(u32, @backingInt(signal)),
            .unknown => |status| status,
        };
    };
    if (code != 0) {
        try stderr.print("leanfran: leanfran --lang zig sync --dir {s} failed (exit {d})\n", .{ root, code });
        return 1;
    }
    return report(ctx, try stale(ctx), stderr);
}

test "key" {
    try std.testing.expectEqualStrings("ab", keyOf("// a\n// b\n// leanfran:key ab\nconst x = 1;\n").?);
    try std.testing.expectEqualStrings("ab", keyOf("\n\r\n// leanfran:key ab\r\n").?);
    try std.testing.expect(keyOf("// leanfran:key ab\n") == null);
    try std.testing.expect(keyOf("\n\n// key ab\n") == null);
}
