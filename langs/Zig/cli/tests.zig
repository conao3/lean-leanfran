//! Unit tests of the block scanner and of the translation, on sources in memory.
const std = @import("std");
const project = @import("project.zig");
const blocks = @import("blocks.zig");
const models = @import("models.zig");
const translate = @import("translate.zig");
const testing = std.testing;

const head =
    \\const leanfran = @import("leanfran");
    \\pub const facts = leanfran.lean(@import("_lean/facts.zig"), "def same (x : Int32) : Int32 := x");
    \\
;

const Fixture = struct {
    arena: std.heap.ArenaAllocator,
    ctx: project.Context,

    fn init(self: *Fixture) void {
        self.arena = .init(testing.allocator);
        self.ctx = .{ .gpa = self.arena.allocator(), .io = testing.io, .root = std.Io.Dir.cwd(), .root_path = "/" };
    }

    fn sources(self: *Fixture, text: []const u8) project.Fail![]const project.Source {
        const gpa = self.ctx.gpa;
        const out = try gpa.alloc(project.Source, 1);
        out[0] = try project.parse(&self.ctx, "src/calc.zig", try gpa.dupeSentinel(u8, text, 0));
        return out;
    }

    fn blockCount(self: *Fixture, text: []const u8) !usize {
        return (try blocks.read(&self.ctx, try self.sources(text))).len;
    }

    fn blockError(self: *Fixture, text: []const u8, expected: []const u8) !void {
        const failed = if (self.sources(text)) |found| blocks.read(&self.ctx, found) else |err| err;
        try testing.expectError(error.Content, failed);
        try testing.expectEqualStrings(expected, self.ctx.message);
    }

    fn translation(self: *Fixture, text: []const u8, name: []const u8) !translate.Result {
        const found = try self.sources(try std.mem.concat(self.ctx.gpa, u8, &.{ head, text }));
        const all = try blocks.read(&self.ctx, found);
        const read = try models.read(&self.ctx, found, all);
        const result = try translate.functions(self.ctx.gpa, read, null, all);
        for (read.functions, result.results) |f, item| if (std.mem.eql(u8, f.name, name)) return item.?;
        return error.Missing;
    }

    fn rejects(self: *Fixture, body: []const u8, expected: []const u8) !void {
        const text = try std.fmt.allocPrint(self.ctx.gpa, "// leanfran:model refines=facts.same\npub fn f(a: u32, b: i32, c: u8, d: bool) u32 {{ {s} }}\n", .{body});
        switch (try self.translation(text, "f")) {
            .text => |lean| {
                std.debug.print("accepted: {s}\n{s}", .{ body, lean });
                return error.Accepted;
            },
            .problem => |problem| testing.expectEqualStrings(expected, problem.message) catch |err| {
                std.debug.print("body: {s}\n", .{body});
                return err;
            },
        }
    }
};

test "the map of a multiline literal is in bytes" {
    var fixture: Fixture = undefined;
    fixture.init();
    defer fixture.arena.deinit();
    const found = try fixture.sources("const lf = @import(\"leanfran\");\r\npub const myFacts = lf.leanWith(@import(\"_lean/my_facts.zig\"), .{ .uses = &.{} },\r\n    \\\\é😀\r\n  \\\\\\tb \r\n\\\\\r\n);\n");
    const all = try blocks.read(&fixture.ctx, found);
    try testing.expectEqual(1, all.len);
    try testing.expectEqualStrings("é😀\n\\tb \n", all[0].text);
    try testing.expectEqualSlices(blocks.MapEntry, &.{
        .{ .offset = 0, .line = 3, .column = 7 },
        .{ .offset = 7, .line = 4, .column = 5 },
        .{ .offset = 12, .line = 5, .column = 3 },
    }, all[0].map);
    try testing.expectEqualStrings(try project.sha256(fixture.ctx.gpa, "8:calc.zig7:myFacts12:é😀\n\\tb \n"), all[0].hash);
}

test "the hash of a block has the name of its file" {
    var fixture: Fixture = undefined;
    fixture.init();
    defer fixture.arena.deinit();
    const text = "const lf = @import(\"leanfran\");\npub const x = lf.lean(@import(\"_lean/x.zig\"), \"\");";
    var hashes: [3][]const u8 = undefined;
    for (&hashes, [_][]const u8{ "src/a.zig", "src/b.zig", "other/a.zig" }) |*hash, file| {
        const sources = try fixture.ctx.gpa.alloc(project.Source, 1);
        sources[0] = try project.parse(&fixture.ctx, file, text);
        hash.* = (try blocks.read(&fixture.ctx, sources))[0].hash;
    }
    try testing.expect(!std.mem.eql(u8, hashes[0], hashes[1]));
    try testing.expectEqualStrings(hashes[0], hashes[2]);
}

test "an import of leanfran has the scope of its constant" {
    var fixture: Fixture = undefined;
    fixture.init();
    defer fixture.arena.deinit();
    const lf = "const lf = @import(\"leanfran\");\npub const x = lf.lean(@import(\"_lean/x.zig\"), \"\");\n";
    const other = "const S = struct {\n    fn b(data: anytype) void {\n        if (true) {}\n        data.lean(1);\n    }\n};\n";
    try testing.expectEqual(1, try fixture.blockCount(lf ++
        "fn a() void {\n    {}\n    const data = @import(\"leanfran\");\n    if (true) { _ = data; }\n}\n" ++ other));
    try testing.expectEqual(1, try fixture.blockCount(other ++
        "fn a() void {\n    const data = @import(\"leanfran\");\n    _ = data;\n}\n" ++ lf));
    const message = "error: a Lean block must be a file-level 'pub const <name> = leanfran.lean(...)'";
    try fixture.blockError("fn a() void {\n    const data = @import(\"leanfran\");\n    while (true) {\n        data.lean(1);\n    }\n}", "src/calc.zig:4:9: " ++ message);
    try fixture.blockError("const S = struct {\n    fn a() void {\n        data.lean(1);\n    }\n    const data = @import(\"leanfran\");\n};", "src/calc.zig:3:9: " ++ message);
}

test "a second name for the package" {
    var fixture: Fixture = undefined;
    fixture.init();
    defer fixture.arena.deinit();
    const lf = "const lf = @import(\"leanfran\");\n";
    const call = "pub const x = lf2.lean(@import(\"_lean/x.zig\"), \"\");";
    const message = "error: lf2 is a second name for leanfran; import it with 'const lf2 = @import(\"leanfran\");'";
    try fixture.blockError(lf ++ "const lf2 = lf;\n" ++ call, "src/calc.zig:2:13: " ++ message);
    try fixture.blockError(lf ++ "const lf2: type = ((lf));\n" ++ call, "src/calc.zig:2:21: " ++ message);
    try fixture.blockError("const lf2 = lf;\n" ++ lf ++ call, "src/calc.zig:1:13: " ++ message);
    try fixture.blockError(lf ++ "const lf3 = lf2;\nconst lf2 = lf;\npub const x = lf3.lean(@import(\"_lean/x.zig\"), \"\");", "src/calc.zig:3:13: " ++ message);
    try fixture.blockError(lf ++ "const S = struct {\n    const lf2 = lf;\n};\npub const x = S.lf2.lean(@import(\"_lean/x.zig\"), \"\");", "src/calc.zig:3:17: " ++ message);
    try fixture.blockError(lf ++ "pub const x = (lf).lean(@import(\"_lean/x.zig\"), \"\");", "src/calc.zig:2:15: error: import leanfran with 'const leanfran = @import(\"leanfran\");' at the top of the file");
    // Another import is a name that the scanner knows, and the parts of the package can have names.
    try testing.expectEqual(1, try fixture.blockCount(lf ++ "const lf2 = @import(\"leanfran\");\nconst rt = lf.rt;\n" ++ call));
    // `data` is the package only in `S`.
    try testing.expectEqual(0, try fixture.blockCount("const S = struct {\n    const data = @import(\"leanfran\");\n};\nconst T = struct {\n    const data = @import(\"other\");\n    const x = data;\n};"));
}

test "the imports of a block" {
    const imports = @import("blocks.zig").importsOf;
    for ([_][]const u8{
        "import LeanZigEmbed.src.actual",
        "public import LeanZigEmbed.src.actual\ndef x := 1",
        "module\n\nprelude\npublic meta import all LeanZigEmbed.a",
        "-- one\n/- two /- three -/ import Four -/ import Std\nimport -- five\n  «LeanZigEmbed».«a b».c",
        "import/- -/LeanZigEmbed.a",
        "import Std.Data.HashMap import\tLeanZigEmbed",
    }) |text| {
        try testing.expectEqual(true, imports(text).embed);
        try testing.expectEqual(false, imports(text).models);
    }
    for ([_][]const u8{
        "",
        "import",
        "import «",
        "/- import LeanZigEmbed.a",
        "-- import LeanZigEmbed.a\nimport Std",
        "import LeanZigEmbedded\nimport My.LeanZigEmbed",
        "def text := \"\nimport LeanZigEmbed.a\n\"",
    }) |text| try testing.expectEqual(false, imports(text).embed);
    try testing.expect(imports("import Std\nimport LeanZigModels").models);
    try testing.expect(imports("import LeanZigModel.Project").models);
    try testing.expect(!imports("import LeanZigModelling").models);
}

test "positions of errors" {
    var fixture: Fixture = undefined;
    fixture.init();
    defer fixture.arena.deinit();
    const lf = "const lf = @import(\"leanfran\");\n";
    try fixture.blockError(lf ++ "const x = lf.lean(@import(\"_lean/x.zig\"), \"\");", "src/calc.zig:2:1: error: a Lean block must be a 'pub const'");
    try fixture.blockError(lf ++ "pub const aB = lf.lean(@import(\"_lean/aB.zig\"), \"\");", "src/calc.zig:2:24: error: the Lean block aB must import its generated code with @import(\"_lean/a_b.zig\")");
    try fixture.blockError(lf ++ "pub const x = lf.lean(@import(\"_lean/x.zig\"), \"a\" ++ \"b\");", "src/calc.zig:2:47: error: the text of a Lean block must be a string literal");
    try fixture.blockError(lf ++ "fn f() void { _ = lf.lean(@import(\"_lean/x.zig\"), \"\"); }", "src/calc.zig:2:19: error: a Lean block must be a file-level 'pub const <name> = leanfran.lean(...)'");
    try fixture.blockError("pub fn f( {", "src/calc.zig:1:11: error: expected type expression, found '{'");
}

test "rejected bodies" {
    var fixture: Fixture = undefined;
    fixture.init();
    defer fixture.arena.deinit();
    for ([_][2][]const u8{
        .{ "return a + c;", "expected u32, found u8" },
        .{ "return @min(a, 10) * 2;", "the type of the operand is ambiguous; write @as(u32, ...) around @min or @max" },
        .{ "const k: u32 = 10; return @min(a, k) * 2;", "the type of the operand is ambiguous; write @as(u32, ...) around @min or @max" },
        .{ "return 1 + 2;", "the type of two literals is ambiguous" },
        .{ "return 4294967296;", "4294967296 is not a value of u32" },
        .{ "return a + -1;", "-1 is not a value of u32" },
        .{ "return -a;", "unsupported negation of u32" },
        .{ "const x: i32 = b / 2; return a;", "unsupported / of signed integers" },
        .{ "return a << c;", "the amount of << must be a literal or @intCast(...)" },
        .{ "return a << 32;", "the amount 32 is not below the width of u32" },
        .{ "return a + @intCast(c);", "@intCast needs a result type; write @as(T, @intCast(...))" },
        .{ "return @truncate(b);", "unsupported @truncate from i32 to u32" },
        .{ "const x = a; return x;", "the local x needs a type" },
        .{ "const x: usize = 1; return a;", "unsupported type usize of x" },
        .{ "a = 1; return a;", "a is not a variable" },
        .{ "defer {} return a;", "unsupported syntax: defer" },
        .{ "for (0..3) |i| {} return a;", "unsupported syntax: for simple" },
        .{ "return comptime 1;", "unsupported syntax: comptime" },
        .{ "return blk: { break :blk a; };", "unsupported syntax: block two semicolon" },
        .{ "outer: while (d) { break :outer; } return a;", "unsupported label" },
        .{ "switch (c) { 1 => return a, }", "switch needs an else" },
        .{ "return @clz(a);", "unsupported builtin @clz" },
        .{ "return other(a);", "unsupported call of other" },
        .{ "return facts.same(a);", "unsupported call of facts.same" },
        .{ "return LIMIT;", "unsupported name LIMIT" },
        .{ "return 1.5;", "unsupported number 1.5" },
        .{ "if (a) return 1; return 2;", "expected bool, found u32" },
        .{ "if (d) return 1;", "the function may end without a return" },
        .{ "return a; return 1;", "unreachable code" },
        .{ "while (true) {} return a;", "unreachable code" },
        .{ "return f(a, b, c, d);", "unsupported recursion of src/calc.zig#f" },
        .{ "var x: u32 = undefined; x = 1; return x;", "unsupported name undefined" },
    }) |case| try fixture.rejects(case[0], case[1]);
}

test "expressions up to a depth of 256" {
    var fixture: Fixture = undefined;
    fixture.init();
    defer fixture.arena.deinit();
    for ([_]usize{ 256, 257, 20000 }) |terms| {
        var body: std.ArrayList(u8) = .empty;
        try body.appendSlice(fixture.ctx.gpa, "return a");
        for (1..terms) |_| try body.appendSlice(fixture.ctx.gpa, " +% a");
        try body.append(fixture.ctx.gpa, ';');
        if (terms > 256) {
            try fixture.rejects(body.items, "expression too deep");
        } else {
            try testing.expectError(error.Accepted, silent(&fixture, body.items));
        }
    }
}

fn silent(fixture: *Fixture, body: []const u8) !void {
    const text = try std.fmt.allocPrint(fixture.ctx.gpa, "// leanfran:model refines=facts.same\npub fn f(a: u32) u32 {{ {s} }}\n", .{body});
    if (try fixture.translation(text, "f") == .text) return error.Accepted;
}
