//! The Zig sources of a project. Nothing here runs code of the user.
const std = @import("std");
const Allocator = std.mem.Allocator;
const Ast = std.zig.Ast;
const Dir = std.Io.Dir;

pub const Fail = error{ Content, OutOfMemory };

pub const Position = struct {
    file: []const u8,
    line: usize,
    column: usize,
};

/// The state of one command. `gpa` is an arena that lives as long as the process.
pub const Context = struct {
    gpa: Allocator,
    io: std.Io,
    root: Dir,
    /// The absolute path of `root` without symbolic links.
    root_path: []const u8,
    /// The message of `error.Content`.
    message: []const u8 = "",

    pub fn open(gpa: Allocator, io: std.Io, path: []const u8) error{ NotADirectory, OutOfMemory }!Context {
        const root = Dir.cwd().openDir(io, path, .{ .iterate = true }) catch return error.NotADirectory;
        const real = Dir.cwd().realPathFileAlloc(io, path, gpa) catch |err| switch (err) {
            error.OutOfMemory => return error.OutOfMemory,
            else => return error.NotADirectory,
        };
        return .{ .gpa = gpa, .io = io, .root = root, .root_path = real };
    }

    pub fn fail(ctx: *Context, comptime format: []const u8, args: anytype) Fail {
        ctx.message = try std.fmt.allocPrint(ctx.gpa, "leanfran: " ++ format, args);
        return error.Content;
    }

    pub fn failAt(ctx: *Context, at: Position, comptime format: []const u8, args: anytype) Fail {
        ctx.message = try std.fmt.allocPrint(ctx.gpa, "{s}:{d}:{d}: error: " ++ format, .{ at.file, at.line, at.column } ++ args);
        return error.Content;
    }
};

pub const Source = struct {
    /// The path from the root of the project, with `/`.
    file: []const u8,
    text: [:0]const u8,
    tree: Ast,
    lines: []const usize,

    /// The line and the column in bytes, both from 1.
    pub fn position(self: *const Source, offset: usize) Position {
        const line = std.sort.upperBound(usize, self.lines, offset, order);
        return .{ .file = self.file, .line = line, .column = offset - self.lines[line - 1] + 1 };
    }

    fn order(offset: usize, start: usize) std.math.Order {
        return std.math.order(offset, start);
    }

    pub fn tokenPosition(self: *const Source, token: Ast.TokenIndex) Position {
        return self.position(self.tree.tokenStart(token));
    }

    pub fn nodePosition(self: *const Source, node: Ast.Node.Index) Position {
        return self.tokenPosition(self.tree.firstToken(node));
    }

    pub fn tokenEnd(self: *const Source, token: Ast.TokenIndex) usize {
        return self.tree.tokenStart(token) + self.tree.tokenSlice(token).len;
    }

    /// The directory with a final `/`, empty for the root.
    pub fn dir(self: *const Source) []const u8 {
        return directory(self.file);
    }
};

pub fn directory(file: []const u8) []const u8 {
    const slash = std.mem.findScalarLast(u8, file, '/') orelse return "";
    return file[0 .. slash + 1];
}

const excluded = [_][]const u8{ "zig-pkg", ".zig-cache", "zig-out", ".leanfran", "_lean", ".git", ".lake" };

pub fn isExcluded(name: []const u8) bool {
    for (excluded) |other| if (std.mem.eql(u8, name, other)) return true;
    return false;
}

/// The path without `.`, `..` and repeated separators, null when it leaves the root.
pub fn normalize(gpa: Allocator, base: []const u8, path: []const u8) Allocator.Error!?[]const u8 {
    if (std.mem.startsWith(u8, path, "/")) return null;
    var parts: std.ArrayList([]const u8) = .empty;
    for ([_][]const u8{ base, path }) |text| {
        var it = std.mem.tokenizeScalar(u8, text, '/');
        while (it.next()) |part| {
            if (std.mem.eql(u8, part, ".")) continue;
            if (std.mem.eql(u8, part, "..")) {
                if (parts.pop() == null) return null;
            } else try parts.append(gpa, part);
        }
    }
    return try std.mem.join(gpa, "/", parts.items);
}

/// The path from the root without symbolic links, null for one outside the root.
fn resolve(ctx: *Context, rel: []const u8) Fail!?[]const u8 {
    const real = ctx.root.realPathFileAlloc(ctx.io, if (rel.len == 0) "." else rel, ctx.gpa) catch |err| switch (err) {
        error.OutOfMemory => return error.OutOfMemory,
        else => return null,
    };
    const base = ctx.root_path;
    if (std.mem.eql(u8, real, base)) return "";
    if (std.mem.eql(u8, base, "/")) return real[1..];
    if (!std.mem.startsWith(u8, real, base) or real[base.len] != '/') return null;
    return real[base.len + 1 ..];
}

/// What an entry of a directory is. Some file systems do not say it, and a symbolic link counts as its target. Null for
/// a target outside the root and for a broken link.
pub fn kindOf(ctx: *Context, kind: std.Io.File.Kind, rel: []const u8) Fail!?std.Io.File.Kind {
    if (kind != .sym_link and kind != .unknown) return kind;
    if (try resolve(ctx, rel) == null) return null;
    const stat = ctx.root.statFile(ctx.io, rel, .{}) catch return null;
    return stat.kind;
}

const Walk = struct {
    ctx: *Context,
    files: std.array_hash_map.String(void) = .empty,
    /// The directories of `files` and those without a file, without a final `/`. The root is empty.
    dirs: std.array_hash_map.String(void) = .empty,

    fn path(self: *Walk, prefix: []const u8, name: []const u8) Fail![]const u8 {
        return if (prefix.len == 0) self.ctx.gpa.dupe(u8, name) else std.mem.concat(self.ctx.gpa, u8, &.{ prefix, "/", name });
    }

    /// The path of a symbolic link's target from the root, null for one outside the root or in an excluded directory.
    fn target(self: *Walk, rel: []const u8) Fail!?[]const u8 {
        const rest = try resolve(self.ctx, rel) orelse return null;
        var it = std.mem.tokenizeScalar(u8, rest, '/');
        while (it.next()) |part| if (isExcluded(part)) return null;
        return rest;
    }

    /// `parents` are the real paths of the directories above, which a symbolic link must not reach again.
    fn visit(self: *Walk, rel: []const u8, parents: []const []const u8) Fail!void {
        const ctx = self.ctx;
        const real = try self.target(rel) orelse return;
        for (parents) |parent| if (std.mem.eql(u8, parent, real)) return;
        try self.dirs.put(ctx.gpa, rel, {});
        const above = try std.mem.concat(ctx.gpa, []const u8, &.{ parents, &.{real} });
        var dir = ctx.root.openDir(ctx.io, if (rel.len == 0) "." else rel, .{ .iterate = true }) catch |err|
            return ctx.fail("could not read {s}: {t}", .{ rel, err });
        defer dir.close(ctx.io);
        var it = dir.iterate();
        while (it.next(ctx.io) catch |err| return ctx.fail("could not read {s}: {t}", .{ rel, err })) |entry| {
            if (isExcluded(entry.name)) continue;
            const child = try self.path(rel, entry.name);
            if ((entry.kind == .sym_link or entry.kind == .unknown) and try self.target(child) == null) continue;
            switch (try kindOf(ctx, entry.kind, child) orelse continue) {
                .directory => try self.visit(child, above),
                .file => if (std.mem.endsWith(u8, entry.name, ".zig")) {
                    if (!std.unicode.utf8ValidateSlice(child)) return ctx.fail("the name of a file in {s} is not UTF-8", .{rel});
                    try self.files.put(ctx.gpa, child, {});
                },
                else => {},
            }
        }
    }
};

fn lessThan(_: void, a: []const u8, b: []const u8) bool {
    return std.mem.lessThan(u8, a, b);
}

pub fn sortStrings(items: [][]const u8) void {
    std.mem.sort([]const u8, items, {}, lessThan);
}

/// The normalized `paths`; the default is `src`, which may be missing.
pub fn scope(ctx: *Context, paths: ?std.json.Value) Fail![]const []const u8 {
    const value = paths orelse return &.{"src"};
    var out: std.ArrayList([]const u8) = .empty;
    if (value == .array) {
        for (value.array.items) |item| {
            if (item != .string) break;
            const path = try normalize(ctx.gpa, "", item.string) orelse
                return ctx.fail("the path {s} of [embed.zig] is outside the project", .{item.string});
            const rel = if (path.len == 0) "." else path;
            _ = ctx.root.statFile(ctx.io, rel, .{}) catch return ctx.fail("the path {s} of [embed.zig] does not exist", .{item.string});
            try out.append(ctx.gpa, rel);
        } else return out.items;
    }
    return ctx.fail("paths of [embed.zig] must be an array of strings", .{});
}

fn walkPaths(ctx: *Context, paths: []const []const u8) Fail!Walk {
    var walk: Walk = .{ .ctx = ctx };
    for (paths) |path| {
        const rel = if (std.mem.eql(u8, path, ".")) "" else path;
        const stat = ctx.root.statFile(ctx.io, path, .{}) catch continue;
        if (stat.kind == .directory) {
            try walk.visit(rel, &.{});
        } else if (std.mem.endsWith(u8, rel, ".zig") and try walk.target(rel) != null) {
            try walk.files.put(ctx.gpa, rel, {});
            try walk.dirs.put(ctx.gpa, std.mem.trimEnd(u8, directory(rel), "/"), {});
        }
    }
    return walk;
}

/// The directories of the sources below `paths`. The generated code of a source is in `_lean` next to it.
pub fn directories(ctx: *Context, paths: []const []const u8) Fail![]const []const u8 {
    return (try walkPaths(ctx, paths)).dirs.keys();
}

/// Every `.zig` file below `paths`, sorted by path.
pub fn files(ctx: *Context, paths: []const []const u8) Fail![]const []const u8 {
    const walk = try walkPaths(ctx, paths);
    const found = walk.files.keys();
    sortStrings(found);
    return found;
}

/// The parser recurses for each bracket, so a source nested deeper than this is an error.
const max_nesting = 4000;

pub fn parse(ctx: *Context, file: []const u8, text: [:0]const u8) Fail!Source {
    var lines: std.ArrayList(usize) = .empty;
    try lines.append(ctx.gpa, 0);
    for (text, 0..) |byte, i| if (byte == '\n') try lines.append(ctx.gpa, i + 1);
    var source: Source = .{ .file = file, .text = text, .tree = undefined, .lines = lines.items };
    if (!std.unicode.utf8ValidateSlice(text)) {
        var valid: usize = 0;
        while (valid < text.len) {
            const len = std.unicode.utf8ByteSequenceLength(text[valid]) catch break;
            if (valid + len > text.len or !std.unicode.utf8ValidateSlice(text[valid..][0..len])) break;
            valid += len;
        }
        return ctx.failAt(source.position(valid), "the source is not UTF-8", .{});
    }
    var tokenizer: std.zig.Tokenizer = .init(text);
    var nesting: usize = 0;
    while (true) {
        const token = tokenizer.next();
        switch (token.tag) {
            .eof => break,
            .l_paren, .l_brace, .l_bracket => nesting += 1,
            .r_paren, .r_brace, .r_bracket => nesting -|= 1,
            else => {},
        }
        if (nesting > max_nesting) return ctx.failAt(source.position(token.loc.start), "the source is nested too deeply", .{});
    }
    source.tree = try Ast.parse(ctx.gpa, text, .{});
    if (source.tree.errors.len > 0) {
        const first = source.tree.errors[0];
        var message: std.Io.Writer.Allocating = .init(ctx.gpa);
        source.tree.renderError(first, &message.writer) catch return error.OutOfMemory;
        const at = source.tree.tokenStart(first.token) + source.tree.errorOffset(first);
        return ctx.failAt(source.position(at), "{s}", .{message.written()});
    }
    return source;
}

pub fn read(ctx: *Context, paths: []const []const u8) Fail![]const Source {
    var out: std.ArrayList(Source) = .empty;
    for (try files(ctx, paths)) |file| {
        const text = ctx.root.readFileAllocOptions(ctx.io, file, ctx.gpa, .unlimited, .of(u8), 0) catch |err| switch (err) {
            error.OutOfMemory => return error.OutOfMemory,
            else => return ctx.fail("could not read {s}: {t}", .{ file, err }),
        };
        try out.append(ctx.gpa, try parse(ctx, file, text));
    }
    return out.items;
}

pub fn sha256(gpa: Allocator, text: []const u8) Allocator.Error![]const u8 {
    var digest: [32]u8 = undefined;
    std.crypto.hash.sha2.Sha256.hash(text, &digest, .{});
    return gpa.dupe(u8, &std.fmt.bytesToHex(digest, .lower));
}

/// The hash of the strings, each with its length in bytes before it: `4:name2:ab`.
pub fn hashStrings(gpa: Allocator, items: []const []const u8) Allocator.Error![]const u8 {
    var text: std.ArrayList(u8) = .empty;
    for (items) |item| try text.print(gpa, "{d}:{s}", .{ item.len, item });
    return sha256(gpa, text.items);
}

pub fn isIdentifier(text: []const u8) bool {
    if (text.len == 0 or std.ascii.isDigit(text[0])) return false;
    for (text) |c| if (!std.ascii.isAlphanumeric(c) and c != '_') return false;
    return true;
}

/// A path as the components of a Lean name. A component that is not an identifier is `X_` and its bytes in hexadecimal.
pub fn leanName(gpa: Allocator, path: []const u8) Allocator.Error![]const u8 {
    var out: std.ArrayList(u8) = .empty;
    var it = std.mem.tokenizeScalar(u8, path, '/');
    while (it.next()) |part| {
        if (out.items.len > 0) try out.append(gpa, '.');
        if (isIdentifier(part) and !std.mem.startsWith(u8, part, "X_")) {
            try out.appendSlice(gpa, part);
        } else {
            try out.appendSlice(gpa, "X_");
            for (part) |byte| try out.print(gpa, "{x:0>2}", .{byte});
        }
    }
    return out.items;
}

/// `snakeCase` of `Leanfran/Names.lean`.
pub fn snakeCase(gpa: Allocator, text: []const u8) Allocator.Error![]const u8 {
    var out: std.ArrayList(u8) = .empty;
    for (text, 0..) |c, i| {
        if (std.ascii.isUpper(c) and i > 0) {
            const before = text[i - 1];
            const after_lower = i + 1 < text.len and std.ascii.isLower(text[i + 1]);
            if (std.ascii.isLower(before) or std.ascii.isDigit(before) or (std.ascii.isUpper(before) and after_lower))
                try out.append(gpa, '_');
        }
        try out.append(gpa, std.ascii.toLower(c));
    }
    return out.items;
}

test "names" {
    var arena: std.heap.ArenaAllocator = .init(std.testing.allocator);
    defer arena.deinit();
    const gpa = arena.allocator();
    for ([_][2][]const u8{
        .{ "facts", "facts" },            .{ "myFacts", "my_facts" }, .{ "HTTPServer", "http_server" },
        .{ "part2Facts", "part2_facts" }, .{ "a_b", "a_b" },
    }) |case| try std.testing.expectEqualStrings(case[1], try snakeCase(gpa, case[0]));
    try std.testing.expectEqualStrings("src.calc", try leanName(gpa, "src/calc"));
    try std.testing.expectEqualStrings("X_612d62.X_585f61", try leanName(gpa, "a-b/X_a"));
    try std.testing.expectEqualStrings("a/c", (try normalize(gpa, "a/b/", "../c")).?);
    try std.testing.expect(try normalize(gpa, "a", "../../c") == null);
    try std.testing.expectEqualStrings(try sha256(gpa, "4:four2:ab"), try hashStrings(gpa, &.{ "four", "ab" }));
}
