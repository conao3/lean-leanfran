//! The functions with `// leanfran:model refines=<block>.<spec> requires=<block>.<pred> ensures=<label>:<block>.<pred>`.
const std = @import("std");
const project = @import("project.zig");
const blocks = @import("blocks.zig");
const json = @import("json_io.zig");
const Allocator = std.mem.Allocator;
const Ast = std.zig.Ast;
const Context = project.Context;
const Fail = project.Fail;
const Source = project.Source;

/// Raise this when the translation of an unchanged function changes.
pub const translator_version = "2";

pub const Type = enum {
    bool,
    u8,
    u16,
    u32,
    u64,
    i8,
    i16,
    i32,
    i64,
    @"?bool",
    @"?u8",
    @"?u16",
    @"?u32",
    @"?u64",
    @"?i8",
    @"?i16",
    @"?i32",
    @"?i64",

    pub fn payload(self: Type) ?Type {
        return switch (self) {
            .@"?bool" => .bool,
            .@"?u8" => .u8,
            .@"?u16" => .u16,
            .@"?u32" => .u32,
            .@"?u64" => .u64,
            .@"?i8" => .i8,
            .@"?i16" => .i16,
            .@"?i32" => .i32,
            .@"?i64" => .i64,
            else => null,
        };
    }

    pub fn lean(self: Type) []const u8 {
        return switch (self) {
            .bool => "Bool",
            .u8 => "UInt8",
            .u16 => "UInt16",
            .u32 => "UInt32",
            .u64 => "UInt64",
            .i8 => "Int8",
            .i16 => "Int16",
            .i32 => "Int32",
            .i64 => "Int64",
            inline else => |ty| "(Option " ++ comptime ty.payload().?.lean() ++ ")",
        };
    }

    pub fn signed(self: Type) bool {
        return switch (self) {
            .i8, .i16, .i32, .i64 => true,
            else => false,
        };
    }

    pub fn width(self: Type) u7 {
        return switch (self) {
            .bool => 1,
            .u8, .i8 => 8,
            .u16, .i16 => 16,
            .u32, .i32 => 32,
            .u64, .i64 => 64,
            else => unreachable,
        };
    }

    pub fn contains(self: Type, n: i128) bool {
        if (self == .bool or self.payload() != null) return false;
        const one: i128 = 1;
        if (self.signed()) {
            const half = one << (self.width() - 1);
            return -half <= n and n < half;
        }
        return 0 <= n and n < one << self.width();
    }
};

pub const Reference = struct {
    /// The id of the block.
    block: []const u8,
    /// The reference as the source writes it.
    text: []const u8,

    /// The name of the definition: the definitions of all blocks share one namespace.
    pub fn spec(self: Reference) []const u8 {
        return self.text[std.mem.findScalar(u8, self.text, '.').? + 1 ..];
    }
};

pub const Post = struct { label: []const u8, pred: Reference };

pub const Contract = struct {
    words: []const []const u8,
    refines: ?Reference = null,
    requires: ?Reference = null,
    ensures: []const Post = &.{},
    /// Why the translation rejects the contract.
    problem: ?[]const u8 = null,

    pub fn labels(self: Contract, gpa: Allocator) Allocator.Error![]const []const u8 {
        if (self.problem != null) return &.{"model"};
        var out: std.ArrayList([]const u8) = .empty;
        if (self.refines != null) try out.append(gpa, "refines");
        for (self.ensures) |post| try out.append(gpa, post.label);
        return out.items;
    }
};

pub const Parameter = struct {
    name: []const u8,
    /// The type as the source writes it.
    text: []const u8,
    type: ?Type,
};

pub const Function = struct {
    id: []const u8,
    name: []const u8,
    /// The Lean name of the translation.
    model: []const u8,
    source: *const Source,
    node: Ast.Node.Index,
    origin: project.Position,
    params: []const Parameter,
    result_text: []const u8,
    result: ?Type,
    /// Why the declaration itself has no translation.
    problem: ?[]const u8,
    contract: ?Contract = null,
    /// The functions of the file that this function names, itself when it is recursive.
    calls: []const usize = &.{},
    hash: []const u8 = "",
};

const Declaration = struct {
    name: []const u8,
    first: Ast.TokenIndex,
    last: Ast.TokenIndex,
    name_token: Ast.TokenIndex,
    function: ?usize = null,
    uses: []const usize = &.{},
};

const Directive = struct { offset: usize, text: []const u8, token: Ast.TokenIndex };

fn isLabel(text: []const u8) bool {
    return project.isIdentifier(text) and std.ascii.isLower(text[0]) and !std.mem.eql(u8, text, "refines") and !std.mem.eql(u8, text, "model");
}

fn reference(gpa: Allocator, source: *const Source, text: []const u8) Allocator.Error!?Reference {
    var parts = std.mem.splitScalar(u8, text, '.');
    const block = parts.first();
    var count: usize = 0;
    if (!project.isIdentifier(block)) return null;
    while (parts.next()) |part| : (count += 1) if (!project.isIdentifier(part)) return null;
    if (count == 0) return null;
    return .{ .block = try std.mem.concat(gpa, u8, &.{ source.dir(), block }), .text = text };
}

fn contractOf(ctx: *Context, source: *const Source, directive: Directive) Fail!Contract {
    const gpa = ctx.gpa;
    const at = source.position(directive.offset);
    var words: std.ArrayList([]const u8) = .empty;
    var posts: std.ArrayList(Post) = .empty;
    var it = std.mem.tokenizeAny(u8, directive.text, " \t\r");
    _ = it.next();
    var out: Contract = .{ .words = &.{} };
    var seen: std.array_hash_map.String(void) = .empty;
    while (it.next()) |word| {
        try words.append(gpa, word);
        const key, const target = std.mem.cut(u8, word, "=") orelse .{ word, "" };
        const kind = std.meta.stringToEnum(enum { refines, requires, ensures }, key) orelse
            return ctx.failAt(at, "unknown word '{s}' in leanfran:model; expected refines=, requires= or ensures=", .{word});
        var name = target;
        var label: []const u8 = key;
        if (kind == .ensures) {
            label, name = std.mem.cut(u8, target, ":") orelse .{ target, "" };
        }
        const unique = if (kind == .ensures) try std.mem.concat(gpa, u8, &.{ "ensures ", label }) else key;
        if ((try seen.getOrPut(gpa, unique)).found_existing) return ctx.failAt(at, "duplicate {s} in leanfran:model", .{unique});
        const ref = try reference(gpa, source, name) orelse {
            if (out.problem == null)
                out.problem = try std.fmt.allocPrint(gpa, "invalid {s}: expected {s}", .{ word, if (kind == .ensures) "ensures=<label>:<block>.<name>" else "<block>.<name>" });
            continue;
        };
        switch (kind) {
            .refines => out.refines = ref,
            .requires => out.requires = ref,
            .ensures => {
                if (!isLabel(label) and out.problem == null)
                    out.problem = try std.fmt.allocPrint(gpa, "invalid label '{s}': a label is an identifier that starts with a lowercase letter", .{label});
                try posts.append(gpa, .{ .label = label, .pred = ref });
            },
        }
    }
    out.words = words.items;
    out.ensures = posts.items;
    if (out.problem == null and out.refines == null and posts.items.len == 0)
        out.problem = "leanfran:model needs refines= or ensures=";
    return out;
}

/// The comments `// leanfran:...` before each token. The tree has only doc comments.
fn directives(ctx: *Context, source: *const Source) Fail![]const Directive {
    var out: std.ArrayList(Directive) = .empty;
    const tree = &source.tree;
    var end: usize = 0;
    for (0..tree.tokens.len) |i| {
        const token: Ast.TokenIndex = @intCast(i);
        const start = tree.tokenStart(token);
        const tag = tree.tokenTag(token);
        const gap = source.text[end..start];
        var at: usize = 0;
        while (std.mem.findPos(u8, gap, at, "//")) |slashes| {
            const stop = std.mem.findScalarPos(u8, gap, slashes, '\n') orelse gap.len;
            const text = std.mem.trim(u8, gap[slashes + 2 .. stop], " \t\r");
            if (std.mem.startsWith(u8, text, "leanfran:")) try out.append(ctx.gpa, .{ .offset = end + slashes, .text = text, .token = token });
            at = stop;
        }
        if (tag == .eof) break;
        const slice = tree.tokenSlice(token);
        if (tag == .doc_comment or tag == .container_doc_comment) {
            if (std.mem.startsWith(u8, std.mem.trim(u8, slice[3..], " \t\r"), "leanfran:"))
                return ctx.failAt(source.tokenPosition(token), "write '// leanfran:model' with two slashes", .{});
        }
        end = start + slice.len;
    }
    return out.items;
}

pub fn typeOf(source: *const Source, node: Ast.Node.Index) ?Type {
    const tree = &source.tree;
    if (tree.nodeTag(node) == .optional_type) {
        const child = tree.nodeData(node).node;
        if (tree.nodeTag(child) != .identifier) return null;
        const name = tree.tokenSlice(tree.nodeMainToken(child));
        inline for (@typeInfo(Type).@"enum".field_names) |field| {
            if (field[0] == '?' and std.mem.eql(u8, field[1..], name)) return @field(Type, field);
        }
        return null;
    }
    if (tree.nodeTag(node) != .identifier) return null;
    return std.meta.stringToEnum(Type, tree.tokenSlice(tree.nodeMainToken(node)));
}

fn function(gpa: Allocator, source: *const Source, node: Ast.Node.Index) Allocator.Error!Function {
    const tree = &source.tree;
    var buffer: [1]Ast.Node.Index = undefined;
    const proto = tree.fullFnProto(&buffer, node).?;
    const name = tree.tokenSlice(proto.name_token.?);
    const file = source.file[0 .. source.file.len - ".zig".len];
    var problem: ?[]const u8 = null;
    if (proto.extern_export_inline_token) |token| problem = try std.fmt.allocPrint(gpa, "unsupported {s} function", .{tree.tokenSlice(token)});
    if (proto.ast.align_expr != .none or proto.ast.addrspace_expr != .none or proto.ast.section_expr != .none or proto.ast.callconv_expr != .none)
        problem = "unsupported attribute of the function";
    if (!project.isIdentifier(name)) problem = "unsupported name of the function";
    var params: std.ArrayList(Parameter) = .empty;
    var it = proto.iterate(tree);
    while (it.next()) |param| {
        const text = if (param.type_expr) |expr| tree.getNodeSource(expr) else if (param.anytype_ellipsis3) |token| tree.tokenSlice(token) else "";
        const param_name = if (param.name_token) |token| tree.tokenSlice(token) else "_";
        const known: ?Type = if (param.comptime_noalias != null) null else if (param.type_expr) |expr| typeOf(source, expr) else null;
        if (problem == null) {
            if (param.comptime_noalias) |token| {
                problem = try std.fmt.allocPrint(gpa, "unsupported {s} parameter {s}", .{ tree.tokenSlice(token), param_name });
            } else if (known == null) {
                problem = try std.fmt.allocPrint(gpa, "unsupported type {s} of the parameter {s}", .{ text, param_name });
            } else if (!project.isIdentifier(param_name)) {
                problem = try std.fmt.allocPrint(gpa, "unsupported name of the parameter {s}", .{param_name});
            }
        }
        try params.append(gpa, .{ .name = param_name, .text = text, .type = known });
    }
    const returned = proto.ast.return_type.unwrap().?;
    const fallible = tree.tokenTag(tree.firstToken(returned) - 1) == .bang;
    const result_text = try std.mem.concat(gpa, u8, &.{ if (fallible) "!" else "", tree.getNodeSource(returned) });
    const result = if (fallible) null else typeOf(source, returned);
    if (problem == null and result == null) problem = try std.fmt.allocPrint(gpa, "unsupported result type {s}", .{result_text});
    return .{
        .id = try std.fmt.allocPrint(gpa, "{s}#{s}", .{ source.file, name }),
        .name = name,
        .model = try std.fmt.allocPrint(gpa, "LeanZigModel.{s}.{s}", .{ try project.leanName(gpa, file), name }),
        .source = source,
        .node = node,
        .origin = source.tokenPosition(proto.firstToken()),
        .params = params.items,
        .result_text = result_text,
        .result = result,
        .problem = problem,
    };
}

pub const Models = struct {
    functions: []Function,

    /// The indices of the functions with a contract, by file and position.
    pub fn roots(self: Models, gpa: Allocator) Allocator.Error![]const usize {
        var out: std.ArrayList(usize) = .empty;
        for (self.functions, 0..) |f, i| if (f.contract != null) try out.append(gpa, i);
        return out.items;
    }

    /// The functions that `start` calls, directly or not, in the order that the calls are found.
    /// It has `start` only when the function is recursive.
    pub fn reachable(self: Models, gpa: Allocator, start: usize) Allocator.Error![]const usize {
        var seen: std.array_hash_map.Auto(usize, void) = .empty;
        for (self.functions[start].calls) |next| try seen.put(gpa, next, {});
        var i: usize = 0;
        while (i < seen.count()) : (i += 1) {
            for (self.functions[seen.keys()[i]].calls) |next| try seen.put(gpa, next, {});
        }
        return seen.keys();
    }
};

fn reach(gpa: Allocator, declarations: []const Declaration, start: usize) Allocator.Error![]const usize {
    var seen: std.array_hash_map.Auto(usize, void) = .empty;
    try seen.put(gpa, start, {});
    var i: usize = 0;
    while (i < seen.count()) : (i += 1) for (declarations[seen.keys()[i]].uses) |next| try seen.put(gpa, next, {});
    return seen.keys();
}

fn includeBlock(gpa: Allocator, all: []const blocks.Block, id: []const u8, seen: *std.array_hash_map.String(void), out: *std.ArrayList([]const u8)) Allocator.Error!void {
    if ((try seen.getOrPut(gpa, id)).found_existing) return;
    for (all) |block| {
        if (!std.mem.eql(u8, block.id, id)) continue;
        try out.appendSlice(gpa, &.{ id, block.hash });
        for (block.ids) |used| try includeBlock(gpa, all, used, seen, out);
    }
}

fn readSource(ctx: *Context, source: *const Source, all: []const blocks.Block, out: *std.ArrayList(Function)) Fail!void {
    const gpa = ctx.gpa;
    const tree = &source.tree;
    var declarations: std.ArrayList(Declaration) = .empty;
    var names: std.array_hash_map.String(usize) = .empty;
    var starts: std.AutoHashMapUnmanaged(Ast.TokenIndex, usize) = .empty;
    for (tree.rootDecls()) |node| {
        var buffer: [1]Ast.Node.Index = undefined;
        var found: Declaration = .{ .name = "", .first = tree.firstToken(node), .last = tree.lastToken(node), .name_token = 0 };
        if (tree.fullVarDecl(node)) |decl| {
            found.first = decl.firstToken();
            found.name_token = decl.ast.mut_token + 1;
        } else if (tree.fullFnProto(&buffer, node)) |proto| {
            found.first = proto.firstToken();
            found.name_token = proto.name_token orelse continue;
            if (tree.nodeTag(node) == .fn_decl) {
                found.function = out.items.len;
                if (proto.visib_token != null) try starts.put(gpa, found.first, out.items.len);
                try out.append(gpa, try function(gpa, source, node));
            }
        } else continue;
        found.name = tree.tokenSlice(found.name_token);
        const entry = try names.getOrPut(gpa, found.name);
        if (entry.found_existing) return ctx.failAt(source.tokenPosition(found.name_token), "duplicate declaration of {s}", .{found.name});
        entry.value_ptr.* = declarations.items.len;
        try declarations.append(gpa, found);
    }
    for (try directives(ctx, source)) |directive| {
        const at = source.position(directive.offset);
        var words = std.mem.tokenizeAny(u8, directive.text, " \t\r");
        const kind = words.next().?;
        if (!std.mem.eql(u8, kind, "leanfran:model")) return ctx.failAt(at, "unknown directive {s}", .{kind});
        var token = directive.token;
        while (tree.tokenTag(token) == .doc_comment) token += 1;
        const index = starts.get(token) orelse return ctx.failAt(at, "leanfran:model must be directly before a file-level 'pub fn'", .{});
        if (out.items[index].contract != null) return ctx.failAt(at, "duplicate leanfran:model of {s}", .{out.items[index].name});
        out.items[index].contract = try contractOf(ctx, source, directive);
    }
    for (declarations.items) |*declaration| {
        var uses: std.array_hash_map.Auto(usize, void) = .empty;
        var calls: std.array_hash_map.Auto(usize, void) = .empty;
        var token = declaration.first;
        while (token <= declaration.last) : (token += 1) {
            if (tree.tokenTag(token) != .identifier or token == declaration.name_token) continue;
            if (token > 0 and tree.tokenTag(token - 1) == .period) continue;
            const used = names.get(tree.tokenSlice(token)) orelse continue;
            try uses.put(gpa, used, {});
            if (declarations.items[used].function) |called| try calls.put(gpa, called, {});
        }
        declaration.uses = uses.keys();
        if (declaration.function) |index| out.items[index].calls = calls.keys();
    }
    for (declarations.items, 0..) |declaration, start| {
        const index = declaration.function orelse continue;
        if (out.items[index].contract == null) continue;
        var parts: std.ArrayList([]const u8) = .empty;
        try parts.appendSlice(gpa, &.{ translator_version, source.file });
        var seen: std.array_hash_map.String(void) = .empty;
        for (try reach(gpa, declarations.items, start)) |used| {
            const other = declarations.items[used];
            try parts.append(gpa, other.name);
            var token = other.first;
            while (token <= other.last) : (token += 1) {
                if (tree.tokenTag(token) != .doc_comment) try parts.append(gpa, tree.tokenSlice(token));
            }
            const contract = if (other.function) |f| out.items[f].contract orelse continue else continue;
            try parts.append(gpa, "leanfran:model");
            try parts.appendSlice(gpa, contract.words);
            if (contract.refines) |ref| try includeBlock(gpa, all, ref.block, &seen, &parts);
            if (contract.requires) |ref| try includeBlock(gpa, all, ref.block, &seen, &parts);
            for (contract.ensures) |post| try includeBlock(gpa, all, post.pred.block, &seen, &parts);
        }
        out.items[index].hash = try project.hashStrings(gpa, parts.items);
    }
}

pub fn read(ctx: *Context, sources: []const Source, all: []const blocks.Block) Fail!Models {
    var out: std.ArrayList(Function) = .empty;
    for (sources) |*source| try readSource(ctx, source, all, &out);
    return .{ .functions = out.items };
}

fn referenceValue(gpa: Allocator, ref: Reference) Allocator.Error!json.Value {
    var out: json.Object = .init(gpa);
    try out.putString("block", ref.block);
    try out.putString("spec", ref.spec());
    return out.value();
}

/// The function in the result of `scan`. `data` has what the random tests need, for a function without a translation too.
pub fn value(gpa: Allocator, f: Function) Allocator.Error!json.Value {
    const contract = f.contract.?;
    var params: std.json.Array = .init(gpa);
    var testable = f.result != null and contract.problem == null;
    for (f.params) |param| {
        var item: json.Object = .init(gpa);
        try item.putString("name", param.name);
        try item.putString("type", param.text);
        try params.append(item.value());
        if (param.type == null) testable = false;
    }
    var data: json.Object = .init(gpa);
    try data.putString("dir", f.source.dir());
    try data.putString("host_rel", f.source.file);
    try data.putString("ident", f.name);
    try data.put("params", .{ .array = params });
    try data.putString("result", f.result_text);
    try data.put("testable", .{ .bool = testable });
    if (contract.refines) |ref| try data.put("refines", try referenceValue(gpa, ref));
    if (contract.requires) |ref| try data.put("requires", try referenceValue(gpa, ref));
    var posts: std.json.Array = .init(gpa);
    for (contract.ensures) |post| {
        var item: json.Object = .init(gpa);
        try item.putString("label", post.label);
        try item.putString("block", post.pred.block);
        try item.putString("spec", post.pred.spec());
        try posts.append(item.value());
    }
    try data.put("ensures", .{ .array = posts });
    var out: json.Object = .init(gpa);
    try out.putString("id", f.id);
    try out.put("labels", try json.strings(gpa, try contract.labels(gpa)));
    try out.putString("hash", f.hash);
    try out.put("origin", try blocks.position(gpa, f.origin));
    try out.put("data", data.value());
    return out.value();
}
