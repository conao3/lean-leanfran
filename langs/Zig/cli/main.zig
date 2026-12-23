const std = @import("std");
const ver = @import("leanfran_version");
const project = @import("project.zig");
const json = @import("json_io.zig");
const scan = @import("scan.zig");
const translate = @import("translate.zig");
const guard = @import("guard.zig");

const Writer = std.Io.Writer;

/// The exit codes that the compiler reads.
const Exit = struct {
    const usage = 252;
    const content = 254;
    const environment = 255;
};

const usage = "usage: leanfran-zig <scan|translate|guard|--version>";
const guard_usage = "usage: leanfran-zig guard --root <dir>";

/// The parser of Zig and the translation recurse for nested code.
const stack_size = 512 * 1024 * 1024;

const Program = struct {
    init: std.process.Init,
    code: u8 = Exit.environment,
    failure: ?anyerror = null,

    fn start(self: *Program) void {
        self.code = self.run() catch |err| {
            self.failure = err;
            return;
        };
    }

    fn run(self: *Program) !u8 {
        const io = self.init.io;
        const args = try self.init.minimal.args.toSlice(self.init.arena.allocator());
        var stdout_buffer: [4096]u8 = undefined;
        var stdout_writer = std.Io.File.stdout().writer(io, &stdout_buffer);
        const stdout = &stdout_writer.interface;
        var stderr_buffer: [1024]u8 = undefined;
        var stderr_writer = std.Io.File.stderr().writer(io, &stderr_buffer);
        const stderr = &stderr_writer.interface;
        const code = try self.command(args[@min(1, args.len)..], stdout, stderr);
        try stderr.flush();
        try stdout.flush();
        return code;
    }

    fn command(self: *Program, args: []const []const u8, stdout: *Writer, stderr: *Writer) !u8 {
        if (args.len == 0) return fail(stderr, Exit.usage, "{s}", .{usage});
        const name = args[0];
        if (std.mem.eql(u8, name, "--version")) {
            if (args.len > 1) return fail(stderr, Exit.usage, "unknown option '{s}' for --version", .{args[1]});
            try stdout.print("{s}\n", .{ver.version});
            return 0;
        }
        if (std.mem.eql(u8, name, "-h") or std.mem.eql(u8, name, "--help")) {
            try stdout.writeAll(usage ++ "\n");
            return 0;
        }
        const kind = std.meta.stringToEnum(enum { scan, translate, guard }, name) orelse
            return fail(stderr, Exit.usage, "unknown command '{s}'; {s}", .{ name, usage });
        switch (kind) {
            .guard => {
                if (args.len != 3 or !std.mem.eql(u8, args[1], "--root")) return fail(stderr, Exit.usage, "{s}", .{guard_usage});
                var ctx = project.Context.open(self.init.arena.allocator(), self.init.io, args[2]) catch |err| switch (err) {
                    error.OutOfMemory => return err,
                    error.NotADirectory => return fail(stderr, Exit.content, "not a directory: {s}", .{args[2]}),
                };
                return guard.run(&ctx, args[2], self.init.environ_map, stderr) catch |err| switch (err) {
                    error.Content => return content(stderr, ctx),
                    else => return err,
                };
            },
            .scan, .translate => {
                if (args.len > 1) return fail(stderr, Exit.usage, "unknown option '{s}' for {s}", .{ args[1], name });
                return self.exchange(name, kind == .scan, stdout, stderr);
            },
        }
    }

    /// Reads one JSON object and prints another.
    fn exchange(self: *Program, name: []const u8, scans: bool, stdout: *Writer, stderr: *Writer) !u8 {
        const gpa = self.init.arena.allocator();
        const io = self.init.io;
        for ([_][3][]const u8{
            .{ "LEANFRAN_VERSION", "release", ver.version },
            .{ "LEANFRAN_GENERATOR_VERSION", "generator", std.fmt.comptimePrint("{d}", .{ver.generator_version}) },
            .{ "LEANFRAN_LEAN_VERSION", "Lean", ver.lean_version },
        }) |item| {
            const key, const label, const expected = item;
            const actual = self.init.environ_map.get(key) orelse
                return fail(stderr, Exit.environment, "{s} is not set; run 'leanfran --lang zig sync', 'check' or 'status' in the project instead of leanfran-zig {s}", .{ key, name });
            if (!std.mem.eql(u8, actual, expected)) return fail(
                stderr,
                Exit.environment,
                "the {s} version of the compiler is \"{s}\", but leanfran-zig has {s}; install leanfran {s} and the Zig package leanfran {s}",
                .{ label, actual, expected, ver.version, ver.version },
            );
        }
        var buffer: [4096]u8 = undefined;
        var reader = std.Io.File.stdin().reader(io, &buffer);
        const input = reader.interface.allocRemaining(gpa, .unlimited) catch |err| switch (err) {
            error.OutOfMemory => return err,
            else => return fail(stderr, Exit.environment, "could not read the input of {s}: {t}", .{ name, err }),
        };
        const request = std.json.parseFromSliceLeaky(json.Value, gpa, input, .{}) catch |err| switch (err) {
            error.OutOfMemory => return err,
            else => return fail(stderr, Exit.usage, "the input of {s} is not JSON: {t}", .{ name, err }),
        };
        const root = json.string(json.field(request, "root")) orelse
            return fail(stderr, Exit.usage, "the input of {s} must be an object with the string \"root\"", .{name});
        var ctx = project.Context.open(gpa, io, root) catch |err| switch (err) {
            error.OutOfMemory => return err,
            error.NotADirectory => return fail(stderr, Exit.content, "not a directory: {s}", .{root}),
        };
        const result = (if (scans) scan.run(&ctx, request) else translate.run(&ctx, request)) catch |err| switch (err) {
            error.Content => return content(stderr, ctx),
            else => return err,
        };
        try std.json.Stringify.value(result, .{}, stdout);
        try stdout.writeByte('\n');
        return 0;
    }
};

fn fail(stderr: *Writer, code: u8, comptime format: []const u8, args: anytype) !u8 {
    try stderr.print("leanfran: " ++ format ++ "\n", args);
    return code;
}

fn content(stderr: *Writer, ctx: project.Context) !u8 {
    try stderr.print("{s}\n", .{ctx.message});
    return Exit.content;
}

pub fn main(init: std.process.Init) !u8 {
    var program: Program = .{ .init = init };
    const thread = try std.Thread.spawn(.{ .stack_size = stack_size }, Program.start, .{&program});
    thread.join();
    if (program.failure) |err| {
        std.debug.print("leanfran: leanfran-zig failed: {t}\n", .{err});
        return Exit.environment;
    }
    return program.code;
}

test {
    std.testing.refAllDecls(@This());
    _ = @import("project.zig");
    _ = @import("blocks.zig");
    _ = @import("models.zig");
    _ = @import("toml.zig");
    _ = @import("tests.zig");
}

test "version string" {
    try std.testing.expect(ver.version.len > 0);
}
