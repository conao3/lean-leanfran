//! `leanfran-zig scan`: the Lean blocks and the functions to verify.
const std = @import("std");
const project = @import("project.zig");
const blocks = @import("blocks.zig");
const models = @import("models.zig");
const json = @import("json_io.zig");
const Context = project.Context;
const Fail = project.Fail;

pub const Scan = struct {
    paths: []const []const u8,
    blocks: []const blocks.Block,
    models: models.Models,
};

/// `config` is the table `[embed.zig]` of leanfran.toml.
pub fn read(ctx: *Context, config: ?json.Value) Fail!Scan {
    const paths = try project.scope(ctx, json.field(config orelse .null, "paths"));
    const sources = try project.read(ctx, paths);
    const found = try blocks.read(ctx, sources);
    return .{ .paths = paths, .blocks = found, .models = try models.read(ctx, sources, found) };
}

/// The files `_lean/*.zig` that no block has.
fn stray(ctx: *Context, scan: Scan) Fail![]const []const u8 {
    var known: std.array_hash_map.String(void) = .empty;
    for (scan.blocks) |block| try known.put(ctx.gpa, block.output, {});
    var out: std.ArrayList([]const u8) = .empty;
    for (try project.directories(ctx, scan.paths)) |dir| {
        const rel = if (dir.len == 0) "_lean" else try std.mem.concat(ctx.gpa, u8, &.{ dir, "/_lean" });
        var opened = ctx.root.openDir(ctx.io, rel, .{ .iterate = true, .follow_symlinks = false }) catch continue;
        defer opened.close(ctx.io);
        var it = opened.iterate();
        while (it.next(ctx.io) catch null) |entry| {
            if (!std.mem.endsWith(u8, entry.name, ".zig") or !std.unicode.utf8ValidateSlice(entry.name)) continue;
            const file = try std.fmt.allocPrint(ctx.gpa, "{s}/{s}", .{ rel, entry.name });
            if (try project.kindOf(ctx, entry.kind, file) != .file) continue;
            if (!known.contains(file)) try out.append(ctx.gpa, file);
        }
    }
    project.sortStrings(out.items);
    return out.items;
}

pub fn run(ctx: *Context, request: json.Value) Fail!json.Value {
    const gpa = ctx.gpa;
    const scan = try read(ctx, json.field(request, "config"));
    var found: std.json.Array = .init(gpa);
    for (scan.blocks) |block| try found.append(try block.value(gpa));
    var functions: std.json.Array = .init(gpa);
    var hashes: json.Object = .init(gpa);
    for (try scan.models.roots(gpa)) |index| {
        const f = scan.models.functions[index];
        try functions.append(try models.value(gpa, f));
        try hashes.putString(f.id, f.hash);
    }
    var data: json.Object = .init(gpa);
    try data.putString("translator_version", models.translator_version);
    try data.put("functions", hashes.value());
    var out: json.Object = .init(gpa);
    try out.putInt("format", 1);
    try out.put("scope", try json.strings(gpa, scan.paths));
    try out.put("require", json.field(request, "require") orelse try json.array(gpa, &.{}));
    try out.putString("inputs", "");
    try out.putString("proof_inputs", "");
    try out.put("blocks", .{ .array = found });
    try out.put("workspace", try json.array(gpa, &.{}));
    try out.put("files", try json.array(gpa, &.{}));
    try out.put("stray", try json.strings(gpa, try stray(ctx, scan)));
    try out.put("functions", .{ .array = functions });
    try out.put("data", data.value());
    return out.value();
}
