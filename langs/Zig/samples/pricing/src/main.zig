const std = @import("std");
const leanfran = @import("leanfran");
const Pricing = @import("generated/pricing.zig");

pub fn main(init: std.process.Init) !void {
    const gpa = init.gpa;
    var stdout = std.Io.File.stdout().writerStreaming(init.io, &.{});
    var diag: leanfran.Diagnostics = .{};
    const cx: leanfran.Call = .{ .gpa = gpa, .diag = &diag };

    const item = try leanfran.fromJson(Pricing.LineItem, cx,
        \\{"cents": 125, "quantity": 3}
    );
    defer leanfran.free(gpa, item);
    const other: Pricing.LineItem = .{ .cents = .fromU64(100), .quantity = .fromU64(2) };
    var total = try Pricing.total(cx, &.{ item, other });
    defer total.deinit(gpa);
    if (total.toU64() != 575) return error.UnexpectedTotal;
    try stdout.interface.print("{d} cents\n", .{total.toU64().?});

    // Lean requires a positive quantity, and the conversion checks it.
    const empty: Pricing.LineItem = .{ .cents = .fromU64(100), .quantity = .{} };
    if (Pricing.total(cx, &.{empty})) |_| return error.AcceptedEmptyLine else |err| {
        if (err != error.Invalid) return err;
        try stdout.interface.print("{s}: {s}\n", .{ diag.path(), diag.message() });
    }

    const schema = try leanfran.jsonSchema(Pricing.LineItem, gpa, .draft_2020_12);
    defer gpa.free(schema);
    try stdout.interface.print("{s}\n", .{schema});
}
