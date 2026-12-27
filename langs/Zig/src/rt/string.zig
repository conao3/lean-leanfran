//! `String`: UTF-8 bytes with a terminating NUL. A position is a byte offset. A string with one
//! reference is changed in place.

const std = @import("std");
const lf = @import("../leanfran.zig");
const value = @import("value.zig");
const object = @import("object.zig");
const bigint = @import("bigint.zig");
const array = @import("array.zig");
const Heap = @import("heap.zig").Heap;

const Error = lf.Error;
const V = value.V;
const String = object.String;
const box = value.box;
const unbox = value.unbox;
const isScalar = value.isScalar;
const isExclusive = object.isExclusive;

/// The result of reading a character where there is none.
pub const default_char: u32 = 'A';

// Representation

inline fn str(v: V) *align(8) String {
    std.debug.assert(value.ptr(v).tag == object.tag_string);
    return object.as(String, v);
}

inline fn data(v: V) [*]align(8) u8 {
    return object.tailBytes(String, v);
}

/// The text of `v`, which lives as long as `v`.
pub inline fn bytes(v: V) []const u8 {
    return data(v)[0 .. str(v).size - 1];
}

fn alloc(h: *Heap, len: usize, capacity: usize, chars: usize) Error!V {
    const size = std.math.add(usize, capacity, @sizeOf(String)) catch return error.OutOfMemory;
    const p = try h.alloc(size);
    object.setHeader(p, object.tag_string, 0, 0);
    const v = value.fromPtr(p);
    const s = object.as(String, v);
    s.size = len + 1;
    s.capacity = capacity;
    s.length = chars;
    data(v)[len] = 0;
    return v;
}

/// A string of valid UTF-8 with `chars` code points.
pub fn mkCounted(h: *Heap, text: []const u8, chars: usize) Error!V {
    const v = try alloc(h, text.len, text.len + 1, chars);
    @memcpy(data(v)[0..text.len], text);
    return v;
}

/// A string of valid UTF-8.
pub fn mk(h: *Heap, text: []const u8) Error!V {
    return mkCounted(h, text, countChars(text));
}

pub fn mkAscii(h: *Heap, text: []const u8) Error!V {
    return mkCounted(h, text, text.len);
}

/// A string of any bytes. Each invalid byte becomes U+FFFD with the continuation bytes after it.
pub fn mkLossy(h: *Heap, text: []const u8) Error!V {
    if (std.unicode.utf8ValidateSlice(text)) return mk(h, text);
    var out: std.ArrayList(u8) = .empty;
    defer out.deinit(h.gpa);
    var i: usize = 0;
    while (i < text.len) {
        const n = charSize(text[i]);
        if (i + n <= text.len and std.unicode.utf8ValidateSlice(text[i..][0..n])) {
            try out.appendSlice(h.gpa, text[i..][0..n]);
            i += n;
        } else {
            try out.appendSlice(h.gpa, "\u{FFFD}");
            i += 1;
            while (i < text.len and text[i] & 0xC0 == 0x80) i += 1;
        }
    }
    return mk(h, out.items);
}

/// A string literal.
pub fn lean_mk_string(h: *Heap, text: []const u8) Error!V {
    return mk(h, text);
}

fn countChars(text: []const u8) usize {
    var n: usize = 0;
    for (text) |c| n += @intFromBool(c & 0xC0 != 0x80);
    return n;
}

inline fn isFirstByte(c: u8) bool {
    return c & 0x80 == 0 or c & 0xE0 == 0xC0 or c & 0xF0 == 0xE0 or c & 0xF8 == 0xF0;
}

/// The size of the character that starts with `c`, or 1 for any other byte.
inline fn charSize(c: u8) usize {
    if (c & 0xE0 == 0xC0) return 2;
    if (c & 0xF0 == 0xE0) return 3;
    if (c & 0xF8 == 0xF0) return 4;
    return 1;
}

fn encode(buf: *[4]u8, c: u32) []const u8 {
    if (c < 0x80) {
        buf[0] = @truncate(c);
        return buf[0..1];
    }
    const n: usize = if (c < 0x800) 2 else if (c < 0x10000) 3 else 4;
    var rest = c;
    var i = n;
    while (i > 1) {
        i -= 1;
        buf[i] = @truncate(0x80 | (rest & 0x3F));
        rest >>= 6;
    }
    const lead: u32 = switch (n) {
        2 => 0xC0,
        3 => 0xE0,
        else => 0xF0,
    };
    buf[0] = @truncate(lead | rest);
    return buf[0..n];
}

fn decode(s: []const u8, i: usize) ?u32 {
    const c: u32 = s[i];
    if (c & 0x80 == 0) return c;
    const n = charSize(s[i]);
    if (n == 1 or i + n > s.len) return null;
    var r = c & (@as(u32, 0x7F) >> @intCast(n));
    for (s[i + 1 ..][0 .. n - 1]) |b| r = r << 6 | (b & 0x3F);
    const valid = switch (n) {
        2 => r >= 0x80,
        3 => r >= 0x800 and !(r >= 0xD800 and r <= 0xDFFF),
        else => r >= 0x10000 and r <= 0x10FFFF,
    };
    return if (valid) r else null;
}

// Changes

/// Appends to the owned `s`. `text` may be a part of `s`.
fn appendBytes(h: *Heap, s: V, text: []const u8, chars: usize) Error!V {
    const old = str(s);
    const len = old.size - 1;
    const new_len = std.math.add(usize, len, text.len) catch return error.OutOfMemory;
    if (isExclusive(s) and new_len < old.capacity) {
        @memcpy(data(s)[len..][0..text.len], text);
        data(s)[new_len] = 0;
        old.size = new_len + 1;
        old.length += chars;
        return s;
    }
    const capacity = std.math.mul(usize, new_len + 1, 2) catch return error.OutOfMemory;
    const r = try alloc(h, new_len, capacity, old.length + chars);
    @memcpy(data(r)[0..len], bytes(s));
    @memcpy(data(r)[len..][0..text.len], text);
    h.dec(s);
    return r;
}

/// Consumes `s`.
pub fn lean_string_push(h: *Heap, s: V, c: u32) Error!V {
    var buf: [4]u8 = undefined;
    return appendBytes(h, s, encode(&buf, c), 1);
}

/// Consumes `a` and borrows `b`.
pub fn lean_string_append(h: *Heap, a: V, b: V) Error!V {
    return appendBytes(h, a, bytes(b), str(b).length);
}

/// `String.set`; consumes `s` and borrows `pos`.
pub fn lean_string_utf8_set(h: *Heap, s: V, pos: V, c: u32) Error!V {
    if (!isScalar(pos)) return s;
    const i = unbox(pos);
    const text = bytes(s);
    if (i >= text.len) return s;
    const old = text[i];
    if (!isFirstByte(old)) return s;
    var buf: [4]u8 = undefined;
    const new = encode(&buf, c);
    const old_size = @min(charSize(old), text.len - i);
    if (new.len == old_size and isExclusive(s)) {
        @memcpy(data(s)[i..][0..new.len], new);
        return s;
    }
    const len = text.len - old_size + new.len;
    const r = try alloc(h, len, len + 1, str(s).length);
    @memcpy(data(r)[0..i], text[0..i]);
    @memcpy(data(r)[i..][0..new.len], new);
    @memcpy(data(r)[i + new.len .. len], text[i + old_size ..]);
    h.dec(s);
    return r;
}

// Lists

fn listChars(list: V) struct { size: usize, chars: usize } {
    var size: usize = 0;
    var chars: usize = 0;
    var l = list;
    var buf: [4]u8 = undefined;
    while (!isScalar(l)) : (l = object.lean_ctor_get(l, 1)) {
        size += encode(&buf, object.lean_unbox_uint32(object.lean_ctor_get(l, 0))).len;
        chars += 1;
    }
    return .{ .size = size, .chars = chars };
}

/// `String.ofList`; consumes the list.
pub fn lean_string_mk(h: *Heap, list: V) Error!V {
    const n = listChars(list);
    const r = try alloc(h, n.size, n.size + 1, n.chars);
    var i: usize = 0;
    var l = list;
    while (!isScalar(l)) : (l = object.lean_ctor_get(l, 1)) {
        var buf: [4]u8 = undefined;
        const c = encode(&buf, object.lean_unbox_uint32(object.lean_ctor_get(l, 0)));
        @memcpy(data(r)[i..][0..c.len], c);
        i += c.len;
    }
    h.dec(list);
    return r;
}

/// `String.toList`; consumes `s`.
pub fn lean_string_data(h: *Heap, s: V) Error!V {
    const text = bytes(s);
    var list = box(0);
    var end = text.len;
    while (end > 0) {
        var i = end - 1;
        while (i > 0 and !isFirstByte(text[i])) i -= 1;
        list = try object.ctor(h, 1, &.{ box(decode(text, i) orelse default_char), list });
        end = i;
    }
    h.dec(s);
    return list;
}

/// `String.intercalate`; consumes both arguments.
pub fn lean_string_intercalate(h: *Heap, sep: V, list: V) Error!V {
    var size: usize = 0;
    var chars: usize = 0;
    var l = list;
    while (!isScalar(l)) {
        const s = object.lean_ctor_get(l, 0);
        l = object.lean_ctor_get(l, 1);
        size += bytes(s).len;
        chars += str(s).length;
        if (!isScalar(l)) {
            size += bytes(sep).len;
            chars += str(sep).length;
        }
    }
    const r = try alloc(h, size, size + 1, chars);
    var i: usize = 0;
    l = list;
    while (!isScalar(l)) {
        const s = bytes(object.lean_ctor_get(l, 0));
        l = object.lean_ctor_get(l, 1);
        @memcpy(data(r)[i..][0..s.len], s);
        i += s.len;
        if (!isScalar(l)) {
            @memcpy(data(r)[i..][0..bytes(sep).len], bytes(sep));
            i += bytes(sep).len;
        }
    }
    h.dec(sep);
    h.dec(list);
    return r;
}

// Reading. All arguments are borrowed.

pub inline fn lean_string_length(s: V) V {
    return box(str(s).length);
}

pub inline fn lean_string_utf8_byte_size(s: V) V {
    return box(bytes(s).len);
}

pub fn lean_string_utf8_get(s: V, pos: V) u32 {
    if (!isScalar(pos) or unbox(pos) >= bytes(s).len) return default_char;
    return decode(bytes(s), unbox(pos)) orelse default_char;
}

pub inline fn lean_string_utf8_get_fast(s: V, pos: V) u32 {
    const c = data(s)[unbox(pos)];
    return if (c & 0x80 == 0) c else decode(bytes(s), unbox(pos)) orelse default_char;
}

pub fn lean_string_utf8_get_opt(h: *Heap, s: V, pos: V) Error!V {
    if (!isScalar(pos) or unbox(pos) >= bytes(s).len) return box(0);
    const c = decode(bytes(s), unbox(pos)) orelse return box(0);
    return object.ctor(h, 1, &.{box(c)});
}

pub fn lean_string_utf8_get_bang(h: *Heap, s: V, pos: V) Error!u32 {
    if (isScalar(pos) and unbox(pos) < bytes(s).len) {
        if (decode(bytes(s), unbox(pos))) |c| return c;
    }
    h.recordPanic("Error: invalid `String.Pos` at `String.get!`");
    return if (h.on_panic == .fail) error.LeanPanic else default_char;
}

/// The position after the character at `pos`, or `pos + 1` where no character starts.
pub fn lean_string_utf8_next(h: *Heap, s: V, pos: V) Error!V {
    if (!isScalar(pos) or unbox(pos) >= bytes(s).len) return bigint.lean_nat_succ(h, pos);
    return box(unbox(pos) + charSize(bytes(s)[unbox(pos)]));
}

pub inline fn lean_string_utf8_next_fast(s: V, pos: V) V {
    return box(unbox(pos) + charSize(data(s)[unbox(pos)]));
}

pub fn lean_string_utf8_prev(h: *Heap, s: V, pos: V) Error!V {
    const text = bytes(s);
    if (!isScalar(pos) or unbox(pos) == 0 or unbox(pos) > text.len) return bigint.lean_nat_pred(h, pos);
    var i = unbox(pos) - 1;
    while (i > 0 and !isFirstByte(text[i])) i -= 1;
    return box(i);
}

pub fn lean_string_is_valid_pos(s: V, pos: V) u8 {
    if (!isScalar(pos)) return 0;
    const i = unbox(pos);
    const text = bytes(s);
    return @intFromBool(i == text.len or (i < text.len and isFirstByte(text[i])));
}

pub inline fn lean_string_utf8_at_end(s: V, pos: V) u8 {
    return @intFromBool(!isScalar(pos) or unbox(pos) >= bytes(s).len);
}

pub fn lean_string_utf8_extract(h: *Heap, s: V, begin: V, end: V) Error!V {
    const text = bytes(s);
    const b = if (isScalar(begin)) unbox(begin) else std.math.maxInt(usize);
    var e = if (isScalar(end)) unbox(end) else std.math.maxInt(usize);
    if (b >= e or b >= text.len or !isFirstByte(text[b])) return mk(h, "");
    if (e >= text.len or !isFirstByte(text[e])) e = text.len;
    return mk(h, text[b..e]);
}

pub fn lean_string_utf8_extract_fast(h: *Heap, s: V, begin: V, end: V) Error!V {
    if (unbox(begin) >= unbox(end)) return mk(h, "");
    return mk(h, bytes(s)[unbox(begin)..unbox(end)]);
}

pub inline fn lean_string_get_byte_fast(s: V, pos: V) u8 {
    return data(s)[unbox(pos)];
}

pub inline fn lean_string_uget_byte_fast(s: V, pos: usize) u8 {
    return data(s)[pos];
}

pub fn lean_string_dec_eq(a: V, b: V) u8 {
    return @intFromBool(a == b or std.mem.eql(u8, bytes(a), bytes(b)));
}

pub fn lean_string_dec_lt(a: V, b: V) u8 {
    return @intFromBool(std.mem.order(u8, bytes(a), bytes(b)) == .lt);
}

/// `compare` as the index of the constructor of `Ordering`.
pub fn lean_string_compare(a: V, b: V) u8 {
    return ordering(bytes(a), bytes(b));
}

pub fn ordering(a: []const u8, b: []const u8) u8 {
    return switch (std.mem.order(u8, a, b)) {
        .lt => 0,
        .eq => 1,
        .gt => 2,
    };
}

pub fn lean_string_memcmp(a: V, b: V, a_start: V, b_start: V, len: V) u8 {
    const n = unbox(len);
    return @intFromBool(std.mem.eql(u8, bytes(a)[unbox(a_start)..][0..n], bytes(b)[unbox(b_start)..][0..n]));
}

pub fn lean_string_memcmp_compare(a: V, b: V, a_start: V, b_start: V, len: V) u8 {
    const n = unbox(len);
    return ordering(bytes(a)[unbox(a_start)..][0..n], bytes(b)[unbox(b_start)..][0..n]);
}

pub fn lean_string_memcmp_lt(a: V, b: V, a_start: V, b_start: V, len: V) u8 {
    return @intFromBool(lean_string_memcmp_compare(a, b, a_start, b_start, len) == 0);
}

/// The hash of `hash_str` in the C runtime, MurmurHash64A.
pub fn hashBytes(text: []const u8, seed: u64) u64 {
    const m: u64 = 0xc6a4a7935bd1e995;
    var h = seed ^ (@as(u64, text.len) *% m);
    var i: usize = 0;
    while (i + 8 <= text.len) : (i += 8) {
        var k = std.mem.readInt(u64, text[i..][0..8], .little) *% m;
        k ^= k >> 47;
        h = (h ^ (k *% m)) *% m;
    }
    if (i < text.len) {
        var last: u64 = 0;
        for (text[i..], 0..) |b, n| last |= @as(u64, b) << @intCast(8 * n);
        h = (h ^ last) *% m;
    }
    h = (h ^ (h >> 47)) *% m;
    return h ^ (h >> 47);
}

pub fn lean_string_hash(s: V) u64 {
    return hashBytes(bytes(s), 11);
}

/// The text of a `String.Slice`: a string with its first and its end position.
fn sliceBytes(slice: V) []const u8 {
    const first = unbox(object.lean_ctor_get(slice, 1));
    return bytes(object.lean_ctor_get(slice, 0))[first..unbox(object.lean_ctor_get(slice, 2))];
}

pub fn lean_slice_hash(slice: V) u64 {
    return hashBytes(sliceBytes(slice), 11);
}

pub fn lean_slice_dec_lt(a: V, b: V) u8 {
    return @intFromBool(std.mem.order(u8, sliceBytes(a), sliceBytes(b)) == .lt);
}

// Byte arrays

/// Consumes the string.
pub fn lean_string_to_utf8(h: *Heap, s: V) Error!V {
    defer h.dec(s);
    return array.mkBytes(h, bytes(s));
}

pub fn lean_string_validate_utf8(a: V) u8 {
    return @intFromBool(std.unicode.utf8ValidateSlice(array.sarrayBytes(a)));
}

/// Consumes the byte array.
pub fn lean_string_from_utf8_unchecked(h: *Heap, a: V) Error!V {
    const s = try mk(h, array.sarrayBytes(a));
    h.dec(a);
    return s;
}

test {
    std.testing.refAllDecls(@This());
}
