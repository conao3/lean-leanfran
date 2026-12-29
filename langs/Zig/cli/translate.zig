//! `leanfran-zig translate`: the Lean translation of the functions with `// leanfran:model`.
//!
//! The translation needs the type of every expression, and takes it from the syntax alone. It rejects an expression
//! whose type Zig infers from more than its operands, such as `@min(a, 10) * 2`, where Zig multiplies a `u4`.
//! The Lean text qualifies names such as `Option.none`, because a function of the file may have the name `none`.
const std = @import("std");
const project = @import("project.zig");
const blocks = @import("blocks.zig");
const models = @import("models.zig");
const scan = @import("scan.zig");
const json = @import("json_io.zig");
const Allocator = std.mem.Allocator;
const Ast = std.zig.Ast;
const Node = Ast.Node;
const Context = project.Context;
const Function = models.Function;
const Type = models.Type;

const max_depth = 256;

const Error = error{ Rejected, OutOfMemory };

pub const Problem = struct { at: project.Position, message: []const u8 };

/// A translated expression.
const Expr = struct {
    /// The Lean term, in parentheses unless it is atomic. A term that may trap has `(← ...)`.
    text: []const u8 = "",
    /// The type, null for an integer literal and for `unreachable`.
    type: ?Type = null,
    /// The value of an integer literal.
    literal: ?i128 = null,
    /// `@panic` or `unreachable`: `text` is a term of type `M α`.
    diverges: bool = false,
    /// Whether the term has a `←`.
    effect: bool = false,
    /// Whether `type` is the type in Zig: `@min` and `@max` of a value that the compiler knows have a narrower one.
    exact: bool = true,
    /// Whether the compiler may know the value.
    known: bool = false,
};

const Local = struct { name: []const u8, lean: []const u8, type: Type, mutable: bool, known: bool };

/// The `while` around a statement.
const Loop = struct {
    state: []const Local,
    /// Whether the state starts with the value of a `return` in the loop.
    returns: bool,
    step: ?Node.Index,
    outer: ?*const Loop,
    breaks: bool = false,
};

/// Whether control reaches the end of a statement.
const Flow = enum { continues, ends };

const operators = std.StaticStringMap([]const u8).initComptime(.{
    .{ "+", "add" },      .{ "-", "sub" },              .{ "*", "mul" },
    .{ "+%", "wrapAdd" }, .{ "-%", "wrapSub" },         .{ "*%", "wrapMul" },
    .{ "+|", "satAdd" },  .{ "-|", "satSub" },          .{ "*|", "satMul" },
    .{ "/", "uDiv" },     .{ "%", "uMod" },             .{ "&", "bitAnd" },
    .{ "|", "bitOr" },    .{ "^", "bitXor" },           .{ "<<", "shl" },
    .{ ">>", "shr" },     .{ "@divTrunc", "divTrunc" }, .{ "@divFloor", "divFloor" },
    .{ "@mod", "mod" },   .{ "@rem", "rem" },
});

/// The operations that may trap.
fn traps(name: []const u8) bool {
    for ([_][]const u8{ "add", "sub", "mul", "uDiv", "uMod", "shl", "shr", "divTrunc", "divFloor", "mod", "rem" }) |other|
        if (std.mem.eql(u8, name, other)) return true;
    return false;
}

const Translator = struct {
    gpa: Allocator,
    source: *const project.Source,
    function: *const Function,
    functions: []const Function,
    out: std.ArrayList(u8) = .empty,
    locals: std.ArrayList(Local) = .empty,
    /// The Lean names of the locals so far: Lean does not shadow a mutable variable.
    names: std.array_hash_map.String(void) = .empty,
    temporaries: usize = 0,
    depth: usize = 0,
    nesting: usize = 0,
    problem: ?Problem = null,

    fn reject(self: *Translator, node: Node.Index, comptime format: []const u8, args: anytype) Error {
        self.problem = .{
            .at = self.source.nodePosition(node),
            .message = try std.fmt.allocPrint(self.gpa, format, args),
        };
        return error.Rejected;
    }

    fn print(self: *Translator, comptime format: []const u8, args: anytype) Error![]const u8 {
        return std.fmt.allocPrint(self.gpa, format, args);
    }

    fn line(self: *Translator, indent: usize, comptime format: []const u8, args: anytype) Error!void {
        try self.out.appendNTimes(self.gpa, ' ', indent);
        try self.out.print(self.gpa, format ++ "\n", args);
    }

    fn unsupported(self: *Translator, node: Node.Index) Error {
        const name = try self.gpa.dupe(u8, @tagName(self.source.tree.nodeTag(node)));
        std.mem.replaceScalar(u8, name, '_', ' ');
        return self.reject(node, "unsupported syntax: {s}", .{name});
    }

    fn token(self: *Translator, node: Node.Index) []const u8 {
        return self.source.tree.tokenSlice(self.source.tree.nodeMainToken(node));
    }

    fn fresh(self: *Translator, prefix: []const u8) Error![]const u8 {
        self.temporaries += 1;
        return self.print("{s}_{d}", .{ prefix, self.temporaries });
    }

    fn declare(self: *Translator, node: Node.Index, name: []const u8, ty: Type, mutable: bool, known: bool) Error!Local {
        if (!project.isIdentifier(name)) return self.reject(node, "unsupported name {s}", .{name});
        if (self.find(name) != null) return self.reject(node, "duplicate name {s}", .{name});
        var lean = try self.print("v_{s}", .{name});
        var count: usize = 2;
        while (self.names.contains(lean)) : (count += 1) lean = try self.print("v_{s}_{d}", .{ name, count });
        try self.names.put(self.gpa, lean, {});
        return .{ .name = name, .lean = lean, .type = ty, .mutable = mutable, .known = known };
    }

    fn find(self: *Translator, name: []const u8) ?Local {
        for (self.locals.items) |local| if (std.mem.eql(u8, local.name, name)) return local;
        return null;
    }

    // Expressions

    /// The value of `node` where the program gives it the type `ty`.
    fn coerce(self: *Translator, node: Node.Index, ty: Type) Error!Expr {
        const found = try self.expression(node, ty);
        return self.as(node, found, ty);
    }

    fn as(self: *Translator, node: Node.Index, found: Expr, ty: Type) Error!Expr {
        if (found.diverges) return self.reject(node, "unsupported unreachable value", .{});
        if (ty.payload()) |payload| {
            if (found.type != ty) {
                var value = try self.as(node, found, payload);
                value.type = ty;
                value.text = try self.print("(Option.some {s})", .{value.text});
                return value;
            }
        }
        if (found.literal) |n| {
            if (!ty.contains(n)) return self.reject(node, "{d} is not a value of {t}", .{ n, ty });
            return .{ .text = try self.print("({d} : {s})", .{ n, ty.lean() }), .type = ty, .known = true };
        }
        if (found.type.? != ty) return self.reject(node, "expected {t}, found {t}", .{ ty, found.type.? });
        var out = found;
        out.exact = true;
        return out;
    }

    /// An operand of an integer operation, whose type must be the one that Zig computes with.
    fn exactInteger(self: *Translator, node: Node.Index, found: Expr) Error!void {
        const ty = found.type orelse return self.reject(node, "the type of the operand is ambiguous", .{});
        if (ty.payload() != null) return self.reject(node, "expected an integer, found optional", .{});
        if (ty == .bool) return self.reject(node, "expected an integer, found bool", .{});
        if (!found.exact) return self.reject(node, "the type of the operand is ambiguous; write @as({t}, ...) around @min or @max", .{ty});
    }

    /// Two operands of one type. A literal takes the type of the other operand.
    fn pair(self: *Translator, node: Node.Index, lhs: Node.Index, rhs: Node.Index, left: Expr, right: Expr) Error!struct { Expr, Expr, Type } {
        if (left.diverges or right.diverges) return self.reject(node, "unsupported unreachable operand", .{});
        if (left.literal != null and right.literal != null) return self.reject(node, "the type of two literals is ambiguous", .{});
        const ty = left.type orelse right.type.?;
        return .{ try self.as(lhs, left, ty), try self.as(rhs, right, ty), ty };
    }

    fn operation(self: *Translator, node: Node.Index, op: []const u8, lhs: Node.Index, rhs: Node.Index, left: Expr, right: Expr) Error!Expr {
        const a, const b, const ty = try self.pair(node, lhs, rhs, left, right);
        // Zig computes with the wider type of the operands, so one operand with an exact type is enough.
        const narrow = !left.exact and !right.exact;
        if (left.literal == null) try self.exactInteger(lhs, if (narrow or right.literal != null) left else a);
        if (right.literal == null) try self.exactInteger(rhs, if (narrow or left.literal != null) right else b);
        const name = operators.get(op).?;
        var lean = name;
        if (std.mem.eql(u8, name, "uDiv") or std.mem.eql(u8, name, "uMod")) {
            if (ty.signed()) return self.reject(node, "unsupported {s} of signed integers", .{op});
        } else if (!ty.signed()) {
            if (std.mem.eql(u8, name, "divTrunc") or std.mem.eql(u8, name, "divFloor")) lean = "uDiv";
            if (std.mem.eql(u8, name, "mod") or std.mem.eql(u8, name, "rem")) lean = "uMod";
        }
        return self.apply(lean, a, b, ty);
    }

    fn apply(self: *Translator, name: []const u8, a: Expr, b: Expr, ty: Type) Error!Expr {
        const effect = traps(name);
        return .{
            .text = try self.print("({s}LeanZigLib.{s} {s} {s})", .{ if (effect) "← " else "", name, a.text, b.text }),
            .type = ty,
            .effect = effect or a.effect or b.effect,
            .known = a.known or b.known,
        };
    }

    /// `<<` and `>>`. The type of the amount has only the values below the width, so it is a literal or an `@intCast`.
    fn shift(self: *Translator, op: []const u8, lhs: Node.Index, rhs: Node.Index, left: Expr) Error!Expr {
        try self.exactInteger(lhs, left);
        const ty = left.type.?;
        var amount = rhs;
        while (self.source.tree.nodeTag(amount) == .grouped_expression) amount = self.source.tree.nodeData(amount).node_and_token[0];
        var buffer: [2]Node.Index = undefined;
        const right = blk: {
            if (self.source.tree.builtinCallParams(&buffer, amount)) |params| {
                if (std.mem.eql(u8, self.token(amount), "@intCast") and params.len == 1) {
                    const found = try self.expression(params[0], null);
                    if (found.literal == null and (found.diverges or found.type.? == .bool or found.type.?.payload() != null))
                        return self.reject(params[0], "expected an integer", .{});
                    break :blk found;
                }
            }
            const found = try self.expression(amount, null);
            if (found.literal == null) return self.reject(amount, "the amount of {s} must be a literal or @intCast(...)", .{op});
            break :blk found;
        };
        if (right.literal) |n| {
            if (n < 0 or n >= ty.width()) return self.reject(amount, "the amount {d} is not below the width of {t}", .{ n, ty });
        }
        const typed = if (right.literal != null) try self.as(amount, right, .u8) else right;
        return self.apply(operators.get(op).?, left, typed, ty);
    }

    fn comparison(self: *Translator, node: Node.Index, op: []const u8) Error!Expr {
        const lhs, const rhs = self.source.tree.nodeData(node).node_and_node;
        const left_null = std.mem.eql(u8, self.token(lhs), "null");
        const right_null = std.mem.eql(u8, self.token(rhs), "null");
        const first = try self.expression(if (left_null) rhs else lhs, null);
        const left = if (left_null) try self.expression(lhs, first.type) else first;
        const right = if (left_null) first else try self.expression(rhs, if (right_null) first.type else null);
        const a, const b, const ty = try self.pair(node, lhs, rhs, left, right);
        const equality = std.mem.eql(u8, op, "==") or std.mem.eql(u8, op, "!=");
        if ((ty == .bool or ty.payload() != null) and !equality) return self.reject(node, "unsupported {s} of {t}", .{ op, ty });
        return .{
            .text = if (equality)
                try self.print("({s} {s} {s})", .{ a.text, op, b.text })
            else
                try self.print("(Decidable.decide ({s} {s} {s}))", .{ a.text, op, b.text }),
            .type = .bool,
            .effect = a.effect or b.effect,
            .known = a.known or b.known,
        };
    }

    fn logical(self: *Translator, node: Node.Index, conjunction: bool) Error!Expr {
        const lhs, const rhs = self.source.tree.nodeData(node).node_and_node;
        const a = try self.coerce(lhs, .bool);
        const b = try self.coerce(rhs, .bool);
        const known = a.known or b.known;
        if (!b.effect) return .{
            .text = try self.print("({s} {s} {s})", .{ a.text, if (conjunction) "&&" else "||", b.text }),
            .type = .bool,
            .effect = a.effect,
            .known = known,
        };
        const text = if (conjunction)
            try self.print("(← if {s} then (do return {s}) else Pure.pure false)", .{ a.text, b.text })
        else
            try self.print("(← if {s} then Pure.pure true else (do return {s}))", .{ a.text, b.text });
        return .{ .text = text, .type = .bool, .effect = true, .known = known };
    }

    fn conditional(self: *Translator, node: Node.Index, result: ?Type) Error!Expr {
        const full = self.source.tree.fullIf(node).?;
        if (full.payload_token != null or full.error_token != null) return self.reject(node, "unsupported payload of if", .{});
        const no = full.ast.else_expr.unwrap() orelse return self.reject(node, "an if expression needs an else", .{});
        const yes = full.ast.then_expr;
        const condition = try self.coerce(full.ast.cond_expr, .bool);
        var left = try self.expression(yes, result);
        var right = try self.expression(no, result);
        if (left.diverges and right.diverges) return self.reject(node, "unsupported unreachable value", .{});
        const ty = result orelse left.type orelse right.type orelse
            return self.reject(node, "the type of the if expression is ambiguous", .{});
        const exact = left.exact and right.exact;
        const known = condition.known or left.known or right.known or left.literal != null or right.literal != null;
        if (!left.diverges) left = try self.as(yes, left, ty);
        if (!right.diverges) right = try self.as(no, right, ty);
        const effect = left.diverges or right.diverges or left.effect or right.effect;
        if (!effect) return .{
            .text = try self.print("(if {s} then {s} else {s})", .{ condition.text, left.text, right.text }),
            .type = ty,
            .effect = condition.effect,
            .exact = exact,
            .known = known,
        };
        return .{
            .text = try self.print("(← if {s} then {s} else {s})", .{ condition.text, try self.branch(left), try self.branch(right) }),
            .type = ty,
            .effect = true,
            .exact = exact,
            .known = known,
        };
    }

    fn branch(self: *Translator, found: Expr) Error![]const u8 {
        return if (found.diverges) found.text else self.print("(do return {s})", .{found.text});
    }

    fn builtin(self: *Translator, node: Node.Index, result: ?Type) Error!Expr {
        const tree = &self.source.tree;
        const name = self.token(node);
        var buffer: [2]Node.Index = undefined;
        const params = tree.builtinCallParams(&buffer, node).?;
        const kind = std.meta.stringToEnum(enum {
            @"@as",
            @"@intCast",
            @"@truncate",
            @"@min",
            @"@max",
            @"@divTrunc",
            @"@divFloor",
            @"@mod",
            @"@rem",
            @"@panic",
        }, name) orelse return self.reject(node, "unsupported builtin {s}", .{name});
        const count: usize = switch (kind) {
            .@"@intCast", .@"@truncate", .@"@panic" => 1,
            else => 2,
        };
        if (params.len != count) return self.reject(node, "{s} needs {d} arguments", .{ name, count });
        switch (kind) {
            .@"@as" => {
                const ty = models.typeOf(self.source, params[0]) orelse
                    return self.reject(params[0], "unsupported type {s}", .{tree.getNodeSource(params[0])});
                return self.coerce(params[1], ty);
            },
            .@"@intCast", .@"@truncate" => {
                const ty = result orelse return self.reject(node, "{s} needs a result type; write @as(T, {s}(...))", .{ name, name });
                const cast = kind == .@"@intCast";
                const found = try self.expression(params[0], null);
                if (ty.payload() != null) return self.reject(node, "expected an integer, found optional", .{});
                if (ty == .bool) return self.reject(node, "{s} cannot return bool", .{name});
                if (found.literal != null and cast) return self.as(params[0], found, ty);
                if (found.diverges) return self.reject(params[0], "unsupported unreachable operand", .{});
                try self.exactInteger(params[0], found);
                const from = found.type.?;
                if (!cast and (from.signed() != ty.signed() or from.width() < ty.width()))
                    return self.reject(node, "unsupported @truncate from {t} to {t}", .{ from, ty });
                return .{
                    .text = try self.print("({s}LeanZigLib.{s} {s} {s})", .{
                        if (cast) "← " else "",
                        if (cast) "intCast" else "truncate",
                        ty.lean(),
                        found.text,
                    }),
                    .type = ty,
                    .effect = cast or found.effect,
                    .known = found.known,
                };
            },
            .@"@min", .@"@max" => {
                const left = try self.expression(params[0], null);
                const right = try self.expression(params[1], null);
                const a, const b, const ty = try self.pair(node, params[0], params[1], left, right);
                if (ty.payload() != null) return self.reject(node, "expected an integer, found optional", .{});
                if (ty == .bool) return self.reject(node, "expected an integer, found bool", .{});
                var out = try self.apply(if (kind == .@"@min") "min" else "max", a, b, ty);
                out.exact = left.exact and right.exact and !a.known and !b.known;
                return out;
            },
            .@"@divTrunc", .@"@divFloor", .@"@mod", .@"@rem" => {
                const left = try self.expression(params[0], null);
                const right = try self.expression(params[1], null);
                return self.operation(node, name, params[0], params[1], left, right);
            },
            .@"@panic" => {
                var ignored: Context = .{ .gpa = self.gpa, .io = undefined, .root = undefined, .root_path = "" };
                const message = blocks.literal(&ignored, self.source, params[0]) catch |err| switch (err) {
                    error.OutOfMemory => return error.OutOfMemory,
                    error.Content => return self.reject(params[0], "invalid message of @panic", .{}),
                } orelse return self.reject(params[0], "the message of @panic must be a string literal", .{});
                return .{ .text = try self.print("(LeanZigLib.panic {s})", .{try leanString(self.gpa, message.text)}), .diverges = true, .effect = true };
            },
        }
    }

    fn call(self: *Translator, node: Node.Index) Error!Expr {
        const tree = &self.source.tree;
        var buffer: [1]Node.Index = undefined;
        const full = tree.fullCall(&buffer, node).?;
        if (tree.nodeTag(full.ast.fn_expr) != .identifier)
            return self.reject(node, "unsupported call of {s}", .{tree.getNodeSource(full.ast.fn_expr)});
        const name = self.token(full.ast.fn_expr);
        const callee = for (self.functions) |*f| {
            if (f.source == self.source and std.mem.eql(u8, f.name, name)) break f;
        } else return self.reject(node, "unsupported call of {s}", .{name});
        if (callee.params.len != full.ast.params.len)
            return self.reject(node, "{s} takes {d} arguments", .{ name, callee.params.len });
        var text: std.ArrayList(u8) = .empty;
        try text.print(self.gpa, "(← {s}", .{callee.model});
        // `params` may be in `buffer`, which stays valid here.
        for (full.ast.params, callee.params) |param, expected| {
            const argument = try self.coerce(param, expected.type.?);
            try text.print(self.gpa, " {s}", .{argument.text});
        }
        try text.append(self.gpa, ')');
        return .{ .text = text.items, .type = callee.result.?, .effect = true };
    }

    /// `result` is the type that the place of the expression gives to `@intCast` and `@truncate`.
    fn expression(self: *Translator, node: Node.Index, result: ?Type) Error!Expr {
        self.depth += 1;
        defer self.depth -= 1;
        if (self.depth > max_depth) return self.reject(self.function.node, "expression too deep", .{});
        const tree = &self.source.tree;
        switch (tree.nodeTag(node)) {
            .grouped_expression => return self.expression(tree.nodeData(node).node_and_token[0], result),
            .number_literal => return switch (std.zig.parseNumberLiteral(self.token(node))) {
                .int => |n| .{ .literal = n },
                else => self.reject(node, "unsupported number {s}", .{self.token(node)}),
            },
            .identifier => {
                const name = self.token(node);
                if (std.mem.eql(u8, name, "null")) {
                    const ty = result orelse return self.reject(node, "null needs an optional type", .{});
                    if (ty.payload() == null) return self.reject(node, "null needs an optional type", .{});
                    return .{ .text = try self.print("(Option.none : {s})", .{ty.lean()}), .type = ty, .known = true };
                }
                if (std.mem.eql(u8, name, "true") or std.mem.eql(u8, name, "false"))
                    return .{ .text = name, .type = .bool, .known = true };
                const local = self.find(name) orelse return self.reject(node, "unsupported name {s}", .{name});
                return .{ .text = local.lean, .type = local.type, .known = local.known };
            },
            .unreachable_literal => return .{ .text = "LeanZigLib.unreachableTrap", .diverges = true, .effect = true },
            .negation, .negation_wrap, .bit_not => |tag| {
                const operand = tree.nodeData(node).node;
                const found = try self.expression(operand, null);
                if (found.literal) |n| {
                    if (tag == .negation) return .{ .literal = -n };
                    return self.reject(node, "the type of the literal is ambiguous", .{});
                }
                if (found.diverges) return self.reject(operand, "unsupported unreachable operand", .{});
                try self.exactInteger(operand, found);
                if (tag == .negation and !found.type.?.signed()) return self.reject(node, "unsupported negation of {t}", .{found.type.?});
                return .{
                    .text = try self.print("({s} {s})", .{ switch (tag) {
                        .negation => "← LeanZigLib.neg",
                        .negation_wrap => "LeanZigLib.wrapNeg",
                        else => "LeanZigLib.bitNot",
                    }, found.text }),
                    .type = found.type,
                    .effect = tag == .negation or found.effect,
                    .known = found.known,
                };
            },
            .bool_not => {
                var found = try self.coerce(tree.nodeData(node).node, .bool);
                found.text = try self.print("(!{s})", .{found.text});
                return found;
            },
            .bool_and => return self.logical(node, true),
            .bool_or => return self.logical(node, false),
            .equal_equal => return self.comparison(node, "=="),
            .bang_equal => return self.comparison(node, "!="),
            .less_than => return self.comparison(node, "<"),
            .greater_than => return self.comparison(node, ">"),
            .less_or_equal => return self.comparison(node, "≤"),
            .greater_or_equal => return self.comparison(node, "≥"),
            .add, .sub, .mul, .div, .mod, .add_wrap, .sub_wrap, .mul_wrap, .add_sat, .sub_sat, .mul_sat, .bit_and, .bit_or, .bit_xor => {
                const lhs, const rhs = tree.nodeData(node).node_and_node;
                const left = try self.expression(lhs, null);
                const right = try self.expression(rhs, null);
                return self.operation(node, self.token(node), lhs, rhs, left, right);
            },
            .shl, .shr => {
                const lhs, const rhs = tree.nodeData(node).node_and_node;
                return self.shift(self.token(node), lhs, rhs, try self.expression(lhs, null));
            },
            .unwrap_optional, .@"orelse" => |tag| {
                const lhs = if (tag == .unwrap_optional) tree.nodeData(node).node_and_token[0] else tree.nodeData(node).node_and_node[0];
                const value = try self.expression(lhs, null);
                const ty = if (value.type) |t| t.payload() else null;
                const payload = ty orelse return self.reject(lhs, "expected an optional", .{});
                if (tag == .unwrap_optional) return .{
                    .text = try self.print("(← LeanZigLib.unwrap {s})", .{value.text}),
                    .type = payload,
                    .effect = true,
                    .known = value.known,
                };
                const rhs = tree.nodeData(node).node_and_node[1];
                var fallback = try self.expression(rhs, payload);
                if (!fallback.diverges) fallback = try self.as(rhs, fallback, payload);
                return .{
                    .text = try self.print("(← LeanZigLib.orElse {s} (fun _ => {s}))", .{ value.text, try self.branch(fallback) }),
                    .type = payload,
                    .effect = true,
                    .known = value.known or fallback.known,
                };
            },
            .@"switch", .switch_comma => return self.switchExpression(node, result),
            .if_simple, .@"if" => return self.conditional(node, result),
            .builtin_call_two, .builtin_call_two_comma, .builtin_call, .builtin_call_comma => return self.builtin(node, result),
            .call_one, .call_one_comma, .call, .call_comma => return self.call(node),
            else => return self.unsupported(node),
        }
    }

    // Statements

    /// A `return` of the function with the value `text`, null for one from the state of an inner loop.
    fn giveBack(self: *Translator, indent: usize, loop: ?*const Loop, text: []const u8) Error!void {
        if (loop) |inner| {
            const some = try self.print("(Option.some {s})", .{text});
            return self.line(indent, "return ForInStep.done {s}", .{try self.state(inner, some)});
        }
        return self.line(indent, "return {s}", .{text});
    }

    /// The state of the loop as a tuple, with `returned` before the variables if the loop has a `return`.
    fn state(self: *Translator, loop: *const Loop, returned: []const u8) Error![]const u8 {
        var items: std.ArrayList([]const u8) = .empty;
        if (loop.returns) try items.append(self.gpa, returned);
        for (loop.state) |local| try items.append(self.gpa, local.lean);
        const text = try std.mem.join(self.gpa, ", ", items.items);
        return if (items.items.len == 1 and !loop.returns) text else self.print("({s})", .{text});
    }

    fn stateType(self: *Translator, loop: *const Loop) Error![]const u8 {
        var items: std.ArrayList([]const u8) = .empty;
        if (loop.returns) try items.append(self.gpa, try self.print("Option {s}", .{self.function.result.?.lean()}));
        for (loop.state) |local| try items.append(self.gpa, local.type.lean());
        return if (items.items.len == 0) "Unit" else std.mem.join(self.gpa, " × ", items.items);
    }

    fn component(self: *Translator, loop: *const Loop, name: []const u8, index: usize) Error![]const u8 {
        const count = loop.state.len + @intFromBool(loop.returns);
        var text: std.ArrayList(u8) = .empty;
        try text.appendSlice(self.gpa, name);
        for (0..index) |_| try text.appendSlice(self.gpa, ".2");
        if (index + 1 < count) try text.appendSlice(self.gpa, ".1");
        return text.items;
    }

    fn block(self: *Translator, indent: usize, node: Node.Index, loop: ?*Loop) Error!Flow {
        var buffer: [2]Node.Index = undefined;
        const list = self.source.tree.blockStatements(&buffer, node) orelse return self.statement(indent, node, loop);
        const depth = self.locals.items.len;
        defer self.locals.shrinkRetainingCapacity(depth);
        self.nesting += 1;
        defer self.nesting -= 1;
        if (self.nesting > max_depth) return self.reject(self.function.node, "expression too deep", .{});
        // `list` may be in `buffer`, which stays valid here.
        for (list, 0..) |item, i| {
            if (try self.statement(indent, item, loop) == .ends) {
                if (i + 1 < list.len) return self.reject(list[i + 1], "unreachable code", .{});
                return .ends;
            }
        }
        return .continues;
    }

    /// The statements of a branch, which Lean needs even when there are none.
    fn body(self: *Translator, indent: usize, node: Node.Index, loop: ?*Loop) Error!Flow {
        const flow = try self.block(indent, node, loop);
        if (flow == .continues) try self.line(indent, "Pure.pure ()", .{});
        return flow;
    }

    fn assign(self: *Translator, indent: usize, node: Node.Index) Error!void {
        const tree = &self.source.tree;
        const lhs, const rhs = tree.nodeData(node).node_and_node;
        const op = self.token(node);
        if (tree.nodeTag(lhs) != .identifier) return self.reject(lhs, "unsupported assignment to {s}", .{tree.getNodeSource(lhs)});
        const name = self.token(lhs);
        if (std.mem.eql(u8, name, "_") and tree.nodeTag(node) == .assign) {
            const found = try self.expression(rhs, null);
            const ty = found.type orelse return self.reject(rhs, "the type of the value is ambiguous", .{});
            return self.line(indent, "let _ : {s} := {s}", .{ ty.lean(), found.text });
        }
        const local = self.find(name) orelse return self.reject(lhs, "unsupported assignment to {s}", .{name});
        if (!local.mutable) return self.reject(lhs, "{s} is not a variable", .{name});
        const value = switch (tree.nodeTag(node)) {
            .assign => try self.coerce(rhs, local.type),
            .assign_shl, .assign_shr => try self.shift(op[0 .. op.len - 1], lhs, rhs, .{ .text = local.lean, .type = local.type }),
            .assign_shl_sat => return self.unsupported(node),
            else => try self.operation(node, op[0 .. op.len - 1], lhs, rhs, .{ .text = local.lean, .type = local.type }, try self.coerce(rhs, local.type)),
        };
        return self.line(indent, "{s} := {s}", .{ local.lean, value.text });
    }

    fn variable(self: *Translator, indent: usize, node: Node.Index) Error!void {
        const tree = &self.source.tree;
        const decl = tree.fullVarDecl(node).?;
        const name = tree.tokenSlice(decl.ast.mut_token + 1);
        if (decl.comptime_token != null or decl.extern_export_token != null or decl.threadlocal_token != null or
            decl.ast.align_node != .none or decl.ast.addrspace_node != .none or decl.ast.section_node != .none)
            return self.reject(node, "unsupported declaration of {s}", .{name});
        const type_node = decl.ast.type_node.unwrap() orelse return self.reject(node, "the local {s} needs a type", .{name});
        const ty = models.typeOf(self.source, type_node) orelse
            return self.reject(type_node, "unsupported type {s} of {s}", .{ tree.getNodeSource(type_node), name });
        const init = decl.ast.init_node.unwrap() orelse return self.reject(node, "{s} needs a value", .{name});
        const mutable = tree.tokenTag(decl.ast.mut_token) == .keyword_var;
        const value = try self.coerce(init, ty);
        const local = try self.declare(node, name, ty, mutable, !mutable and value.known);
        try self.line(indent, "let {s}{s} : {s} := {s}", .{ if (mutable) "mut " else "", local.lean, ty.lean(), value.text });
        try self.locals.append(self.gpa, local);
    }

    fn conditionalStatement(self: *Translator, indent: usize, node: Node.Index, loop: ?*Loop) Error!Flow {
        const full = self.source.tree.fullIf(node).?;
        if (full.payload_token != null or full.error_token != null) return self.reject(node, "unsupported payload of if", .{});
        self.nesting += 1;
        defer self.nesting -= 1;
        if (self.nesting > max_depth) return self.reject(self.function.node, "expression too deep", .{});
        const condition = try self.coerce(full.ast.cond_expr, .bool);
        try self.line(indent, "if {s} then", .{condition.text});
        const yes = try self.body(indent + 2, full.ast.then_expr, loop);
        const other = full.ast.else_expr.unwrap() orelse return .continues;
        try self.line(indent, "else", .{});
        const no = try self.body(indent + 2, other, loop);
        return if (yes == .ends and no == .ends) .ends else .continues;
    }

    const Arm = struct { predicate: []const u8, target: Node.Index };
    const Switch = struct { value: Expr, name: []const u8, arms: []const Arm, other: Node.Index };

    fn switchCases(self: *Translator, node: Node.Index) Error!Switch {
        const tree = &self.source.tree;
        const full = tree.fullSwitch(node).?;
        if (full.label_token != null) return self.reject(node, "unsupported label", .{});
        const operand = full.ast.condition;
        const found = try self.expression(operand, null);
        if (found.diverges) return self.reject(operand, "unsupported unreachable operand", .{});
        if (found.type != .bool) try self.exactInteger(operand, found);
        const ty = found.type.?;
        var seen_true = false;
        var seen_false = false;
        const name = try self.fresh("switch");
        var arms: std.ArrayList(Arm) = .empty;
        var other: ?Node.Index = null;
        for (full.ast.cases) |item| {
            const case = tree.fullSwitchCase(item).?;
            if (case.inline_token != null) return self.reject(item, "unsupported inline case", .{});
            if (case.payload_token != null) return self.reject(item, "unsupported payload of switch", .{});
            if (case.ast.values.len == 0) {
                if (other != null) return self.reject(item, "duplicate else of switch", .{});
                other = case.ast.target_expr;
                continue;
            }
            var tests: std.ArrayList([]const u8) = .empty;
            for (case.ast.values) |value| {
                if (ty == .bool) {
                    const text = self.token(value);
                    const positive = std.mem.eql(u8, text, "true");
                    if (!positive and !std.mem.eql(u8, text, "false")) return self.reject(value, "expected a boolean literal", .{});
                    const seen = if (positive) &seen_true else &seen_false;
                    if (seen.*) return self.reject(value, "duplicate boolean case", .{});
                    seen.* = true;
                    try tests.append(self.gpa, try self.print("({s} == {s})", .{ name, text }));
                } else if (tree.nodeTag(value) == .switch_range) {
                    const low, const high = tree.nodeData(value).node_and_node;
                    const from = try self.caseValue(low, ty);
                    const to = try self.caseValue(high, ty);
                    try tests.append(self.gpa, try self.print("(Decidable.decide ({s} ≤ {s}) && Decidable.decide ({s} ≤ {s}))", .{ from, name, name, to }));
                } else try tests.append(self.gpa, try self.print("({s} == {s})", .{ name, try self.caseValue(value, ty) }));
            }
            try arms.append(self.gpa, .{ .predicate = try std.mem.join(self.gpa, " || ", tests.items), .target = case.ast.target_expr });
        }
        if (seen_true and seen_false) {
            if (other != null) return self.reject(node, "unreachable else of switch", .{});
            other = arms.pop().?.target;
        }
        return .{
            .value = found,
            .name = name,
            .arms = arms.items,
            .other = other orelse return self.reject(node, "switch needs an else", .{}),
        };
    }

    fn switchExpression(self: *Translator, node: Node.Index, result: ?Type) Error!Expr {
        const cases = try self.switchCases(node);
        var fallback = try self.expression(cases.other, result);
        const ty = result orelse fallback.type orelse return self.reject(node, "switch needs a result type", .{});
        if (!fallback.diverges) fallback = try self.as(cases.other, fallback, ty);
        var code: std.ArrayList(u8) = .empty;
        try code.print(self.gpa, "(← do let {s} := {s}; ", .{ cases.name, cases.value.text });
        for (cases.arms) |arm| {
            var value = try self.expression(arm.target, ty);
            if (!value.diverges) value = try self.as(arm.target, value, ty);
            try code.print(self.gpa, "if {s} then {s} else ", .{ arm.predicate, try self.branch(value) });
        }
        try code.print(self.gpa, "{s})", .{try self.branch(fallback)});
        return .{ .text = code.items, .type = ty, .effect = true, .known = true };
    }

    fn switchStatement(self: *Translator, indent: usize, node: Node.Index, loop: ?*Loop) Error!Flow {
        const cases = try self.switchCases(node);
        try self.line(indent, "let {s} : {s} := {s}", .{ cases.name, cases.value.type.?.lean(), cases.value.text });
        var flow: Flow = .ends;
        var first = true;
        for (cases.arms) |arm| {
            try self.line(indent, "{s}if {s} then", .{ if (first) "" else "else ", arm.predicate });
            first = false;
            if (try self.body(indent + 2, arm.target, loop) == .continues) flow = .continues;
        }
        const target = cases.other;
        if (first) return self.block(indent, target, loop);
        try self.line(indent, "else", .{});
        if (try self.body(indent + 2, target, loop) == .continues) flow = .continues;
        return flow;
    }

    fn caseValue(self: *Translator, node: Node.Index, ty: Type) Error![]const u8 {
        const found = try self.expression(node, null);
        if (found.literal == null) return self.reject(node, "a case of switch must be an integer literal", .{});
        return (try self.as(node, found, ty)).text;
    }

    fn whileStatement(self: *Translator, indent: usize, node: Node.Index, outer: ?*Loop) Error!Flow {
        const tree = &self.source.tree;
        const full = tree.fullWhile(node).?;
        if (full.label_token != null) return self.reject(node, "unsupported label", .{});
        if (full.inline_token != null) return self.reject(node, "unsupported inline while", .{});
        if (full.payload_token != null or full.error_token != null) return self.reject(node, "unsupported payload of while", .{});
        if (full.ast.else_expr != .none) return self.reject(node, "unsupported else of while", .{});
        self.nesting += 1;
        defer self.nesting -= 1;
        if (self.nesting > max_depth) return self.reject(self.function.node, "expression too deep", .{});

        // Zig has no shadowing, so a name that the loop assigns to is the local around it or one inside.
        var assigned: std.array_hash_map.String(void) = .empty;
        var loop: Loop = .{ .state = &.{}, .returns = false, .step = full.ast.cont_expr.unwrap(), .outer = outer };
        for (tree.firstToken(node)..tree.lastToken(node) + 1) |i| {
            const at: Ast.TokenIndex = @intCast(i);
            switch (tree.tokenTag(at)) {
                .keyword_return => loop.returns = true,
                .identifier => if (isAssignment(tree.tokenTag(at + 1))) try assigned.put(self.gpa, tree.tokenSlice(at), {}),
                else => {},
            }
        }
        var variables: std.ArrayList(Local) = .empty;
        for (self.locals.items) |local| {
            if (local.mutable and assigned.contains(local.name)) try variables.append(self.gpa, local);
        }
        loop.state = variables.items;

        const name = try self.fresh("state");
        const result = self.function.result.?.lean();
        const none = try self.print("(Option.none : Option {s})", .{result});
        const again = try self.state(&loop, none);
        try self.line(indent, "let {s} ← LeanZigLib.loop LeanZigLib.loopFuel {s} (fun ({s} : {s}) => do", .{
            name, again, name, try self.stateType(&loop),
        });
        const inner = indent + 4;
        for (loop.state, 0..) |local, i| try self.line(inner, "let mut {s} : {s} := {s}", .{
            local.lean, local.type.lean(), try self.component(&loop, name, i + @intFromBool(loop.returns)),
        });
        const condition = try self.coerce(full.ast.cond_expr, .bool);
        const forever = std.mem.eql(u8, condition.text, "true");
        try self.line(inner, "if {s} then", .{condition.text});
        if (try self.block(inner + 2, full.ast.then_expr, &loop) == .continues) try self.next(inner + 2, &loop);
        try self.line(inner, "else", .{});
        try self.line(inner + 2, "return ForInStep.done {s})", .{again});

        for (loop.state, 0..) |local, i| try self.line(indent, "{s} := {s}", .{
            local.lean, try self.component(&loop, name, i + @intFromBool(loop.returns)),
        });
        const endless = forever and !loop.breaks;
        if (loop.returns) {
            const value = try self.fresh("result");
            const returned = try self.component(&loop, name, 0);
            try self.line(indent, "if let Option.some {s} := {s} then", .{ value, returned });
            try self.giveBack(indent + 2, outer, value);
        }
        if (endless) try self.line(indent, "LeanZigLib.unreachableTrap", .{});
        return if (endless) .ends else .continues;
    }

    /// The step of the loop, and the next iteration.
    fn next(self: *Translator, indent: usize, loop: *Loop) Error!void {
        if (loop.step) |step| {
            var node = step;
            while (self.source.tree.nodeTag(node) == .grouped_expression) node = self.source.tree.nodeData(node).node_and_token[0];
            var buffer: [2]Node.Index = undefined;
            const list: []const Node.Index = self.source.tree.blockStatements(&buffer, node) orelse &.{node};
            for (list) |item| {
                if (!isAssignment(self.source.tree.tokenTag(self.source.tree.nodeMainToken(item))))
                    return self.reject(item, "the step of while must be assignments", .{});
                try self.assign(indent, item);
            }
        }
        const none = try self.print("(Option.none : Option {s})", .{self.function.result.?.lean()});
        try self.line(indent, "return ForInStep.yield {s}", .{try self.state(loop, none)});
    }

    fn statement(self: *Translator, indent: usize, node: Node.Index, loop: ?*Loop) Error!Flow {
        const tree = &self.source.tree;
        switch (tree.nodeTag(node)) {
            .global_var_decl, .local_var_decl, .simple_var_decl, .aligned_var_decl => {
                try self.variable(indent, node);
                return .continues;
            },
            .assign,
            .assign_add,
            .assign_sub,
            .assign_mul,
            .assign_div,
            .assign_mod,
            .assign_add_wrap,
            .assign_sub_wrap,
            .assign_mul_wrap,
            .assign_add_sat,
            .assign_sub_sat,
            .assign_mul_sat,
            .assign_bit_and,
            .assign_bit_or,
            .assign_bit_xor,
            .assign_shl,
            .assign_shr,
            .assign_shl_sat,
            => {
                try self.assign(indent, node);
                return .continues;
            },
            .if_simple, .@"if" => return self.conditionalStatement(indent, node, loop),
            .@"switch", .switch_comma => return self.switchStatement(indent, node, loop),
            .while_simple, .while_cont, .@"while" => return self.whileStatement(indent, node, loop),
            .block_two, .block_two_semicolon, .block, .block_semicolon => {
                const first = tree.firstToken(node);
                if (tree.tokenTag(first) != .l_brace) return self.reject(node, "unsupported label", .{});
                return self.block(indent, node, loop);
            },
            .@"return" => {
                const operand = tree.nodeData(node).opt_node.unwrap() orelse return self.reject(node, "return needs a value", .{});
                const value = try self.coerce(operand, self.function.result.?);
                try self.giveBack(indent, loop, value.text);
                return .ends;
            },
            .@"break", .@"continue" => |tag| {
                const label, const value = tree.nodeData(node).opt_token_and_opt_node;
                if (label != .none or value != .none) return self.reject(node, "unsupported label or value of {t}", .{tag});
                const inner = loop orelse return self.reject(node, "{t} outside a loop", .{tag});
                if (tag == .@"continue") {
                    try self.next(indent, inner);
                } else {
                    inner.breaks = true;
                    const none = try self.print("(Option.none : Option {s})", .{self.function.result.?.lean()});
                    try self.line(indent, "return ForInStep.done {s}", .{try self.state(inner, none)});
                }
                return .ends;
            },
            .unreachable_literal, .builtin_call_two, .builtin_call_two_comma, .builtin_call, .builtin_call_comma => {
                const found = try self.expression(node, null);
                if (!found.diverges) return self.reject(node, "the value of {s} is unused", .{self.token(node)});
                try self.line(indent, "{s}", .{found.text});
                return .ends;
            },
            else => return self.unsupported(node),
        }
    }

    fn definition(self: *Translator) Error![]const u8 {
        const f = self.function;
        if (f.problem) |problem| return self.reject(f.node, "{s}", .{problem});
        if (f.contract) |contract| if (contract.problem) |problem| return self.reject(f.node, "{s}", .{problem});
        var signature: std.ArrayList(u8) = .empty;
        var arguments: std.ArrayList(u8) = .empty;
        for (f.params) |param| {
            const local = if (std.mem.eql(u8, param.name, "_"))
                Local{ .name = "", .lean = try self.fresh("unused"), .type = param.type.?, .mutable = false, .known = false }
            else
                try self.declare(f.node, param.name, param.type.?, false, false);
            try self.locals.append(self.gpa, local);
            try signature.print(self.gpa, " ({s} : {s})", .{ local.lean, param.type.?.lean() });
            try arguments.print(self.gpa, " {s}", .{local.lean});
        }
        try self.line(0, "def {s}{s} : LeanZigLib.M {s} := do", .{ f.model, signature.items, f.result.?.lean() });
        const body_node = self.source.tree.nodeData(f.node).node_and_node[1];
        if (try self.block(2, body_node, null) == .continues)
            return self.reject(f.node, "the function may end without a return", .{});
        try self.line(0, "", .{});
        const contract = f.contract orelse return self.out.items;
        var quantified: std.ArrayList(u8) = .empty;
        if (f.params.len > 0) try quantified.print(self.gpa, "∀{s}, ", .{signature.items});
        if (contract.requires) |ref| try quantified.print(self.gpa, "(_root_.{s}{s}) = true → ", .{ ref.spec(), arguments.items });
        if (contract.refines) |ref| {
            try self.line(0, "def {s}.obligation.refines : Prop :=", .{f.model});
            try self.line(2, "{s}{s}{s} = Except.ok (_root_.{s}{s})", .{ quantified.items, f.model, arguments.items, ref.spec(), arguments.items });
            try self.line(0, "", .{});
        }
        for (contract.ensures) |post| {
            try self.line(0, "def {s}.obligation.{s} : Prop :=", .{ f.model, post.label });
            try self.line(2, "{s}LeanZigLib.Ensures ({s}{s}) (_root_.{s}{s})", .{ quantified.items, f.model, arguments.items, post.pred.spec(), arguments.items });
            try self.line(0, "", .{});
        }
        return self.out.items;
    }
};

fn isAssignment(tag: std.zig.Token.Tag) bool {
    return switch (tag) {
        .equal,
        .plus_equal,
        .minus_equal,
        .asterisk_equal,
        .slash_equal,
        .percent_equal,
        .plus_percent_equal,
        .minus_percent_equal,
        .asterisk_percent_equal,
        .plus_pipe_equal,
        .minus_pipe_equal,
        .asterisk_pipe_equal,
        .ampersand_equal,
        .pipe_equal,
        .caret_equal,
        .angle_bracket_angle_bracket_left_equal,
        .angle_bracket_angle_bracket_right_equal,
        .angle_bracket_angle_bracket_left_pipe_equal,
        => true,
        else => false,
    };
}

fn leanString(gpa: Allocator, text: []const u8) Allocator.Error![]const u8 {
    var out: std.ArrayList(u8) = .empty;
    try out.append(gpa, '"');
    for (text) |c| switch (c) {
        '"', '\\' => try out.appendSlice(gpa, &.{ '\\', c }),
        '\n' => try out.appendSlice(gpa, "\\n"),
        '\t' => try out.appendSlice(gpa, "\\t"),
        0...8, 11...31, 127 => try out.print(gpa, "\\x{x:0>2}", .{c}),
        else => try out.append(gpa, c),
    };
    try out.append(gpa, '"');
    return out.items;
}

pub const Result = union(enum) {
    /// The Lean text of the definition and of its obligations.
    text: []const u8,
    problem: Problem,
};

/// Whether the result of a block has a definition. All definitions are in `defs`; the other lists have the generated
/// functions only.
fn defines(result: json.Value, name: []const u8) bool {
    const summary = json.field(result, "summary") orelse return false;
    if (json.field(summary, "defs")) |defs| {
        if (defs != .array) return false;
        for (defs.array.items) |item| if (item == .string and std.mem.eql(u8, item.string, name)) return true;
        return false;
    }
    for ([_][]const u8{ "public", "raw" }) |key| {
        const rows = json.field(summary, key) orelse continue;
        if (rows != .array) continue;
        for (rows.array.items) |row| {
            const lean = json.field(row, "lean") orelse continue;
            if (lean == .string and std.mem.eql(u8, lean.string, name)) return true;
        }
    }
    return false;
}

/// The translation of `found.functions[index]`. A failed function in `results` is an error of those that call it.
fn one(gpa: Allocator, found: models.Models, index: usize, results: []const ?Result, known: ?json.Value, all: []const blocks.Block) Allocator.Error!Result {
    const f = &found.functions[index];
    for (try found.reachable(gpa, index)) |called| {
        if (called == index) return .{ .problem = .{ .at = f.origin, .message = try std.fmt.allocPrint(gpa, "unsupported recursion of {s}", .{f.id}) } };
    }
    if (f.problem == null and (f.contract == null or f.contract.?.problem == null)) {
        for (f.calls) |called| {
            // A recursive function has no result yet.
            const failed = if (results[called]) |result| result == .problem else true;
            if (failed) return .{ .problem = .{
                .at = f.origin,
                .message = try std.fmt.allocPrint(gpa, "calls {s}, which is unextracted", .{found.functions[called].id}),
            } };
        }
        if (f.contract) |contract| {
            var refs: std.ArrayList(models.Reference) = .empty;
            if (contract.refines) |ref| try refs.append(gpa, ref);
            if (contract.requires) |ref| try refs.append(gpa, ref);
            for (contract.ensures) |post| try refs.append(gpa, post.pred);
            for (refs.items) |ref| {
                const exists = for (all) |block| {
                    if (std.mem.eql(u8, block.id, ref.block)) break true;
                } else false;
                if (!exists) return .{ .problem = .{ .at = f.origin, .message = try std.fmt.allocPrint(gpa, "unknown Lean block {s}", .{ref.block}) } };
                if (known != null and json.field(known.?, ref.block) == null) return .{ .problem = .{
                    .at = f.origin,
                    .message = try std.fmt.allocPrint(gpa, "the Lean block {s} depends on the translation of the functions", .{ref.block}),
                } };
                // The proofs name the definition without its block, and only this block is in the hash of the function.
                if (known != null and !defines(json.field(known.?, ref.block).?, ref.spec())) return .{ .problem = .{
                    .at = f.origin,
                    .message = try std.fmt.allocPrint(gpa, "the Lean block {s} has no definition {s}", .{ ref.block, ref.spec() }),
                } };
            }
        }
    }
    var translator: Translator = .{ .gpa = gpa, .source = f.source, .function = f, .functions = found.functions };
    const text = translator.definition() catch |err| switch (err) {
        error.OutOfMemory => return error.OutOfMemory,
        error.Rejected => return .{ .problem = translator.problem.? },
    };
    return .{ .text = text };
}

pub const Order = struct {
    results: []?Result,
    /// The functions that a root needs, each after those that it calls.
    order: []const usize,
};

pub fn functions(gpa: Allocator, found: models.Models, known: ?json.Value, all: []const blocks.Block) Allocator.Error!Order {
    const results = try gpa.alloc(?Result, found.functions.len);
    @memset(results, null);
    var order: std.ArrayList(usize) = .empty;
    const entered = try gpa.alloc(bool, found.functions.len);
    @memset(entered, false);
    const Frame = struct { index: usize, next: usize = 0 };
    var stack: std.ArrayList(Frame) = .empty;
    for (try found.roots(gpa)) |root| {
        if (entered[root]) continue;
        entered[root] = true;
        try stack.append(gpa, .{ .index = root });
        while (stack.items.len > 0) {
            const top = &stack.items[stack.items.len - 1];
            const calls = found.functions[top.index].calls;
            if (top.next < calls.len) {
                const called = calls[top.next];
                top.next += 1;
                if (!entered[called]) {
                    entered[called] = true;
                    try stack.append(gpa, .{ .index = called });
                }
                continue;
            }
            const index = top.index;
            _ = stack.pop();
            results[index] = try one(gpa, found, index, results, known, all);
            try order.append(gpa, index);
        }
    }
    return .{ .results = results, .order = order.items };
}

pub fn run(ctx: *Context, request: json.Value) project.Fail!json.Value {
    const gpa = ctx.gpa;
    const scanned = try scan.read(ctx, json.field(request, "config"));
    const found = scanned.models;
    const roots = try found.roots(gpa);
    const known = json.field(request, "blocks");
    const translated = try functions(gpa, found, known, scanned.blocks);

    var out: json.Object = .init(gpa);
    try out.putInt("format", 1);
    var rows: std.json.Array = .init(gpa);
    const users = try gpa.alloc(std.ArrayList([]const u8), found.functions.len);
    @memset(users, .empty);
    var ids: std.ArrayList([]const u8) = .empty;
    for (roots) |root| {
        const f = found.functions[root];
        try ids.append(gpa, f.id);
        var row: json.Object = .init(gpa);
        try row.putString("id", f.id);
        try row.putString("model", f.model);
        var dependencies: std.ArrayList([]const u8) = .empty;
        const called = try found.reachable(gpa, root);
        for (called) |index| {
            if (index != root and found.functions[index].contract != null) try dependencies.append(gpa, found.functions[index].id);
        }
        project.sortStrings(dependencies.items);
        try row.put("dependencies", try json.strings(gpa, dependencies.items));
        switch (translated.results[root].?) {
            .problem => |problem| {
                var item = (try blocks.position(gpa, problem.at)).object;
                try item.put(gpa, "message", .{ .string = problem.message });
                try row.put("error", .{ .object = item });
            },
            .text => {
                try users[root].append(gpa, f.id);
                for (called) |index| try users[index].append(gpa, f.id);
                const contract = f.contract.?;
                if (contract.refines != null and contract.requires == null and f.params.len > 0) {
                    var item: json.Object = .init(gpa);
                    try item.putString("label", "refines");
                    try item.putString("spec", contract.refines.?.spec());
                    try item.putString("extern", try std.fmt.allocPrint(gpa, "zig:{s}", .{f.id}));
                    try row.put("csimp", try json.array(gpa, &.{item.value()}));
                }
            },
        }
        try rows.append(row.value());
    }
    var modules: std.json.Array = .init(gpa);
    var aggregates: std.json.Array = .init(gpa);
    if (roots.len > 0) {
        var text: std.ArrayList(u8) = .empty;
        try text.appendSlice(gpa, "import LeanZigLib.Zig\n");
        var imports: std.ArrayList([]const u8) = .empty;
        for (scanned.blocks) |block| {
            if (known == null or json.field(known.?, block.id) != null) try imports.append(gpa, block.module);
        }
        project.sortStrings(imports.items);
        for (imports.items) |module| try text.print(gpa, "import {s}\n", .{module});
        try text.appendSlice(gpa, "\nset_option linter.unusedVariables false\nset_option maxRecDepth 10000\n\n");
        var parts: std.json.Array = .init(gpa);
        for (translated.order) |index| {
            if (users[index].items.len == 0) continue;
            var part: json.Object = .init(gpa);
            try part.putString("text", translated.results[index].?.text);
            try part.put("functions", try json.strings(gpa, users[index].items));
            try parts.append(part.value());
        }
        var module: json.Object = .init(gpa);
        try module.putString("module", "LeanZigModel.Project");
        try module.putString("path", "LeanZigModel/Project.lean");
        try module.putString("text", text.items);
        try module.put("functions", try json.strings(gpa, ids.items));
        try module.put("parts", .{ .array = parts });
        try modules.append(module.value());
        var aggregate: json.Object = .init(gpa);
        try aggregate.putString("module", "LeanZigModels");
        try aggregate.putString("path", "LeanZigModels.lean");
        try aggregate.putString("text", "import LeanZigModel.Project\n");
        try aggregates.append(aggregate.value());
    }
    try out.put("modules", .{ .array = modules });
    try out.put("aggregates", .{ .array = aggregates });
    try out.put("functions", .{ .array = rows });
    return out.value();
}
