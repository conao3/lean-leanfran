//! The heap of one call: allocation, reference counts, panics, the stack limit, the trampoline
//! and the constants that outlive a call.
//!
//! Every object belongs to the heap that allocated it. `deinit` returns all memory and closes all
//! resources, so a function that fails leaves its objects behind and needs no cleanup.

const std = @import("std");
const builtin = @import("builtin");
const options = @import("leanfran_options");
const lf = @import("../leanfran.zig");
const value = @import("value.zig");
const object = @import("object.zig");

const Allocator = std.mem.Allocator;
const V = value.V;
const none = value.none;
const Obj = object.Obj;
const Error = lf.Error;
const Diagnostics = lf.Diagnostics;

/// Smallest block, which holds the header and the link of a free list.
pub const min_object = 16;
/// Larger blocks are allocated one by one.
const max_small = 256;
const first_chunk = 4096;
const max_chunk = 256 << 10;
const default_stack_budget = 384 << 10;

const block_align: std.mem.Alignment = .@"16";

const Chunk = struct {
    next: ?*Chunk,
    len: usize,

    const prefix = std.mem.alignForward(usize, @sizeOf(Chunk), 16);
};

const Large = struct {
    prev: ?*Large,
    next: ?*Large,
    len: usize,

    const prefix = std.mem.alignForward(usize, @sizeOf(Large), 16);
};

const Free = extern struct { header: object.Header, next: ?*align(8) Free };

/// The result of a function in the trampoline: a value, or the function to call next, whose
/// arguments are in the buffer of the heap.
pub const Step = union(enum) {
    done: V,
    call: StepFn,
};

/// Reads its arguments with `Heap.stepArgs` before it does anything else.
pub const StepFn = *const fn (h: *Heap) Error!Step;

pub const Heap = struct {
    gpa: Allocator,
    chunks: ?*Chunk = null,
    bump: [*]align(8) u8 = undefined,
    bump_left: usize = 0,
    next_chunk: usize = first_chunk,
    free_lists: [max_small / 8 + 1]?*align(8) Free = @splat(null),
    large: ?*Large = null,
    externals: ?*object.External = null,
    /// Number of objects that are not freed.
    live: usize = 0,
    /// Lowest address that a frame may have.
    stack_limit: usize,
    /// `tls_stack_limit` before this heap, which `deinit` restores.
    prev_stack_limit: ?usize,
    io: ?std.Io = null,
    diag: ?*Diagnostics = null,
    on_panic: lf.OnPanic = .fail,
    /// Whether the heap evaluates a constant.
    persistent: bool = false,
    /// Whether a panic is recorded. The first one is kept.
    panicked: bool = false,
    /// The current standard input, output and error streams.
    streams: [3]V = @splat(none),
    step_len: usize = 0,
    step_fixed: [16]V = undefined,
    step_more: []V = &.{},

    /// The heap of a call. The heaps of a thread must end in the reverse order of their start.
    pub fn init(cx: lf.Call) Heap {
        const prev = lf.tls_stack_limit;
        const limit = stackLimit(prev, cx.stack_bytes);
        lf.tls_stack_limit = limit;
        return .{
            .gpa = cx.gpa,
            .stack_limit = limit,
            .prev_stack_limit = prev,
            .diag = cx.diag,
            .on_panic = cx.on_panic,
        };
    }

    pub fn initIo(cx: lf.IoCall) Heap {
        var h: Heap = .init(.{
            .gpa = cx.gpa,
            .diag = cx.diag,
            .on_panic = cx.on_panic,
            .stack_bytes = cx.stack_bytes,
        });
        h.io = cx.io;
        return h;
    }

    /// The heap of a constant, which `deinit` frees or `publish` keeps.
    fn initPersistent(gpa: Allocator, stack_limit: usize) Heap {
        return .{
            .gpa = gpa,
            .stack_limit = stack_limit,
            .prev_stack_limit = lf.tls_stack_limit,
            // A constant is shared by calls with both policies, so its panic is kept with its value.
            .on_panic = .proceed,
            .persistent = true,
        };
    }

    /// The limit of a call. `prev` is that of the code around it, which a call cannot exceed.
    fn stackLimit(prev: ?usize, stack_bytes: ?usize) usize {
        const outer = prev orelse return @frameAddress() -| (stack_bytes orelse default_stack_budget);
        return @max(outer, @frameAddress() -| (stack_bytes orelse return outer));
    }

    /// Closes the open resources and returns all memory.
    pub fn deinit(h: *Heap) void {
        while (h.externals) |e| {
            h.externals = e.next;
            e.class.finalize(h, e.data);
        }
        while (h.large) |l| {
            h.large = l.next;
            h.gpa.rawFree(blockOf(l, l.len), block_align, @returnAddress());
        }
        while (h.chunks) |c| {
            h.chunks = c.next;
            h.gpa.rawFree(blockOf(c, c.len), block_align, @returnAddress());
        }
        h.gpa.free(h.step_more);
        lf.tls_stack_limit = h.prev_stack_limit;
        h.* = undefined;
    }

    fn blockOf(p: anytype, len: usize) []u8 {
        const bytes: [*]u8 = @ptrCast(p);
        return bytes[0..len];
    }

    /// Drops the streams that the heap keeps and, with `rc_check`, asserts that no object is
    /// left. Call it after the result of a successful call is converted and dropped.
    pub fn checkLiveZero(h: *Heap) void {
        for (&h.streams) |*s| {
            if (s.* != none) h.dec(s.*);
            s.* = none;
        }
        if (options.rc_check and h.live != 0) {
            std.debug.panic("leanfran: {d} objects are still referenced after the call", .{h.live});
        }
    }

    // Allocation

    /// A block of `size` bytes. The caller writes the header.
    pub inline fn alloc(h: *Heap, size: usize) Error!Obj {
        if (size > max_small) return h.allocLarge(size);
        const class = (@max(size, min_object) + 7) / 8;
        if (h.free_lists[class]) |f| {
            h.free_lists[class] = f.next;
            h.live += 1;
            return @ptrCast(f);
        }
        if (h.bump_left < class * 8) try h.addChunk();
        const p = h.bump;
        h.bump = @alignCast(p + class * 8);
        h.bump_left -= class * 8;
        h.live += 1;
        return @ptrCast(p);
    }

    fn addChunk(h: *Heap) Error!void {
        @branchHint(.unlikely);
        const len = h.next_chunk;
        const raw = h.gpa.rawAlloc(len, block_align, @returnAddress()) orelse return error.OutOfMemory;
        const c: *Chunk = @ptrCast(@alignCast(raw));
        c.* = .{ .next = h.chunks, .len = len };
        h.chunks = c;
        h.bump = @alignCast(raw + Chunk.prefix);
        h.bump_left = len - Chunk.prefix;
        if (!h.persistent) h.next_chunk = @min(2 * len, max_chunk);
    }

    fn allocLarge(h: *Heap, size: usize) Error!Obj {
        const len = std.math.add(usize, size, Large.prefix) catch return error.OutOfMemory;
        const raw = h.gpa.rawAlloc(len, block_align, @returnAddress()) orelse return error.OutOfMemory;
        const l: *Large = @ptrCast(@alignCast(raw));
        l.* = .{ .prev = null, .next = h.large, .len = len };
        if (h.large) |next| next.prev = l;
        h.large = l;
        h.live += 1;
        return @ptrCast(@alignCast(raw + Large.prefix));
    }

    /// Frees the block of `p` and leaves its fields alone.
    pub fn free(h: *Heap, p: Obj) void {
        const size = object.byteSize(p);
        if (p.tag == object.tag_external) h.unlinkExternal(@ptrCast(p));
        if (std.debug.runtime_safety) object.markFreed(p);
        h.live -= 1;
        if (size <= max_small) {
            const f: *align(8) Free = @ptrCast(p);
            const class = (@max(size, min_object) + 7) / 8;
            f.next = h.free_lists[class];
            h.free_lists[class] = f;
            return;
        }
        const bytes: [*]u8 = @ptrCast(p);
        const l: *Large = @ptrCast(@alignCast(bytes - Large.prefix));
        if (l.prev) |prev| prev.next = l.next else h.large = l.next;
        if (l.next) |next| next.prev = l.prev;
        h.gpa.rawFree(blockOf(l, l.len), block_align, @returnAddress());
    }

    pub fn linkExternal(h: *Heap, e: *object.External) void {
        e.prev = null;
        e.next = h.externals;
        if (h.externals) |next| next.prev = e;
        h.externals = e;
    }

    fn unlinkExternal(h: *Heap, e: *object.External) void {
        if (e.prev) |prev| prev.next = e.next else h.externals = e.next;
        if (e.next) |next| next.prev = e.prev;
    }

    // Reference counts

    pub inline fn dec(h: *Heap, v: V) void {
        if (lastReference(v)) h.destroy(value.ptr(v));
    }

    /// Removes a reference and tells whether it was the last one.
    inline fn lastReference(v: V) bool {
        if (value.isScalar(v)) return false;
        const p = value.ptr(v);
        std.debug.assert(p.rc >= 0);
        if (p.rc == 0) return false;
        p.rc -= 1;
        return p.rc == 0;
    }

    /// Frees `first` and all objects that only it reaches, with a constant stack. The objects
    /// whose fields are not dropped yet form a list through their first field, which is dropped
    /// first; the other fields are dropped from the last one, and the number of fields shrinks.
    fn destroy(h: *Heap, first: Obj) void {
        @branchHint(.unlikely);
        var cur = first;
        var pending: V = none;
        next: while (true) {
            if (cur.tag == object.tag_thunk) {
                const t: *align(8) object.Thunk = @ptrCast(cur);
                if (t.value == none) {
                    t.value = t.closure;
                } else if (t.closure != none) {
                    // The message of a thunk that panicked, which has no fields.
                    h.dec(t.closure);
                }
            }
            const fields = object.children(cur);
            if (fields.len == 0) {
                h.release(cur);
            } else {
                const child = fields[0];
                fields[0] = pending;
                pending = value.fromPtr(cur);
                if (lastReference(child)) {
                    cur = value.ptr(child);
                    continue;
                }
            }
            while (pending != none) {
                const p = value.ptr(pending);
                const rest = object.children(p);
                if (rest.len > 1) {
                    const child = rest[rest.len - 1];
                    dropLastField(p);
                    if (lastReference(child)) {
                        cur = value.ptr(child);
                        continue :next;
                    }
                } else {
                    // The link, which an empty thunk or reference does not count as a field.
                    pending = if (rest.len == 1) rest[0] else none;
                    h.release(p);
                }
            }
            return;
        }
    }

    inline fn dropLastField(p: Obj) void {
        const v = value.fromPtr(p);
        switch (p.tag) {
            object.tag_closure => object.as(object.Closure, v).num_fixed -= 1,
            object.tag_array => object.as(object.Array, v).size -= 1,
            else => p.other -= 1,
        }
    }

    /// Frees one object without references, whose fields are dropped.
    fn release(h: *Heap, p: Obj) void {
        if (p.tag == object.tag_external) {
            const e: *object.External = @ptrCast(p);
            e.class.finalize(h, e.data);
        }
        h.free(p);
    }

    // Panics

    /// Records the panic message `msg` of Lean, `PANIC at <declaration> <position>: <text>`.
    pub fn recordPanic(h: *Heap, msg: []const u8) void {
        if (h.panicked) return;
        h.panicked = true;
        const d = h.diag orelse return;
        const prefix = "PANIC at ";
        if (std.mem.startsWith(u8, msg, prefix)) {
            if (std.mem.find(u8, msg, ": ")) |colon| {
                return d.set(msg[prefix.len..colon], msg[colon + 2 ..]);
            }
        }
        d.set("", msg);
    }

    /// The error of a panic without a value to go on with, for both `on_panic` policies.
    pub fn internalPanic(h: *Heap, msg: []const u8) Error {
        @branchHint(.cold);
        // An earlier panic with a value did not end the call. This one does.
        h.panicked = false;
        h.recordPanic(msg);
        return error.LeanPanic;
    }

    /// Fails when the stack of the call is used up.
    pub inline fn checkStack(h: *Heap) Error!void {
        const fp = @frameAddress();
        if (fp != 0 and fp < h.stack_limit) return error.StackOverflow;
    }

    // Trampoline

    /// The buffer for the `n` arguments of the next step.
    pub fn stepBuffer(h: *Heap, n: usize) Error![]V {
        h.step_len = n;
        if (n <= h.step_fixed.len) return h.step_fixed[0..n];
        if (n > h.step_more.len) {
            const new = try h.gpa.alloc(V, @max(n, 2 * h.step_more.len));
            h.gpa.free(h.step_more);
            h.step_more = new;
        }
        return h.step_more[0..n];
    }

    /// The arguments of the running step, until it calls anything else.
    pub inline fn stepArgs(h: *Heap) []const V {
        const n = h.step_len;
        return if (n <= h.step_fixed.len) h.step_fixed[0..n] else h.step_more[0..n];
    }

    /// A tail call of `func` with the owned `args`.
    pub fn tailCall(h: *Heap, func: StepFn, args: []const V) Error!Step {
        @memcpy(try h.stepBuffer(args.len), args);
        return .{ .call = func };
    }

    /// Calls `func` with the owned `args` and then every function that a step returns.
    pub fn runTrampoline(h: *Heap, func: StepFn, args: []const V) Error!V {
        return h.finishSteps(try h.tailCall(func, args));
    }

    pub fn finishSteps(h: *Heap, first: Step) Error!V {
        var step = first;
        while (true) switch (step) {
            .done => |v| return v,
            .call => |func| step = try func(h),
        };
    }

    // Persistent objects

    /// Makes `v` and all it reaches persistent. It must own them alone.
    pub fn markPersistent(h: *Heap, v: V) Error!void {
        var todo: std.ArrayList(Obj) = .empty;
        defer todo.deinit(h.gpa);
        try h.markOne(&todo, v);
        while (todo.pop()) |p| {
            for (object.children(p)) |c| try h.markOne(&todo, c);
            if (p.tag == object.tag_thunk) {
                const t: *align(8) object.Thunk = @ptrCast(p);
                if (t.closure != none) try h.markOne(&todo, t.closure);
            }
        }
    }

    fn markOne(h: *Heap, todo: *std.ArrayList(Obj), v: V) Error!void {
        if (value.isScalar(v)) return;
        const p = value.ptr(v);
        if (p.rc == 0) return;
        p.rc = 0;
        try todo.append(h.gpa, p);
    }

    /// Frees what a published persistent heap does not need any more. Its objects stay.
    fn publish(h: *Heap) void {
        h.gpa.free(h.step_more);
        h.* = undefined;
    }
};

// Constants

var persistent_lock: std.atomic.Mutex = .unlocked;
/// How often this thread has taken `persistent_lock`. A constant may need other constants, also
/// through a function of the host that starts a call of its own.
threadlocal var persistent_lock_depth: usize = 0;

fn lockPersistent() void {
    if (persistent_lock_depth == 0) {
        var spins: usize = 0;
        while (!persistent_lock.tryLock()) : (spins += 1) {
            if (spins < 100) std.atomic.spinLoopHint() else std.Thread.yield() catch {};
        }
    }
    persistent_lock_depth += 1;
}

fn unlockPersistent() void {
    persistent_lock_depth -= 1;
    if (persistent_lock_depth == 0) persistent_lock.unlock();
}

/// Releases the lock of the constants in the child of a `fork`, where the thread that held it does
/// not exist. A lock of the forking thread itself stays.
pub fn resetLocksAfterFork() void {
    if (persistent_lock_depth == 0) persistent_lock = .unlocked;
}

/// The value of an evaluation for all calls, or the panic that ended it.
pub const Evaluated = struct {
    /// `none` when the panic had no value to go on with.
    value: V,
    panicked: bool,
    diag: Diagnostics,
};

/// Evaluates a value that `lookup` does not find with the lock of the constants, on a heap that is
/// never freed. A failure other than a panic frees that heap, and the next use evaluates again.
pub fn Once(comptime Context: type) type {
    return struct {
        pub fn run(
            h: *Heap,
            cx: Context,
            gpa: Allocator,
        ) Error!V {
            lockPersistent();
            defer unlockPersistent();
            if (try cx.lookup(h)) |v| return v;
            try evaluate(h, cx, gpa);
            return (try cx.lookup(h)).?;
        }

        fn evaluate(h: *Heap, cx: Context, gpa: Allocator) Error!void {
            cx.begin();
            errdefer cx.abandon();
            var r: Evaluated = .{ .value = none, .panicked = false, .diag = .{} };
            var ph: Heap = .initPersistent(gpa, h.stack_limit);
            ph.diag = &r.diag;
            errdefer ph.deinit();
            if (Context.eval(&ph, cx)) |v| {
                r.value = v;
                try ph.markPersistent(v);
                r.panicked = ph.panicked;
            } else |err| {
                if (err != error.LeanPanic) return err;
                r.panicked = true;
                // Nothing refers to the objects of a panic without a value.
                ph.deinit();
                ph = .initPersistent(gpa, h.stack_limit);
            }
            try cx.store(gpa, r);
            // The heap stays from here on, so nothing after this can fail.
            ph.publish();
        }
    };
}

/// A persistent string.
pub fn persistentString(gpa: Allocator, text: []const u8) Error!V {
    var ph: Heap = .initPersistent(gpa, 0);
    errdefer ph.deinit();
    const s = try @import("string.zig").mk(&ph, text);
    try ph.markPersistent(s);
    ph.publish();
    return s;
}

/// Goes on after a stored panic, or fails, as the call wants.
pub fn replayPanic(h: *Heap, path: []const u8, msg: []const u8, v: V) Error!V {
    if (!h.panicked) {
        h.panicked = true;
        if (h.diag) |d| d.set(path, msg);
    }
    if (h.on_panic == .fail or v == none) return error.LeanPanic;
    return v;
}

pub const InitFn = *const fn (h: *Heap) Error!V;

/// A constant that the first use evaluates, for all threads and calls. An evaluation that runs
/// out of memory or stack is repeated by the next use.
pub const Lazy = struct {
    state: std.atomic.Value(u8) = .init(uninit),
    value: V = none,
    /// The panic of the evaluation.
    diag: Diagnostics = .{},

    const uninit = 0;
    const initing = 1;
    const done = 2;
    const done_panicked = 3;

    pub inline fn getOrInit(self: *Lazy, h: *Heap, func: InitFn) Error!V {
        if (self.state.load(.acquire) == done) return self.value;
        return self.getOrInitSlow(h, func, std.heap.page_allocator);
    }

    /// `getOrInit` with the allocator of the persistent heap.
    pub fn getOrInitSlow(self: *Lazy, h: *Heap, func: InitFn, gpa: Allocator) Error!V {
        const cx: Context = .{ .self = self, .func = func };
        // Another thread may set `initing` at any time, so only the final states count here.
        if (self.state.load(.acquire) == done_panicked) return (try cx.lookup(h)).?;
        return Once(Context).run(h, cx, gpa);
    }

    const Context = struct {
        self: *Lazy,
        func: InitFn,

        pub fn eval(h: *Heap, cx: Context) Error!V {
            return cx.func(h);
        }

        pub fn lookup(cx: Context, h: *Heap) Error!?V {
            return switch (cx.self.state.load(.acquire)) {
                uninit => null,
                // Only the thread that evaluates the constant gets here with the lock.
                initing => h.internalPanic("a constant depends on itself"),
                done => cx.self.value,
                else => try replayPanic(h, cx.self.diag.path(), cx.self.diag.message(), cx.self.value),
            };
        }

        pub fn begin(cx: Context) void {
            cx.self.state.store(initing, .monotonic);
        }

        pub fn abandon(cx: Context) void {
            cx.self.state.store(uninit, .monotonic);
        }

        pub fn store(cx: Context, gpa: Allocator, r: Evaluated) Error!void {
            _ = gpa;
            cx.self.value = r.value;
            cx.self.diag = r.diag;
            cx.self.state.store(if (r.panicked) done_panicked else done, .release);
        }
    };
};

// Panics of generated code

/// `panicCore`: records `msg` and goes on with `default`, or fails. Both are owned.
pub fn lean_panic_fn(h: *Heap, default: V, msg: V) Error!V {
    @branchHint(.cold);
    h.recordPanic(@import("string.zig").bytes(msg));
    if (h.on_panic == .fail) return error.LeanPanic;
    h.dec(msg);
    return default;
}

/// `lean_panic_fn` with a borrowed default value; the result is owned.
pub fn lean_panic_fn_borrowed(h: *Heap, default: V, msg: V) Error!V {
    object.lean_inc(default);
    return lean_panic_fn(h, default, msg);
}

pub fn lean_sorry(h: *Heap, synthetic: u8) Error!V {
    _ = synthetic;
    return h.internalPanic("executed 'sorry'");
}

pub fn lean_internal_panic_unreachable(h: *Heap) Error {
    return h.internalPanic("unreachable code has been reached");
}

pub fn lean_internal_panic_out_of_memory(h: *Heap) Error {
    _ = h;
    return error.OutOfMemory;
}

test {
    std.testing.refAllDecls(@This());
    std.testing.refAllDecls(Heap);
    std.testing.refAllDecls(Lazy);
}
