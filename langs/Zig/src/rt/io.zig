//! `IO` through `std.Io`: references, the standard streams, files, clocks and random bytes.
//!
//! An `IO` function returns an `EST.Out`: `ok` is constructor 0 and `error` is constructor 1, each
//! with one field. A `BaseIO` or `ST` function returns its value itself. The world is no argument
//! of an extern, but an action that is a closure takes it as its last argument.

const std = @import("std");
const lf = @import("../leanfran.zig");
const value = @import("value.zig");
const object = @import("object.zig");
const array = @import("array.zig");
const bigint = @import("bigint.zig");
const closure = @import("closure.zig");
const string = @import("string.zig");
const Heap = @import("heap.zig").Heap;

const Allocator = std.mem.Allocator;
const Error = lf.Error;
const IoError = lf.IoError;
const File = std.Io.File;
const Dir = std.Io.Dir;
const V = value.V;
const none = value.none;
const box = value.box;

// Results

pub fn lean_io_result_mk_ok(h: *Heap, v: V) Error!V {
    return object.ctor(h, 0, &.{v});
}

pub fn lean_io_result_mk_error(h: *Heap, e: V) Error!V {
    return object.ctor(h, 1, &.{e});
}

/// The value of the owned result `r`. An `IO.Error` becomes `error.LeanIo` with its text in the
/// diagnostics.
pub fn takeResult(h: *Heap, r: V) IoError!V {
    const v = object.lean_ctor_get(r, 0);
    if (value.ptr(r).tag == 0) {
        object.lean_inc(v);
        h.dec(r);
        return v;
    }
    const text = try errorToString(h, v);
    if (h.diag) |d| d.set("", string.bytes(text));
    h.dec(text);
    h.dec(r);
    return error.LeanIo;
}

fn getIo(h: *Heap) Error!std.Io {
    return h.io orelse h.internalPanic("an IO operation outside of an IO call");
}

// IO.Error

/// The constructors of `IO.Error`.
const Tag = enum(u8) {
    already_exists,
    other_error,
    resource_busy,
    resource_vanished,
    unsupported_operation,
    hardware_fault,
    unsatisfied_constraints,
    illegal_operation,
    protocol_error,
    time_expired,
    interrupted,
    no_file_or_directory,
    invalid_argument,
    permission_denied,
    resource_exhausted,
    inappropriate_type,
    no_such_thing,
    unexpected_eof,
    user_error,

    const FileName = enum { no, required, optional };

    fn fileName(tag: Tag) FileName {
        return switch (tag) {
            .interrupted, .no_file_or_directory => .required,
            .already_exists, .invalid_argument, .permission_denied, .resource_exhausted, .inappropriate_type, .no_such_thing => .optional,
            else => .no,
        };
    }
};

/// An `IO.Error` with an OS error code. Consumes `details` and borrows `file`.
fn mkError(h: *Heap, tag: Tag, file: ?V, code: u32, details: V) Error!V {
    const kind = tag.fileName();
    if (kind == .no) {
        const e = try object.lean_alloc_ctor(h, @backingInt(tag), 1, 4);
        object.lean_ctor_set(e, 0, details);
        object.lean_ctor_set_uint32(e, 8, code);
        return e;
    }
    var name = box(0);
    if (file) |f| {
        object.lean_inc(f);
        name = if (kind == .required) f else try object.ctor(h, 1, &.{f});
    } else if (kind == .required) {
        name = try string.mk(h, "");
    }
    const e = try object.lean_alloc_ctor(h, @backingInt(tag), 2, 4);
    object.lean_ctor_set(e, 0, name);
    object.lean_ctor_set(e, 1, details);
    object.lean_ctor_set_uint32(e, 16, code);
    return e;
}

/// `IO.userError`; consumes the message.
pub fn lean_mk_io_user_error(h: *Heap, msg: V) Error!V {
    return object.ctor(h, @backingInt(Tag.user_error), &.{msg});
}

const OsError = struct { tag: Tag, code: std.posix.E, text: []const u8 };

/// The class and the text that the C runtime takes from libuv for the OS error behind `err`.
fn classify(err: anyerror) ?OsError {
    const E = std.posix.E;
    const r: struct { Tag, E, []const u8 } = switch (err) {
        error.FileNotFound, error.NetworkNotFound => .{ .no_file_or_directory, .NOENT, "no such file or directory" },
        error.AccessDenied => .{ .permission_denied, .ACCES, "permission denied" },
        error.PermissionDenied => .{ .permission_denied, .PERM, "operation not permitted" },
        error.ReadOnlyFileSystem => .{ .permission_denied, .ROFS, "read-only file system" },
        error.FileTooBig => .{ .permission_denied, .FBIG, "file too large" },
        error.PathAlreadyExists => .{ .already_exists, .EXIST, "file already exists" },
        error.IsDir => .{ .inappropriate_type, .ISDIR, "illegal operation on a directory" },
        error.NotDir => .{ .inappropriate_type, .NOTDIR, "not a directory" },
        error.SymLinkLoop => .{ .invalid_argument, .LOOP, "too many symbolic links encountered" },
        error.NameTooLong => .{ .invalid_argument, .NAMETOOLONG, "name too long" },
        error.BadPathName => .{ .invalid_argument, .INVAL, "invalid argument" },
        error.NotOpenForReading, error.NotOpenForWriting => .{ .invalid_argument, .BADF, "bad file descriptor" },
        error.ProcessFdQuotaExceeded => .{ .resource_exhausted, .MFILE, "too many open files" },
        error.SystemFdQuotaExceeded => .{ .resource_exhausted, .NFILE, "file table overflow" },
        error.NoSpaceLeft, error.DiskQuota => .{ .resource_exhausted, .NOSPC, "no space left on device" },
        error.WouldBlock => .{ .resource_exhausted, .AGAIN, "resource temporarily unavailable" },
        error.LinkQuotaExceeded => .{ .resource_exhausted, .MLINK, "too many links" },
        error.SystemResources => .{ .resource_exhausted, .NOMEM, "not enough memory" },
        error.InputOutput => .{ .hardware_fault, .IO, "i/o error" },
        error.BrokenPipe => .{ .resource_vanished, .PIPE, "broken pipe" },
        error.ConnectionResetByPeer => .{ .resource_vanished, .CONNRESET, "connection reset by peer" },
        error.DeviceBusy => .{ .resource_busy, .BUSY, "resource busy or locked" },
        error.FileBusy => .{ .resource_busy, .TXTBSY, "text file is busy" },
        error.NoDevice => .{ .no_such_thing, .NXIO, "no such device or address" },
        error.Unseekable => .{ .unsupported_operation, .SPIPE, "invalid seek" },
        error.Canceled => .{ .interrupted, .INTR, "interrupted system call" },
        else => return null,
    };
    return .{ .tag = r[0], .code = r[1], .text = r[2] };
}

/// The `error` result of an OS error; `file` is borrowed. The errors of the call itself pass
/// through.
fn failure(h: *Heap, err: anyerror, file: ?V) Error!V {
    switch (err) {
        error.OutOfMemory => return error.OutOfMemory,
        error.LeanPanic => return error.LeanPanic,
        error.StackOverflow => return error.StackOverflow,
        else => {},
    }
    if (classify(err)) |os| {
        const e = try mkError(h, os.tag, file, @backingInt(os.code), try string.mk(h, os.text));
        return lean_io_result_mk_error(h, e);
    }
    const e = try mkError(h, .other_error, null, 0, try string.mk(h, @errorName(err)));
    return lean_io_result_mk_error(h, e);
}

fn unitResult(h: *Heap, r: anyerror!void, file: ?V) Error!V {
    r catch |err| return failure(h, err, file);
    return lean_io_result_mk_ok(h, box(0));
}

/// `IO.Error.toString` of the borrowed `e`.
pub fn errorToString(h: *Heap, e: V) Error!V {
    if (value.isScalar(e)) return string.mk(h, "end of file");
    const tag: Tag = @fromBackingInt(@intCast(value.ptr(e).tag));
    if (tag == .user_error) {
        const msg = object.lean_ctor_get(e, 0);
        object.lean_inc(msg);
        return msg;
    }
    const kind = tag.fileName();
    const n: usize = if (kind == .no) 1 else 2;
    const text = string.bytes(object.lean_ctor_get(e, n - 1));
    const code = object.lean_ctor_get_uint32(e, 8 * n);
    var file: ?[]const u8 = null;
    if (kind != .no) {
        const f = object.lean_ctor_get(e, 0);
        if (kind == .required) {
            file = string.bytes(f);
        } else if (!value.isScalar(f)) {
            file = string.bytes(object.lean_ctor_get(f, 0));
        }
    }
    const gist: []const u8 = switch (tag) {
        .already_exists => "already exists",
        .other_error, .permission_denied => text,
        .resource_busy => "resource busy",
        .resource_vanished => "resource vanished",
        .unsupported_operation => "unsupported operation",
        .hardware_fault => "hardware fault",
        .unsatisfied_constraints => "directory not empty",
        .illegal_operation => "illegal operation",
        .protocol_error => "protocol error",
        .time_expired => "time expired",
        .interrupted => "interrupted system call",
        .no_file_or_directory => "no such file or directory",
        .invalid_argument => "invalid argument",
        .resource_exhausted => "resource exhausted",
        .inappropriate_type => "inappropriate type",
        .no_such_thing => "no such thing",
        .unexpected_eof, .user_error => unreachable,
    };
    const with_details = switch (tag) {
        .other_error, .permission_denied, .hardware_fault, .unsatisfied_constraints, .no_file_or_directory => false,
        else => true,
    };
    var out: std.ArrayList(u8) = .empty;
    defer out.deinit(h.gpa);
    try appendDecapitalized(h.gpa, &out, gist);
    var buf: [40]u8 = undefined;
    try out.appendSlice(h.gpa, std.fmt.bufPrint(&buf, " (error code: {d}", .{code}) catch unreachable);
    if (with_details) {
        try out.appendSlice(h.gpa, ", ");
        try appendDecapitalized(h.gpa, &out, text);
    }
    try out.append(h.gpa, ')');
    if (file) |f| {
        try out.appendSlice(h.gpa, "\n  file: ");
        try out.appendSlice(h.gpa, f);
    }
    return string.mk(h, out.items);
}

fn appendDecapitalized(gpa: Allocator, out: *std.ArrayList(u8), text: []const u8) Error!void {
    if (text.len == 0) return;
    try out.append(gpa, std.ascii.toLower(text[0]));
    try out.appendSlice(gpa, text[1..]);
}

// ST.Ref

inline fn slot(r: V) *V {
    std.debug.assert(value.ptr(r).tag == object.tag_ref);
    return &object.as(object.Ref, r).value;
}

/// The slot of `r` for a change. A persistent reference would keep a value of this call.
fn mutableSlot(h: *Heap, r: V) Error!*V {
    if (value.ptr(r).rc == 0) return h.internalPanic("a reference in a constant cannot change");
    return slot(r);
}

/// `ST.mkRef`; consumes the value.
pub fn lean_st_mk_ref(h: *Heap, v: V) Error!V {
    const p = try h.alloc(@sizeOf(object.Ref));
    object.setHeader(p, object.tag_ref, 0, 0);
    const r = value.fromPtr(p);
    slot(r).* = v;
    return r;
}

/// The value of `r` as a new reference.
pub fn lean_st_ref_get(h: *Heap, r: V) Error!V {
    const v = slot(r).*;
    if (v == none) return h.internalPanic("a reference is read while its value is taken");
    object.lean_inc(v);
    return v;
}

/// Consumes `v` and returns the old value.
pub fn lean_st_ref_swap(h: *Heap, r: V, v: V) Error!V {
    const old = try lean_st_ref_take(h, r);
    slot(r).* = v;
    return old;
}

/// Moves the value out. `lean_st_ref_put` puts the next one in.
pub fn lean_st_ref_take(h: *Heap, r: V) Error!V {
    const s = try mutableSlot(h, r);
    const v = s.*;
    if (v == none) return h.internalPanic("a reference is read while its value is taken");
    s.* = none;
    return v;
}

/// Consumes `v`.
pub fn lean_st_ref_put(h: *Heap, r: V, v: V) Error!V {
    const s = try mutableSlot(h, r);
    const old = s.*;
    s.* = v;
    if (old != none) h.dec(old);
    return box(0);
}

/// `ST.Ref.set`; consumes `v`.
pub fn lean_st_ref_set(h: *Heap, r: V, v: V) Error!V {
    return lean_st_ref_put(h, r, v);
}

pub fn lean_st_ref_ptr_eq(a: V, b: V) u8 {
    return @intFromBool(a == b);
}

// Handles

/// Bytes that were read from a file before they were asked for.
const ReadAhead = struct {
    bytes: []u8 = &.{},
    pos: usize = 0,
    end: usize = 0,
};

const read_size = 4096;

const Kind = enum { stdin, stdout, stderr, file };

const Handle = struct {
    file: File,
    kind: Kind,
    append: bool = false,
    ahead: ReadAhead = .{},
};

/// Standard input belongs to the process, and so do the bytes read ahead from it.
var stdin_lock: std.atomic.Mutex = .unlocked;
var stdin_bytes: [read_size]u8 = undefined;
var stdin_ahead: ReadAhead = .{ .bytes = &stdin_bytes };

/// Releases the lock of the standard input in the child of a `fork`, where the thread that held it
/// does not exist. No call holds it across a call of the host.
pub fn resetLocksAfterFork() void {
    stdin_lock = .unlocked;
}

const handle_class: object.ExternalClass = .{ .finalize = finalizeHandle };

fn finalizeHandle(h: *Heap, data: *anyopaque) void {
    const handle: *Handle = @ptrCast(@alignCast(data));
    if (handle.kind == .file) {
        // Only `mkHandle` makes a file, with the `io` of this heap.
        handle.file.close(h.io.?);
        h.gpa.free(handle.ahead.bytes);
    }
    h.gpa.destroy(handle);
}

fn mkHandle(h: *Heap, init: Handle) Error!V {
    errdefer if (init.kind == .file) init.file.close(h.io.?);
    const handle = try h.gpa.create(Handle);
    errdefer h.gpa.destroy(handle);
    handle.* = init;
    return object.allocExternal(h, &handle_class, handle);
}

inline fn getHandle(v: V) *Handle {
    return object.externalData(Handle, v);
}

const Ahead = struct {
    ahead: *ReadAhead,
    locked: bool,

    fn lock(h: *Heap, handle: *Handle) !Ahead {
        switch (handle.kind) {
            .stdin => {
                while (!stdin_lock.tryLock()) std.Thread.yield() catch {};
                return .{ .ahead = &stdin_ahead, .locked = true };
            },
            .stdout, .stderr => return error.NotOpenForReading,
            .file => {
                if (handle.ahead.bytes.len == 0) handle.ahead.bytes = try h.gpa.alloc(u8, read_size);
                return .{ .ahead = &handle.ahead, .locked = false };
            },
        }
    }

    fn unlock(a: Ahead) void {
        if (a.locked) stdin_lock.unlock();
    }

    /// The next bytes, none at the end of the file.
    fn fill(a: Ahead, io: std.Io, file: File) ![]const u8 {
        const r = a.ahead;
        if (r.pos == r.end) {
            r.pos = 0;
            r.end = 0;
            r.end = try readSome(io, file, r.bytes);
        }
        return r.bytes[r.pos..r.end];
    }
};

/// Reads at least one byte, or returns 0 at the end of the file.
fn readSome(io: std.Io, file: File, buf: []u8) !usize {
    while (true) {
        const n = file.readStreaming(io, &.{buf}) catch |err| switch (err) {
            error.EndOfStream => return 0,
            else => |e| return e,
        };
        if (n > 0) return n;
    }
}

fn seekBy(io: std.Io, file: File, offset: i64) !void {
    return io.vtable.fileSeekBy(io.userdata, file, offset);
}

fn seekTo(io: std.Io, file: File, offset: u64) !void {
    return io.vtable.fileSeekTo(io.userdata, file, offset);
}

fn writeHandle(h: *Heap, v: V, bytes: []const u8) !void {
    const io = try getIo(h);
    const handle = getHandle(v);
    if (handle.kind == .stdin) return error.NotOpenForWriting;
    if (handle.append) {
        // A pipe or a device has no end to seek to.
        if (handle.file.length(io)) |end| seekTo(io, handle.file, end) catch {} else |_| {}
    } else if (handle.ahead.pos != handle.ahead.end) {
        // Write where the reader is, not where the file was read ahead to.
        const ahead: i64 = @intCast(handle.ahead.end - handle.ahead.pos);
        try seekBy(io, handle.file, -ahead);
    }
    handle.ahead.pos = 0;
    handle.ahead.end = 0;
    return handle.file.writeStreamingAll(io, bytes);
}

/// `none` for a path without NUL bytes, or the `error` result.
fn badPath(h: *Heap, path: V) Error!V {
    if (std.mem.findScalar(u8, string.bytes(path), 0) == null) return none;
    const text = try string.mk(h, "string contains NUL bytes");
    return lean_io_result_mk_error(h, try mkError(h, .invalid_argument, path, @backingInt(std.posix.E.INVAL), text));
}

/// `IO.FS.Handle.mk`: `mode` is `read`, `write`, `writeNew`, `readWrite` or `append`. Borrows
/// `path`.
pub fn lean_io_prim_handle_mk(h: *Heap, path: V, mode: u8) Error!V {
    const bad = try badPath(h, path);
    if (bad != none) return bad;
    const io = try getIo(h);
    const name = string.bytes(path);
    const cwd: Dir = .cwd();
    const file = (switch (mode) {
        0 => cwd.openFile(io, name, .{}),
        1 => cwd.createFile(io, name, .{}),
        2 => cwd.createFile(io, name, .{ .exclusive = true }),
        3 => cwd.openFile(io, name, .{ .mode = .read_write }),
        else => cwd.createFile(io, name, .{ .truncate = false }),
    }) catch |err| return failure(h, err, path);
    return lean_io_result_mk_ok(h, try mkHandle(h, .{ .file = file, .kind = .file, .append = mode == 4 }));
}

/// Writes are not buffered, so there is nothing to do.
pub fn lean_io_prim_handle_flush(h: *Heap, handle: V) Error!V {
    _ = handle;
    return lean_io_result_mk_ok(h, box(0));
}

pub fn lean_io_prim_handle_put_str(h: *Heap, handle: V, s: V) Error!V {
    return unitResult(h, writeHandle(h, handle, string.bytes(s)), null);
}

pub fn lean_io_prim_handle_write(h: *Heap, handle: V, bytes: V) Error!V {
    return unitResult(h, writeHandle(h, handle, array.sarrayBytes(bytes)), null);
}

fn readLine(h: *Heap, handle: *Handle, line: *std.ArrayList(u8)) !void {
    const io = try getIo(h);
    const a = try Ahead.lock(h, handle);
    defer a.unlock();
    while (true) {
        const rest = try a.fill(io, handle.file);
        if (rest.len == 0) return;
        const n = if (std.mem.findScalar(u8, rest, '\n')) |i| i + 1 else rest.len;
        try line.appendSlice(h.gpa, rest[0..n]);
        a.ahead.pos += n;
        if (rest[n - 1] == '\n') return;
    }
}

/// The next line with its line break, empty at the end of the file.
pub fn lean_io_prim_handle_get_line(h: *Heap, handle: V) Error!V {
    var line: std.ArrayList(u8) = .empty;
    defer line.deinit(h.gpa);
    readLine(h, getHandle(handle), &line) catch |err| return failure(h, err, null);
    return lean_io_result_mk_ok(h, try string.mkLossy(h, line.items));
}

/// Fills `out` from a file until its end. A read of standard input returns what is there.
fn readBytes(h: *Heap, handle: *Handle, out: []u8) !usize {
    const io = try getIo(h);
    const a = try Ahead.lock(h, handle);
    defer a.unlock();
    var got: usize = 0;
    while (got < out.len) {
        if (a.ahead.pos == a.ahead.end and out.len - got >= read_size) {
            const n = try readSome(io, handle.file, out[got..]);
            got += n;
            if (n == 0) break;
        } else {
            const rest = try a.fill(io, handle.file);
            if (rest.len == 0) break;
            const n = @min(rest.len, out.len - got);
            @memcpy(out[got..][0..n], rest[0..n]);
            a.ahead.pos += n;
            got += n;
        }
        if (handle.kind == .stdin) break;
    }
    return got;
}

/// Up to `n` bytes, and none only at the end of the file.
pub fn lean_io_prim_handle_read(h: *Heap, handle: V, n: usize) Error!V {
    const r = try array.lean_alloc_sarray(h, 1, n, n);
    const got = readBytes(h, getHandle(handle), array.sarrayBytes(r)) catch |err| {
        h.dec(r);
        return failure(h, err, null);
    };
    array.setSize(r, got);
    return lean_io_result_mk_ok(h, r);
}

pub fn lean_io_prim_handle_is_tty(h: *Heap, handle: V) Error!u8 {
    return @intFromBool(getHandle(handle).file.isTty(try getIo(h)) catch false);
}

pub fn lean_io_prim_handle_rewind(h: *Heap, handle: V) Error!V {
    const io = try getIo(h);
    const f = getHandle(handle);
    f.ahead.pos = 0;
    f.ahead.end = 0;
    return unitResult(h, seekTo(io, f.file, 0), null);
}

// Streams

fn streamFlush(h: *Heap, handle: V, _: V) Error!V {
    defer h.dec(handle);
    return lean_io_prim_handle_flush(h, handle);
}
fn streamRead(h: *Heap, handle: V, n: V, _: V) Error!V {
    defer h.dec(handle);
    defer h.dec(n);
    return lean_io_prim_handle_read(h, handle, object.lean_unbox_usize(n));
}
fn streamWrite(h: *Heap, handle: V, bytes: V, _: V) Error!V {
    defer h.dec(handle);
    defer h.dec(bytes);
    return lean_io_prim_handle_write(h, handle, bytes);
}
fn streamGetLine(h: *Heap, handle: V, _: V) Error!V {
    defer h.dec(handle);
    return lean_io_prim_handle_get_line(h, handle);
}
fn streamPutStr(h: *Heap, handle: V, s: V, _: V) Error!V {
    defer h.dec(handle);
    defer h.dec(s);
    return lean_io_prim_handle_put_str(h, handle, s);
}
fn streamIsTty(h: *Heap, handle: V, _: V) Error!V {
    defer h.dec(handle);
    return box(try lean_io_prim_handle_is_tty(h, handle));
}

/// `IO.FS.Stream.ofHandle`; consumes the handle.
pub fn lean_stream_of_handle(h: *Heap, handle: V) Error!V {
    const s = try object.lean_alloc_ctor(h, 0, 6, 0);
    for (0..6) |i| object.lean_ctor_set(s, i, box(0));
    const entries = [6]struct { closure.EntryFn, u16 }{
        .{ closure.entry(streamFlush), 2 },
        .{ closure.entry(streamRead), 3 },
        .{ closure.entry(streamWrite), 3 },
        .{ closure.entry(streamGetLine), 2 },
        .{ closure.entry(streamPutStr), 3 },
        .{ closure.entry(streamIsTty), 2 },
    };
    object.lean_inc_n(handle, entries.len);
    for (entries, 0..) |e, i| {
        object.lean_ctor_set(s, i, try closure.mkClosure(h, e[0], e[1], &.{handle}));
    }
    h.dec(handle);
    return s;
}

fn stream(h: *Heap, comptime kind: Kind) Error!V {
    const s = &h.streams[@backingInt(kind)];
    if (s.* == none) {
        const file: File = switch (kind) {
            .stdin => .stdin(),
            .stdout => .stdout(),
            .stderr => .stderr(),
            .file => comptime unreachable,
        };
        s.* = try lean_stream_of_handle(h, try mkHandle(h, .{ .file = file, .kind = kind }));
    }
    object.lean_inc(s.*);
    return s.*;
}

fn setStream(h: *Heap, comptime kind: Kind, new: V) Error!V {
    const old = try stream(h, kind);
    h.dec(old);
    h.streams[@backingInt(kind)] = new;
    return old;
}

pub fn lean_get_stdin(h: *Heap) Error!V {
    return stream(h, .stdin);
}
pub fn lean_get_stdout(h: *Heap) Error!V {
    return stream(h, .stdout);
}
pub fn lean_get_stderr(h: *Heap) Error!V {
    return stream(h, .stderr);
}
/// `IO.setStdin` for this call; consumes the stream and returns the old one.
pub fn lean_get_set_stdin(h: *Heap, new: V) Error!V {
    return setStream(h, .stdin, new);
}
pub fn lean_get_set_stdout(h: *Heap, new: V) Error!V {
    return setStream(h, .stdout, new);
}
pub fn lean_get_set_stderr(h: *Heap, new: V) Error!V {
    return setStream(h, .stderr, new);
}

// Files. Paths are borrowed.

fn onPath(h: *Heap, path: V, comptime func: anytype, options: anytype) Error!V {
    const bad = try badPath(h, path);
    if (bad != none) return bad;
    const io = try getIo(h);
    return unitResult(h, @call(.auto, func, .{ Dir.cwd(), io, string.bytes(path) } ++ options), path);
}

pub fn lean_io_remove_file(h: *Heap, path: V) Error!V {
    return onPath(h, path, Dir.deleteFile, .{});
}

pub fn lean_io_create_dir(h: *Heap, path: V) Error!V {
    return onPath(h, path, Dir.createDir, .{.default_dir});
}

/// `IO.FS.readBinFile` in one step.
pub fn readFile(h: *Heap, path: V) Error!V {
    const bad = try badPath(h, path);
    if (bad != none) return bad;
    const io = try getIo(h);
    const text = Dir.cwd().readFileAlloc(io, string.bytes(path), h.gpa, .unlimited) catch |err|
        return failure(h, err, path);
    defer h.gpa.free(text);
    return lean_io_result_mk_ok(h, try array.mkBytes(h, text));
}

/// `IO.FS.writeBinFile` in one step; borrows the byte array.
pub fn writeFile(h: *Heap, path: V, bytes: V) Error!V {
    const bad = try badPath(h, path);
    if (bad != none) return bad;
    const io = try getIo(h);
    const r = Dir.cwd().writeFile(io, .{ .sub_path = string.bytes(path), .data = array.sarrayBytes(bytes) });
    return unitResult(h, r, path);
}

/// `System.FilePath.isDir`.
pub fn dirExists(h: *Heap, path: V) Error!u8 {
    if (std.mem.findScalar(u8, string.bytes(path), 0) != null) return 0;
    const st = Dir.cwd().statFile(try getIo(h), string.bytes(path), .{}) catch return 0;
    return @intFromBool(st.kind == .directory);
}

fn systemTime(h: *Heap, t: std.Io.Timestamp) Error!V {
    const seconds = try bigint.lean_int64_to_int(h, @intCast(@divFloor(t.nanoseconds, std.time.ns_per_s)));
    const r = try object.lean_alloc_ctor(h, 0, 1, 4);
    object.lean_ctor_set(r, 0, seconds);
    object.lean_ctor_set_uint32(r, 8, @intCast(@mod(t.nanoseconds, std.time.ns_per_s)));
    return r;
}

fn metadata(h: *Heap, path: V, follow: bool) Error!V {
    const bad = try badPath(h, path);
    if (bad != none) return bad;
    const st = Dir.cwd().statFile(try getIo(h), string.bytes(path), .{ .follow_symlinks = follow }) catch |err|
        return failure(h, err, path);
    const accessed = try systemTime(h, st.atime orelse st.mtime);
    const modified = try systemTime(h, st.mtime);
    const r = try object.lean_alloc_ctor(h, 0, 2, 17);
    object.lean_ctor_set(r, 0, accessed);
    object.lean_ctor_set(r, 1, modified);
    object.lean_ctor_set_uint64(r, 16, st.size);
    object.lean_ctor_set_uint64(r, 24, st.nlink);
    object.lean_ctor_set_uint8(r, 32, switch (st.kind) {
        .directory => 0,
        .file => 1,
        .sym_link => 2,
        else => 3,
    });
    return lean_io_result_mk_ok(h, r);
}

pub fn lean_io_metadata(h: *Heap, path: V) Error!V {
    return metadata(h, path, true);
}

pub fn lean_io_symlink_metadata(h: *Heap, path: V) Error!V {
    return metadata(h, path, false);
}

// Clocks and random bytes

fn monotonic(h: *Heap, unit: i96) Error!V {
    const now = std.Io.Clock.awake.now(try getIo(h));
    return ticksToNat(h, now.nanoseconds, unit);
}

/// `nanoseconds` in multiples of `unit`. A time before the start of the clock counts as 0.
fn ticksToNat(h: *Heap, nanoseconds: i96, unit: i96) Error!V {
    const ticks: u128 = @intCast(@divFloor(@max(nanoseconds, 0), unit));
    if (std.math.cast(usize, ticks)) |n| return bigint.lean_usize_to_nat(h, n);
    return bigint.natFromPublic(h, .{ .big_limbs = &.{ @truncate(ticks), @intCast(ticks >> 64) } });
}

test ticksToNat {
    var h: Heap = .init(.{ .gpa = std.testing.allocator });
    defer h.deinit();
    for ([_]struct { i96, i96, []const u8 }{
        .{ -1, 1, "0" },
        .{ std.math.minInt(i96), std.time.ns_per_ms, "0" },
        .{ 1_999_999, std.time.ns_per_ms, "1" },
        .{ std.math.maxInt(u64), 1, "18446744073709551615" },
        .{ 1 << 64, 1, "18446744073709551616" },
        .{ std.math.maxInt(i96), 1, "39614081257132168796771975167" },
    }) |case| {
        const text = try bigint.lean_nat_to_string(&h, try ticksToNat(&h, case[0], case[1]));
        try std.testing.expectEqualStrings(case[2], string.bytes(text));
    }
}

pub fn lean_io_mono_ms_now(h: *Heap) Error!V {
    return monotonic(h, std.time.ns_per_ms);
}

pub fn lean_io_mono_nanos_now(h: *Heap) Error!V {
    return monotonic(h, 1);
}

pub fn lean_io_get_random_bytes(h: *Heap, n: usize) Error!V {
    const io = try getIo(h);
    const r = try array.lean_alloc_sarray(h, 1, n, n);
    if (n > 0) io.randomSecure(array.sarrayBytes(r)) catch |err| {
        h.dec(r);
        return failure(h, err, null);
    };
    return lean_io_result_mk_ok(h, r);
}

test {
    std.testing.refAllDecls(@This());
}
