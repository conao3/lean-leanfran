//! The Lean blocks of the sources: `pub const <name> = <alias>.lean(@import("_lean/<stem>.zig"), <text>)` and
//! `<alias>.leanWith(@import("_lean/<stem>.zig"), .{ .uses = &.{"<block>"} }, <text>)`.
const std = @import("std");
const project = @import("project.zig");
const json = @import("json_io.zig");
const Allocator = std.mem.Allocator;
const Ast = std.zig.Ast;
const Context = project.Context;
const Fail = project.Fail;
const Source = project.Source;

pub const MapEntry = struct { offset: usize, line: usize, column: usize };

pub const Block = struct {
    /// The path of the block from the root: the directory of the file and the name of the constant.
    id: []const u8,
    ident: []const u8,
    module: []const u8,
    source: *const Source,
    origin: project.Position,
    text: []const u8,
    map: []const MapEntry,
    /// The names as the source writes them, which are in the hash.
    uses: []const []const u8,
    /// The ids that `uses` name.
    ids: []const []const u8 = &.{},
    hash: []const u8,
    output: []const u8,
    needs_models: bool,

    pub fn value(self: Block, gpa: Allocator) Allocator.Error!json.Value {
        var prelude: std.ArrayList(u8) = .empty;
        for (self.ids) |id| try prelude.print(gpa, "import LeanZigEmbed.{s}\n", .{try project.leanName(gpa, id)});
        var map: std.json.Array = .init(gpa);
        for (self.map) |entry| try map.append(try json.array(gpa, &.{
            .{ .integer = @intCast(entry.offset) }, .{ .integer = @intCast(entry.line) }, .{ .integer = @intCast(entry.column) },
        }));
        const path = try gpa.dupe(u8, self.module);
        std.mem.replaceScalar(u8, path, '.', '/');
        var job: json.Object = .init(gpa);
        try job.putString("block", self.id);
        try job.putString("block_hash", self.hash);
        try job.putString("block_source", self.text);
        try job.put("uses", try json.strings(gpa, self.uses));
        try job.putString("source_file", self.source.file);
        // From the generated file back to the source, for `@import`.
        try job.putString("host_rel", try std.mem.concat(gpa, u8, &.{ "../", std.fs.path.basename(self.source.file) }));
        try job.putString("output_rel", self.output);
        try job.putString("ident", self.ident);
        var output: json.Object = .init(gpa);
        try output.putString("file", self.output);
        var out: json.Object = .init(gpa);
        try out.putString("name", self.id);
        try out.putString("module", self.module);
        try out.putString("path", try std.mem.concat(gpa, u8, &.{ path, ".lean" }));
        try out.putString("prelude", prelude.items);
        try out.putString("text", self.text);
        try out.putString("postlude", "");
        try out.put("map", .{ .array = map });
        try out.put("origin", try position(gpa, self.origin));
        try out.put("uses", try json.strings(gpa, self.ids));
        try out.putString("hash", self.hash);
        try out.put("job", job.value());
        try out.put("output", output.value());
        // A block without a list of functions is stale when any function changes.
        if (self.needs_models) try out.put("needs_models", .{ .bool = true }) else try out.put("functions", try json.array(gpa, &.{}));
        return out.value();
    }
};

pub fn position(gpa: Allocator, at: project.Position) Allocator.Error!json.Value {
    var out: json.Object = .init(gpa);
    try out.putString("file", at.file);
    try out.putInt("line", at.line);
    try out.putInt("column", at.column);
    return out.value();
}

pub const Literal = struct { text: []const u8, map: []const MapEntry };

/// The value of a string literal and the source positions of its lines, null for another node.
pub fn literal(ctx: *Context, source: *const Source, node: Ast.Node.Index) Fail!?Literal {
    const gpa = ctx.gpa;
    const tree = &source.tree;
    var text: std.ArrayList(u8) = .empty;
    var map: std.ArrayList(MapEntry) = .empty;
    switch (tree.nodeTag(node)) {
        .multiline_string_literal => {
            const first, const last = tree.nodeData(node).token_and_token;
            var token = first;
            while (token <= last) : (token += 1) {
                if (token != first) try text.append(gpa, '\n');
                const at = source.position(tree.tokenStart(token) + 2);
                try map.append(gpa, .{ .offset = text.items.len, .line = at.line, .column = at.column });
                try text.appendSlice(gpa, std.mem.trimEnd(u8, tree.tokenSlice(token)[2..], "\r\n"));
            }
        },
        .string_literal => {
            const token = tree.nodeMainToken(node);
            const raw = tree.tokenSlice(token);
            const decoded = std.zig.string_literal.parseAlloc(gpa, raw) catch |err| switch (err) {
                error.OutOfMemory => return error.OutOfMemory,
                error.InvalidLiteral => return ctx.failAt(source.tokenPosition(token), "invalid string literal", .{}),
            };
            try text.appendSlice(gpa, decoded);
            const at = source.tokenPosition(token);
            try map.append(gpa, .{ .offset = 0, .line = at.line, .column = at.column });
            for (decoded, 0..) |byte, i| {
                if (byte == '\n') try map.append(gpa, .{ .offset = i + 1, .line = at.line, .column = at.column });
            }
        },
        else => return null,
    }
    if (!std.unicode.utf8ValidateSlice(text.items))
        return ctx.failAt(source.nodePosition(node), "the text of the literal is not UTF-8", .{});
    return .{ .text = text.items, .map = map.items };
}

/// The name in `@import("<name>")`, null for another node.
fn imported(ctx: *Context, source: *const Source, node: Ast.Node.Index) Fail!?[]const u8 {
    const tree = &source.tree;
    var buffer: [2]Ast.Node.Index = undefined;
    const params = tree.builtinCallParams(&buffer, node) orelse return null;
    if (params.len != 1 or !std.mem.eql(u8, tree.tokenSlice(tree.nodeMainToken(node)), "@import")) return null;
    const param = params[0];
    if (tree.nodeTag(param) != .string_literal) return null;
    return (try literal(ctx, source, param)).?.text;
}

const Method = enum { lean, leanWith };

/// A constant with the value `@import("leanfran")`, and the first and the last token where it has its name.
const Alias = struct { name: []const u8, first: Ast.TokenIndex, last: Ast.TokenIndex };

const Reader = struct {
    ctx: *Context,
    source: *const Source,
    aliases: std.ArrayList(Alias) = .empty,

    /// Adds the constant of the declaration at `token`, whose scope ends with the braces around it.
    fn addAlias(self: *Reader, token: Ast.TokenIndex, name: []const u8) Allocator.Error!void {
        const tree = &self.source.tree;
        var out: Alias = .{ .name = name, .first = 0, .last = @intCast(tree.tokens.len - 1) };
        var depth: usize = 0;
        var i = token;
        while (i > 0) {
            i -= 1;
            switch (tree.tokenTag(i)) {
                .r_brace => depth += 1,
                .l_brace => if (depth > 0) {
                    depth -= 1;
                } else {
                    out.first = i;
                    break;
                },
                else => {},
            }
        } else return self.aliases.append(self.ctx.gpa, out);
        i = token;
        while (i < tree.tokens.len) : (i += 1) switch (tree.tokenTag(i)) {
            .l_brace => depth += 1,
            .r_brace => if (depth > 0) {
                depth -= 1;
            } else {
                out.last = i;
                break;
            },
            else => {},
        };
        try self.aliases.append(self.ctx.gpa, out);
    }

    fn isAlias(self: *const Reader, token: Ast.TokenIndex) bool {
        const name = self.source.tree.tokenSlice(token);
        for (self.aliases.items) |alias| {
            if (token >= alias.first and token <= alias.last and std.mem.eql(u8, name, alias.name)) return true;
        }
        return false;
    }

    /// The expression inside the parentheses of `node`.
    fn ungrouped(self: *const Reader, node: Ast.Node.Index) Ast.Node.Index {
        var out = node;
        while (self.source.tree.nodeTag(out) == .grouped_expression) out = self.source.tree.nodeData(out).node_and_token[0];
        return out;
    }

    /// The method of the package that a field access names.
    fn method(self: *Reader, node: Ast.Node.Index) Fail!?Method {
        const tree = &self.source.tree;
        if (tree.nodeTag(node) != .field_access) return null;
        const base, const name = tree.nodeData(node).node_and_token;
        const lhs = self.ungrouped(base);
        const found = std.meta.stringToEnum(Method, tree.tokenSlice(name)) orelse return null;
        if (tree.nodeTag(lhs) == .identifier) {
            return if (self.isAlias(tree.nodeMainToken(lhs))) found else null;
        }
        const name_of = try imported(self.ctx, self.source, lhs) orelse return null;
        return if (std.mem.eql(u8, name_of, "leanfran")) found else null;
    }

    /// The names of `.{ .uses = &.{"a", "b"} }`.
    fn uses(self: *Reader, node: Ast.Node.Index) Fail![]const []const u8 {
        const tree = &self.source.tree;
        const expected = "expected .{{ .uses = &.{{\"<block>\"}} }} with string literals";
        var fields: [2]Ast.Node.Index = undefined;
        const init = tree.fullStructInit(&fields, node) orelse return self.ctx.failAt(self.source.nodePosition(node), expected, .{});
        if (init.ast.type_expr != .none or init.ast.fields.len != 1)
            return self.ctx.failAt(self.source.nodePosition(node), expected, .{});
        var list = init.ast.fields[0];
        const name = tree.firstToken(list) - 2;
        if (!std.mem.eql(u8, tree.tokenSlice(name), "uses")) return self.ctx.failAt(self.source.tokenPosition(name), expected, .{});
        if (tree.nodeTag(list) == .address_of) list = tree.nodeData(list).node;
        var out: std.ArrayList([]const u8) = .empty;
        var items: [2]Ast.Node.Index = undefined;
        if (tree.fullArrayInit(&items, list)) |found| {
            if (found.ast.type_expr != .none) return self.ctx.failAt(self.source.nodePosition(list), expected, .{});
            for (found.ast.elements) |element| {
                const item = try literal(self.ctx, self.source, element) orelse
                    return self.ctx.failAt(self.source.nodePosition(element), expected, .{});
                try out.append(self.ctx.gpa, item.text);
            }
        } else {
            const empty = tree.fullStructInit(&items, list);
            if (empty == null or empty.?.ast.fields.len != 0 or empty.?.ast.type_expr != .none)
                return self.ctx.failAt(self.source.nodePosition(list), expected, .{});
        }
        return out.items;
    }

    /// The block of a file-level declaration, null for a declaration of something else.
    fn block(self: *Reader, node: Ast.Node.Index) Fail!?struct { Block, Ast.Node.Index } {
        const ctx = self.ctx;
        const gpa = ctx.gpa;
        const source = self.source;
        const tree = &source.tree;
        const decl = tree.fullVarDecl(node) orelse return null;
        const init = decl.ast.init_node.unwrap() orelse return null;
        var buffer: [1]Ast.Node.Index = undefined;
        const call = tree.fullCall(&buffer, init) orelse return null;
        const kind = try self.method(call.ast.fn_expr) orelse return null;
        if (tree.nodeTag(tree.nodeData(call.ast.fn_expr).node_and_token[0]) != .identifier)
            return ctx.failAt(source.nodePosition(init), "import leanfran with 'const leanfran = @import(\"leanfran\");' at the top of the file", .{});
        const name_token = decl.ast.mut_token + 1;
        const ident = tree.tokenSlice(name_token);
        if (decl.visib_token == null or tree.tokenTag(decl.ast.mut_token) != .keyword_const)
            return ctx.failAt(source.nodePosition(node), "a Lean block must be a 'pub const'", .{});
        if (!project.isIdentifier(ident) or std.mem.eql(u8, ident, "_"))
            return ctx.failAt(source.tokenPosition(name_token), "the name of a Lean block must be an identifier", .{});
        if (decl.ast.type_node != .none or decl.ast.align_node != .none or decl.ast.section_node != .none or
            decl.ast.addrspace_node != .none or decl.comptime_token != null or decl.extern_export_token != null)
            return ctx.failAt(source.nodePosition(node), "a Lean block must be 'pub const {s} = ...'", .{ident});
        const params = call.ast.params;
        const count: usize = if (kind == .lean) 2 else 3;
        if (params.len != count)
            return ctx.failAt(source.nodePosition(init), "{t} takes {d} arguments", .{ kind, count });
        const stem = try project.snakeCase(gpa, ident);
        const path = try std.fmt.allocPrint(gpa, "_lean/{s}.zig", .{stem});
        const found = try imported(ctx, source, params[0]);
        if (found == null or !std.mem.eql(u8, found.?, path))
            return ctx.failAt(source.nodePosition(params[0]), "the Lean block {s} must import its generated code with @import(\"{s}\")", .{ ident, path });
        const names: []const []const u8 = if (kind == .leanWith) try self.uses(params[1]) else &.{};
        const body = try literal(ctx, source, params[count - 1]) orelse
            return ctx.failAt(source.nodePosition(params[count - 1]), "the text of a Lean block must be a string literal", .{});
        const imports = importsOf(body.text);
        if (imports.embed)
            return ctx.failAt(source.nodePosition(node), "import another Lean block with leanWith(..., .{{ .uses = &.{{...}} }}, ...) instead of 'import LeanZigEmbed...'", .{});
        const id = try std.mem.concat(gpa, u8, &.{ source.dir(), ident });
        // The generated code imports the file by its name.
        const file = std.fs.path.basename(source.file);
        const key = try std.mem.concat(gpa, []const u8, &.{ &.{ file, ident }, names, &.{body.text} });
        return .{ .{
            .id = id,
            .ident = ident,
            .module = try std.mem.concat(gpa, u8, &.{ "LeanZigEmbed.", try project.leanName(gpa, id) }),
            .source = source,
            .origin = source.nodePosition(node),
            .text = body.text,
            .map = body.map,
            .uses = names,
            .hash = try project.hashStrings(gpa, key),
            .output = try std.mem.concat(gpa, u8, &.{ source.dir(), path }),
            .needs_models = imports.models,
        }, call.ast.fn_expr };
    }
};

/// The words of the header of a Lean file, which has the imports, without white space and comments.
const Header = struct {
    text: []const u8,
    at: usize = 0,

    fn starts(self: *const Header, prefix: []const u8) bool {
        return std.mem.startsWith(u8, self.text[self.at..], prefix);
    }

    fn skip(self: *Header) void {
        var depth: usize = 0;
        while (self.at < self.text.len) {
            if (self.starts("/-")) {
                depth += 1;
                self.at += 2;
            } else if (depth > 0) {
                const closed = self.starts("-/");
                if (closed) depth -= 1;
                self.at += if (closed) 2 else 1;
            } else if (self.starts("--")) {
                self.at = std.mem.findScalarPos(u8, self.text, self.at, '\n') orelse self.text.len;
            } else if (std.mem.findScalar(u8, " \t\r\n", self.text[self.at]) != null) {
                self.at += 1;
            } else return;
        }
    }

    /// The first part of the next name or keyword, without `«` and `»`. The other parts are skipped.
    fn next(self: *Header) ?[]const u8 {
        self.skip();
        const first = self.part() orelse return null;
        while (self.starts(".")) {
            self.at += 1;
            _ = self.part() orelse break;
        }
        return first;
    }

    fn part(self: *Header) ?[]const u8 {
        if (self.starts("«")) {
            const start = self.at + "«".len;
            const end = std.mem.findPos(u8, self.text, start, "»") orelse return null;
            self.at = end + "»".len;
            return self.text[start..end];
        }
        const start = self.at;
        while (self.at < self.text.len) : (self.at += 1) {
            const c = self.text[self.at];
            if (c < 0x80 and !std.ascii.isAlphanumeric(c) and c != '_' and c != '\'' and c != '!' and c != '?') break;
            if (self.starts("«")) break;
        }
        return if (self.at == start) null else self.text[start..self.at];
    }
};

/// Whether a block imports the translation of the functions, and whether it imports another block by itself.
pub fn importsOf(text: []const u8) struct { models: bool, embed: bool } {
    var header: Header = .{ .text = text };
    var models = false;
    var embed = false;
    while (header.next()) |word| {
        const Word = enum { module, prelude, public, meta, import };
        switch (std.meta.stringToEnum(Word, word) orelse break) {
            .import => {},
            else => continue,
        }
        var top = header.next() orelse break;
        if (std.mem.eql(u8, top, "all")) top = header.next() orelse break;
        if (std.mem.eql(u8, top, "LeanZigModel") or std.mem.eql(u8, top, "LeanZigModels")) models = true;
        if (std.mem.eql(u8, top, "LeanZigEmbed")) embed = true;
    }
    return .{ .models = models, .embed = embed };
}

fn readSource(ctx: *Context, source: *const Source, out: *std.ArrayList(Block)) Fail!void {
    const tree = &source.tree;
    var reader: Reader = .{ .ctx = ctx, .source = source };
    for (0..tree.nodes.len) |i| {
        const node: Ast.Node.Index = @fromBackingInt(@intCast(i));
        const decl = tree.fullVarDecl(node) orelse continue;
        const init = decl.ast.init_node.unwrap() orelse continue;
        const name = try imported(ctx, source, init) orelse continue;
        if (std.mem.eql(u8, name, "leanfran")) try reader.addAlias(decl.ast.mut_token, tree.tokenSlice(decl.ast.mut_token + 1));
    }
    // `method` finds a call by the name of the import, so a second name for it would hide a block.
    for (0..tree.nodes.len) |i| {
        const node: Ast.Node.Index = @fromBackingInt(@intCast(i));
        const decl = tree.fullVarDecl(node) orelse continue;
        const init = reader.ungrouped(decl.ast.init_node.unwrap() orelse continue);
        if (tree.nodeTag(init) != .identifier or !reader.isAlias(tree.nodeMainToken(init))) continue;
        const name = tree.tokenSlice(decl.ast.mut_token + 1);
        return ctx.failAt(source.nodePosition(init), "{s} is a second name for leanfran; import it with 'const {s} = @import(\"leanfran\");'", .{ name, name });
    }
    var claimed: std.AutoHashMapUnmanaged(Ast.Node.Index, void) = .empty;
    for (tree.rootDecls()) |node| {
        const found, const method = try reader.block(node) orelse continue;
        try claimed.put(ctx.gpa, method, {});
        try out.append(ctx.gpa, found);
    }
    for (0..tree.nodes.len) |i| {
        const node: Ast.Node.Index = @fromBackingInt(@intCast(i));
        if (claimed.contains(node)) continue;
        const method = try reader.method(node) orelse continue;
        return ctx.failAt(source.nodePosition(node), "a Lean block must be a file-level 'pub const <name> = leanfran.{t}(...)'", .{method});
    }
}

pub fn read(ctx: *Context, sources: []const Source) Fail![]const Block {
    const gpa = ctx.gpa;
    var out: std.ArrayList(Block) = .empty;
    for (sources) |*source| try readSource(ctx, source, &out);
    var ids: std.array_hash_map.String(void) = .empty;
    var outputs: std.array_hash_map.String([]const u8) = .empty;
    for (out.items) |block| {
        // A file system may ignore the case of names.
        const lower = try std.ascii.allocLowerString(gpa, block.output);
        const entry = try outputs.getOrPut(gpa, lower);
        if (entry.found_existing)
            return ctx.failAt(block.origin, "the Lean blocks {s} and {s} have the same generated file {s}", .{ entry.value_ptr.*, block.id, block.output });
        entry.value_ptr.* = block.id;
        try ids.put(gpa, block.id, {});
    }
    for (out.items) |*block| {
        var found: std.array_hash_map.String(void) = .empty;
        for (block.uses) |name| {
            const id = try project.normalize(gpa, block.source.dir(), name);
            if (id == null or !ids.contains(id.?)) return ctx.failAt(block.origin, "unknown Lean block {s} in uses", .{name});
            try found.put(gpa, id.?, {});
        }
        block.ids = found.keys();
    }
    return out.items;
}
