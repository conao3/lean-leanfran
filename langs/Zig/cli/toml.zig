//! The value `embed.zig.paths` of leanfran.toml. The compiler checks the file; `guard` runs without it.
const std = @import("std");
const Allocator = std.mem.Allocator;
const json = @import("json_io.zig");

pub const Error = error{ Syntax, OutOfMemory };

const Path = []const []const u8;
const wanted: Path = &.{ "embed", "zig", "paths" };

const Parser = struct {
    gpa: Allocator,
    text: []const u8,
    at: usize = 0,
    found: ?json.Value = null,

    fn peek(self: *Parser) u8 {
        return if (self.at < self.text.len) self.text[self.at] else 0;
    }

    fn take(self: *Parser, prefix: []const u8) bool {
        if (!std.mem.startsWith(u8, self.text[self.at..], prefix)) return false;
        self.at += prefix.len;
        return true;
    }

    fn expect(self: *Parser, prefix: []const u8) Error!void {
        if (!self.take(prefix)) return error.Syntax;
    }

    /// Spaces, and with `lines` the line breaks and the comments.
    fn space(self: *Parser, lines: bool) void {
        while (self.at < self.text.len) switch (self.peek()) {
            ' ', '\t', '\r' => self.at += 1,
            '\n' => if (lines) {
                self.at += 1;
            } else return,
            '#' => while (self.at < self.text.len and self.peek() != '\n') {
                self.at += 1;
            },
            else => return,
        };
    }

    fn string(self: *Parser) Error![]const u8 {
        var out: std.ArrayList(u8) = .empty;
        const quote = self.peek();
        const long: []const u8 = if (quote == '"') "\"\"\"" else "'''";
        const multiline = self.take(long);
        if (!multiline) self.at += 1;
        if (multiline) {
            _ = self.take("\r");
            _ = self.take("\n");
        }
        while (self.at < self.text.len) {
            if (if (multiline) self.take(long) else self.take(long[0..1])) {
                // Up to two quotes may be directly before the end.
                while (multiline and self.peek() == quote) : (self.at += 1) try out.append(self.gpa, quote);
                return out.items;
            }
            const c = self.peek();
            if (c == '\n' and !multiline) return error.Syntax;
            self.at += 1;
            if (c != '\\' or quote == '\'') {
                try out.append(self.gpa, c);
                continue;
            }
            const escape = self.peek();
            self.at += 1;
            switch (escape) {
                'b' => try out.append(self.gpa, 8),
                't' => try out.append(self.gpa, '\t'),
                'n' => try out.append(self.gpa, '\n'),
                'f' => try out.append(self.gpa, 12),
                'r' => try out.append(self.gpa, '\r'),
                'e' => try out.append(self.gpa, 27),
                '"', '\\' => try out.append(self.gpa, escape),
                'x', 'u', 'U' => {
                    const len: usize = switch (escape) {
                        'x' => 2,
                        'u' => 4,
                        else => 8,
                    };
                    if (self.at + len > self.text.len) return error.Syntax;
                    const code = std.fmt.parseInt(u21, self.text[self.at..][0..len], 16) catch return error.Syntax;
                    self.at += len;
                    var bytes: [4]u8 = undefined;
                    const size = std.unicode.utf8Encode(code, &bytes) catch return error.Syntax;
                    try out.appendSlice(self.gpa, bytes[0..size]);
                },
                ' ', '\t', '\r', '\n' => if (multiline) {
                    while (std.ascii.isWhitespace(self.peek())) self.at += 1;
                } else return error.Syntax,
                else => return error.Syntax,
            }
        }
        return error.Syntax;
    }

    fn key(self: *Parser, base: Path) Error!Path {
        var parts: std.ArrayList([]const u8) = .empty;
        try parts.appendSlice(self.gpa, base);
        while (true) {
            self.space(false);
            if (self.peek() == '"' or self.peek() == '\'') {
                try parts.append(self.gpa, try self.string());
            } else {
                const start = self.at;
                while (std.ascii.isAlphanumeric(self.peek()) or self.peek() == '_' or self.peek() == '-') self.at += 1;
                if (start == self.at) return error.Syntax;
                try parts.append(self.gpa, self.text[start..self.at]);
            }
            self.space(false);
            if (!self.take(".")) return parts.items;
        }
    }

    fn pair(self: *Parser, base: Path) Error!void {
        const path = try self.key(base);
        try self.expect("=");
        self.space(false);
        const found = try self.value(path, 0);
        if (path.len != wanted.len) return;
        for (path, wanted) |a, b| if (!std.mem.eql(u8, a, b)) return;
        self.found = found;
    }

    /// The value; one that is neither a string nor an array is null.
    fn value(self: *Parser, path: Path, depth: usize) Error!json.Value {
        if (depth > 100) return error.Syntax;
        switch (self.peek()) {
            '"', '\'' => return .{ .string = try self.string() },
            '[' => {
                self.at += 1;
                var items: std.json.Array = .init(self.gpa);
                while (true) {
                    self.space(true);
                    if (self.take("]")) return .{ .array = items };
                    try items.append(try self.value(&.{}, depth + 1));
                    self.space(true);
                    if (self.take(",")) continue;
                    try self.expect("]");
                    return .{ .array = items };
                }
            },
            '{' => {
                self.at += 1;
                while (true) {
                    self.space(true);
                    if (self.take("}")) return .null;
                    try self.pair(path);
                    self.space(true);
                    if (self.take(",")) continue;
                    try self.expect("}");
                    return .null;
                }
            },
            else => {
                const start = self.at;
                while (self.at < self.text.len and std.mem.findScalar(u8, ",]}#\n", self.peek()) == null) self.at += 1;
                if (start == self.at) return error.Syntax;
                return .null;
            },
        }
    }

    fn document(self: *Parser) Error!void {
        var table: Path = &.{};
        while (true) {
            self.space(true);
            if (self.at >= self.text.len) return;
            if (self.take("[")) {
                const list = self.take("[");
                table = try self.key(&.{});
                try self.expect(if (list) "]]" else "]");
            } else try self.pair(table);
            self.space(false);
            if (self.at < self.text.len and self.peek() != '\n') return error.Syntax;
        }
    }
};

/// The value of `embed.zig.paths`, null without one.
pub fn paths(gpa: Allocator, text: []const u8) Error!?json.Value {
    var parser: Parser = .{ .gpa = gpa, .text = text };
    try parser.document();
    return parser.found;
}

test "paths" {
    var arena: std.heap.ArenaAllocator = .init(std.testing.allocator);
    defer arena.deinit();
    const gpa = arena.allocator();
    for ([_][]const u8{
        "[embed.zig]\npaths = [\"a\", 'b']\n",
        "x = 1979-05-27 # [embed.zig]\n[embed]\nzig.paths = [ # one\n  \"\\u0061\",\n  \"b\", # two\n]\n[embed.go]\npaths = [\"c\"]",
        "embed.zig = { paths = [\"a\", \"\"\"b\"\"\"] }\n[[require]]\nname = \"x]\"\n",
        "[ \"embed\" . zig ]\r\nother = {a = [1, {b = 2.5}]}\r\npaths = [\"a\", \"b\"]\r\n",
    }) |text| {
        const found = (try paths(gpa, text)).?;
        try std.testing.expectEqual(2, found.array.items.len);
        try std.testing.expectEqualStrings("a", found.array.items[0].string);
        try std.testing.expectEqualStrings("b", found.array.items[1].string);
    }
    try std.testing.expect(try paths(gpa, "[embed.python]\npaths = [\"a\"]\n") == null);
    try std.testing.expectError(error.Syntax, paths(gpa, "[embed.zig\npaths = 1"));
    try std.testing.expectError(error.Syntax, paths(gpa, "a = \"x\n"));
}
