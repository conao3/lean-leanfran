const std = @import("std");
const leanfran = @import("leanfran");
const support = @import("support.zig");
const rt = leanfran.rt;
const io = rt.io;
const object = rt.object;
const testing = std.testing;
const V = rt.V;
const Heap = rt.Heap;
const box = rt.box;
const str = support.str;

/// A directory for one test, and the paths in it.
const Dir = struct {
    tmp: testing.TmpDir,

    fn init() Dir {
        return .{ .tmp = testing.tmpDir(.{}) };
    }

    fn path(self: *const Dir, h: *Heap, name: []const u8) V {
        var buf: [200]u8 = undefined;
        return str(h, std.fmt.bufPrint(&buf, ".zig-cache/tmp/{s}/{s}", .{ self.tmp.sub_path, name }) catch unreachable);
    }

    fn exists(self: *const Dir, name: []const u8) bool {
        _ = self.tmp.dir.statFile(testing.io, name, .{}) catch return false;
        return true;
    }
};

/// The value of a result that is no error.
fn ok(h: *Heap, r: leanfran.Error!V) V {
    return io.takeResult(h, r catch unreachable) catch |err|
        std.debug.panic("{t}: {s}", .{ err, if (h.diag) |d| d.message() else "" });
}

fn expectError(h: *Heap, expected: []const u8, r: leanfran.Error!V) !void {
    var diag: leanfran.Diagnostics = .{};
    h.diag = &diag;
    defer h.diag = null;
    try testing.expectError(error.LeanIo, io.takeResult(h, try r));
    try testing.expectEqualStrings(expected, diag.message());
}

fn open(h: *Heap, p: V, mode: u8) V {
    return ok(h, io.lean_io_prim_handle_mk(h, p, mode));
}

fn put(h: *Heap, f: V, text: []const u8) void {
    const s = str(h, text);
    _ = ok(h, io.lean_io_prim_handle_put_str(h, f, s));
    h.dec(s);
}

fn expectLine(h: *Heap, expected: []const u8, f: V) !void {
    try support.expectStr(h, expected, ok(h, io.lean_io_prim_handle_get_line(h, f)));
}

fn expectRead(h: *Heap, expected: []const u8, f: V, n: usize) !void {
    const r = ok(h, io.lean_io_prim_handle_read(h, f, n));
    try testing.expectEqualStrings(expected, rt.array.sarrayBytes(r));
    h.dec(r);
}

test "references" {
    var h = support.heap();
    const r = try io.lean_st_mk_ref(&h, str(&h, "a"));
    try support.expectStr(&h, "a", try io.lean_st_ref_get(&h, r));
    _ = try io.lean_st_ref_set(&h, r, str(&h, "b"));
    try support.expectStr(&h, "b", try io.lean_st_ref_swap(&h, r, str(&h, "c")));
    // The value has one reference between `take` and `put`, so it is changed in place.
    const v = try io.lean_st_ref_take(&h, r);
    try testing.expect(object.isExclusive(v));
    try testing.expectError(error.LeanPanic, io.lean_st_ref_get(&h, r));
    _ = try io.lean_st_ref_put(&h, r, v);
    const other = try io.lean_st_mk_ref(&h, box(0));
    try testing.expectEqual(1, io.lean_st_ref_ptr_eq(r, r));
    try testing.expectEqual(0, io.lean_st_ref_ptr_eq(r, other));
    h.dec(r);
    h.dec(other);
    try support.finish(&h);
}

test "a file is written, read and removed" {
    var dir: Dir = .init();
    defer dir.tmp.cleanup();
    var h = support.ioHeap();
    const p = dir.path(&h, "a.txt");
    const w = open(&h, p, 1);
    put(&h, w, "first\nsecond\n");
    put(&h, w, "last");
    _ = ok(&h, io.lean_io_prim_handle_flush(&h, w));
    try testing.expectEqual(0, try io.lean_io_prim_handle_is_tty(&h, w));
    h.dec(w);

    const r = open(&h, p, 0);
    try expectLine(&h, "first\n", r);
    try expectRead(&h, "sec", r, 3);
    try expectLine(&h, "ond\n", r);
    try expectLine(&h, "last", r);
    try expectLine(&h, "", r);
    try expectRead(&h, "", r, 5);
    _ = ok(&h, io.lean_io_prim_handle_rewind(&h, r));
    try expectRead(&h, "first\nsecond\nlast", r, 100_000);
    h.dec(r);

    const added = open(&h, p, 4);
    put(&h, added, "+");
    h.dec(added);
    const all = ok(&h, io.readFile(&h, p));
    try testing.expectEqualStrings("first\nsecond\nlast+", rt.array.sarrayBytes(all));
    _ = ok(&h, io.writeFile(&h, p, all));
    h.dec(all);

    const m = ok(&h, io.lean_io_metadata(&h, p));
    try testing.expectEqual(18, object.lean_ctor_get_uint64(m, 16));
    try testing.expectEqual(1, object.lean_ctor_get_uint64(m, 24));
    try testing.expectEqual(1, object.lean_ctor_get_uint8(m, 32));
    h.dec(m);
    try testing.expectEqual(0, try io.dirExists(&h, p));
    _ = ok(&h, io.lean_io_remove_file(&h, p));
    try testing.expect(!dir.exists("a.txt"));
    h.dec(p);
    try support.finish(&h);
}

test "a write goes where the reader is" {
    var dir: Dir = .init();
    defer dir.tmp.cleanup();
    var h = support.ioHeap();
    const p = dir.path(&h, "rw");
    const w = open(&h, p, 2);
    put(&h, w, "one\ntwo\nthree\n");
    h.dec(w);
    const f = open(&h, p, 3);
    try expectLine(&h, "one\n", f);
    put(&h, f, "TWO");
    try expectLine(&h, "\n", f);
    try expectLine(&h, "three\n", f);
    h.dec(f);
    const all = ok(&h, io.readFile(&h, p));
    try testing.expectEqualStrings("one\nTWO\nthree\n", rt.array.sarrayBytes(all));
    h.dec(all);
    h.dec(p);
    try support.finish(&h);
}

test "a long line" {
    var dir: Dir = .init();
    defer dir.tmp.cleanup();
    var h = support.ioHeap();
    const p = dir.path(&h, "long");
    const w = open(&h, p, 1);
    const text = try testing.allocator.alloc(u8, 10_001);
    defer testing.allocator.free(text);
    @memset(text, 'x');
    text[10_000] = '\n';
    put(&h, w, text);
    put(&h, w, "end");
    h.dec(w);
    const r = open(&h, p, 0);
    try expectLine(&h, text, r);
    try expectLine(&h, "end", r);
    h.dec(r);
    h.dec(p);
    try support.finish(&h);
}

test "directories" {
    var dir: Dir = .init();
    defer dir.tmp.cleanup();
    var h = support.ioHeap();
    const p = dir.path(&h, "sub");
    try testing.expectEqual(0, try io.dirExists(&h, p));
    _ = ok(&h, io.lean_io_create_dir(&h, p));
    try testing.expectEqual(1, try io.dirExists(&h, p));
    const m = ok(&h, io.lean_io_metadata(&h, p));
    try testing.expectEqual(0, object.lean_ctor_get_uint8(m, 32));
    h.dec(m);
    h.dec(p);
    try support.finish(&h);
}

test "the texts of IO.Error are those of Lean" {
    var dir: Dir = .init();
    defer dir.tmp.cleanup();
    var h = support.ioHeap();
    defer h.deinit();
    var buf: [300]u8 = undefined;
    const missing = dir.path(&h, "no/x");
    try expectError(&h, try std.fmt.bufPrint(&buf, "no such file or directory (error code: 2)\n  file: {s}", .{rt.string.bytes(missing)}), io.lean_io_prim_handle_mk(&h, missing, 0));
    const d = dir.path(&h, "d");
    _ = ok(&h, io.lean_io_create_dir(&h, d));
    const name = rt.string.bytes(d);
    try expectError(&h, try std.fmt.bufPrint(&buf, "already exists (error code: 17, file already exists)\n  file: {s}", .{name}), io.lean_io_create_dir(&h, d));
    try expectError(&h, try std.fmt.bufPrint(&buf, "inappropriate type (error code: 21, illegal operation on a directory)\n  file: {s}", .{name}), io.lean_io_prim_handle_mk(&h, d, 1));
    const nul = str(&h, "a\x00b");
    try expectError(&h, "invalid argument (error code: 22, string contains NUL bytes)\n  file: a\x00b", io.lean_io_prim_handle_mk(&h, nul, 0));
    try expectError(&h, "mine", io.lean_io_result_mk_error(&h, try io.lean_mk_io_user_error(&h, str(&h, "mine"))));
    // A write to a file that is open for reading.
    const p = dir.path(&h, "f");
    h.dec(open(&h, p, 1));
    const f = open(&h, p, 0);
    try expectError(&h, "invalid argument (error code: 9, bad file descriptor)", io.lean_io_prim_handle_put_str(&h, f, nul));
    // The file is there already.
    try testing.expectError(error.LeanIo, io.takeResult(&h, try io.lean_io_prim_handle_mk(&h, p, 2)));
}

/// The number of open files of this process with the one that lists them, or null on a system without the list.
fn openFiles() !?usize {
    const path = switch (@import("builtin").os.tag) {
        .linux => "/proc/self/fd",
        .macos => "/dev/fd",
        else => return null,
    };
    var dir = try std.Io.Dir.cwd().openDir(testing.io, path, .{ .iterate = true });
    defer dir.close(testing.io);
    var it = dir.iterate();
    var n: usize = 0;
    while (try it.next(testing.io)) |entry| {
        _ = std.fmt.parseInt(std.posix.fd_t, entry.name, 10) catch continue;
        n += 1;
    }
    return n;
}

test "dec and deinit close files" {
    var dir: Dir = .init();
    defer dir.tmp.cleanup();
    const before = try openFiles() orelse return error.SkipZigTest;
    var h = support.ioHeap();
    const p = dir.path(&h, "f");
    const a = open(&h, p, 1);
    const b = open(&h, p, 0);
    try expectLine(&h, "", b);
    try testing.expectEqual(before + 2, try openFiles());
    h.dec(a);
    try testing.expectEqual(before + 1, try openFiles());
    _ = try object.ctor(&h, 0, &.{ b, box(0) });
    h.deinit();
    try testing.expectEqual(before, try openFiles());
}

test "standard streams" {
    var dir: Dir = .init();
    defer dir.tmp.cleanup();
    var h = support.ioHeap();
    const out = try io.lean_get_stdout(&h);
    const again = try io.lean_get_stdout(&h);
    try testing.expectEqual(out, again);
    try testing.expectEqual(6, object.lean_ctor_num_objs(out));
    h.dec(again);
    h.dec(try io.lean_get_stdin(&h));
    h.dec(try io.lean_get_stderr(&h));

    // Output goes to a file while it stands for the standard output.
    const p = dir.path(&h, "out");
    const old = try io.lean_get_set_stdout(&h, try io.lean_stream_of_handle(&h, open(&h, p, 1)));
    try testing.expectEqual(out, old);
    const now = try io.lean_get_stdout(&h);
    const put_str = object.lean_ctor_get(now, 4);
    object.lean_inc(put_str);
    _ = ok(&h, rt.closure.lean_apply_2(&h, put_str, str(&h, "hello"), box(0)));
    h.dec(now);
    h.dec(try io.lean_get_set_stdout(&h, old));
    h.dec(out);
    const all = ok(&h, io.readFile(&h, p));
    try testing.expectEqualStrings("hello", rt.array.sarrayBytes(all));
    h.dec(all);
    h.dec(p);
    try support.finish(&h);
}

test "clocks and random bytes" {
    var h = support.ioHeap();
    const a = object.lean_unbox(try io.lean_io_mono_nanos_now(&h));
    const ms = object.lean_unbox(try io.lean_io_mono_ms_now(&h));
    const b = object.lean_unbox(try io.lean_io_mono_nanos_now(&h));
    try testing.expect(a <= b);
    try testing.expect(a / 1_000_000 <= ms and ms <= b / 1_000_000);
    const r = ok(&h, io.lean_io_get_random_bytes(&h, 32));
    try testing.expectEqual(32, rt.array.lean_sarray_size(r));
    try testing.expect(!std.mem.allEqual(u8, rt.array.sarrayBytes(r), 0));
    h.dec(r);
    h.dec(ok(&h, io.lean_io_get_random_bytes(&h, 0)));
    try support.finish(&h);
}

fn useFiles(gpa: std.mem.Allocator, dir: *const Dir) !void {
    var h: Heap = .initIo(.{ .gpa = gpa, .io = testing.io });
    defer h.deinit();
    var buf: [200]u8 = undefined;
    const p = try rt.string.mk(&h, try std.fmt.bufPrint(&buf, ".zig-cache/tmp/{s}/oom", .{dir.tmp.sub_path}));
    const w = try io.takeResult(&h, try io.lean_io_prim_handle_mk(&h, p, 1));
    const s = try rt.string.mk(&h, "line\n");
    _ = try io.takeResult(&h, try io.lean_io_prim_handle_put_str(&h, w, s));
    const r = try io.takeResult(&h, try io.lean_io_prim_handle_mk(&h, p, 0));
    const stream = try io.lean_stream_of_handle(&h, r);
    const get_line = object.lean_ctor_get(stream, 3);
    object.lean_inc(get_line);
    const line = try io.takeResult(&h, try rt.closure.lean_apply_1(&h, get_line, box(0)));
    try testing.expectEqualStrings("line\n", rt.string.bytes(line));
    // Fails on purpose; making and reading the error allocates too.
    const nul = try rt.string.mk(&h, "\x00");
    if (io.takeResult(&h, try io.lean_io_metadata(&h, nul))) |_| unreachable else |err| {
        if (err != error.LeanIo) return err;
    }
}

test "running out of memory leaves no file open" {
    var dir: Dir = .init();
    defer dir.tmp.cleanup();
    const before = try openFiles();
    try testing.checkAllAllocationFailures(testing.allocator, useFiles, .{&dir});
    try testing.expectEqual(before, try openFiles());
}
