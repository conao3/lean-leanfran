//! Compares the time of a loop with that of a loop of four times the length.

const std = @import("std");
const lf = @import("leanfran");
const gen = @import("gen");
const rt = lf.rt;

/// The shortest of several runs, in nanoseconds.
fn time(init: std.process.Init, func: anytype, n: usize) !f64 {
    var best: i96 = std.math.maxInt(i96);
    for (0..7) |_| {
        var h: rt.Heap = .init(.{ .gpa = std.heap.page_allocator });
        defer h.deinit();
        const start = std.Io.Clock.awake.now(init.io);
        const r = try func(&h, rt.box(n));
        const elapsed = start.durationTo(std.Io.Clock.awake.now(init.io)).nanoseconds;
        try std.testing.expectEqual(n, rt.unbox(r));
        best = @min(best, elapsed);
    }
    return @floatFromInt(best);
}

pub fn main(init: std.process.Init) !u8 {
    const n = 50_000;
    var code: u8 = 0;
    inline for (.{ "arrayPush", "arrayUset", "stringPush", "bytesPush" }) |name| {
        const func = @field(gen.raw, name);
        const short = try time(init, func, n);
        const long = try time(init, func, 4 * n);
        const ratio = long / short;
        // A linear loop has a ratio of 4, a quadratic one of 16.
        const ok = ratio < 8;
        std.debug.print("{s}: {d:.0} ns, {d:.0} ns, ratio {d:.2}{s}\n", .{ name, short, long, ratio, if (ok) "" else " FAILED" });
        if (!ok) code = 1;
    }
    return code;
}
