const std = @import("std");
const leanfran = @import("leanfran");
const support = @import("support.zig");
const rt = leanfran.rt;
const s = rt.string;
const object = rt.object;
const testing = std.testing;
const box = rt.box;
const str = support.str;

test "push works in place on one reference and copies a shared string" {
    var h = support.heap();
    var a = try s.lean_string_push(&h, str(&h, "ab"), 'c');
    const memory = a;
    // The first push made room for more.
    a = try s.lean_string_push(&h, a, 0x3042);
    try testing.expectEqual(memory, a);
    try testing.expectEqualStrings("abcあ", s.bytes(a));
    try testing.expectEqual(box(4), s.lean_string_length(a));
    try testing.expectEqual(box(6), s.lean_string_utf8_byte_size(a));

    object.lean_inc(a);
    const b = try s.lean_string_push(&h, a, '!');
    try testing.expect(a != b);
    try testing.expectEqualStrings("abcあ", s.bytes(a));
    try testing.expectEqual(1, rt.value.ptr(a).rc);
    try support.expectStr(&h, "abcあ!", b);

    // A string can be appended to itself.
    object.lean_inc(a);
    const twice = try s.lean_string_append(&h, a, a);
    try support.expectStr(&h, "abcあabcあ", twice);
    h.dec(a);
    try support.finish(&h);
}

test "a million pushes" {
    var h = support.heap();
    var a = str(&h, "");
    for (0..1_000_000) |_| a = try s.lean_string_push(&h, a, 0xE9);
    try testing.expectEqual(box(1_000_000), s.lean_string_length(a));
    try testing.expectEqual(2_000_000, s.bytes(a).len);
    h.dec(a);
    try support.finish(&h);
}

test "positions inside of a character" {
    var h = support.heap();
    const a = str(&h, "aあ𝄞");
    const Case = struct { pos: usize, get: u32, next: usize, prev: usize, valid: u8 };
    for ([_]Case{
        .{ .pos = 0, .get = 'a', .next = 1, .prev = 0, .valid = 1 },
        .{ .pos = 1, .get = 0x3042, .next = 4, .prev = 0, .valid = 1 },
        .{ .pos = 2, .get = 'A', .next = 3, .prev = 1, .valid = 0 },
        .{ .pos = 3, .get = 'A', .next = 4, .prev = 1, .valid = 0 },
        .{ .pos = 4, .get = 0x1D11E, .next = 8, .prev = 1, .valid = 1 },
        .{ .pos = 8, .get = 'A', .next = 9, .prev = 4, .valid = 1 },
        .{ .pos = 10, .get = 'A', .next = 11, .prev = 9, .valid = 0 },
    }) |c| {
        const p = box(c.pos);
        try testing.expectEqual(c.get, s.lean_string_utf8_get(a, p));
        try testing.expectEqual(box(c.next), try s.lean_string_utf8_next(&h, a, p));
        try testing.expectEqual(box(c.prev), try s.lean_string_utf8_prev(&h, a, p));
        try testing.expectEqual(c.valid, s.lean_string_is_valid_pos(a, p));
        try testing.expectEqual(@as(u8, @intFromBool(c.pos >= 8)), s.lean_string_utf8_at_end(a, p));
    }
    try testing.expectEqual(0x3042, s.lean_string_utf8_get_fast(a, box(1)));
    try testing.expectEqual(box(4), s.lean_string_utf8_next_fast(a, box(1)));
    try support.expectStr(&h, "あ", try s.lean_string_utf8_extract(&h, a, box(1), box(4)));
    try support.expectStr(&h, "あ𝄞", try s.lean_string_utf8_extract(&h, a, box(1), box(100)));
    try support.expectStr(&h, "", try s.lean_string_utf8_extract(&h, a, box(2), box(4)));
    try support.expectStr(&h, "axy𝄞", try s.lean_string_append(&h, try s.lean_string_utf8_set(&h, str(&h, "aあ"), box(1), 'x'), str(&h, "y𝄞")));
    // `append` borrows its second argument, so this test drops it with the heap.
    h.dec(a);
    try testing.expectEqual(1, h.live);
    h.deinit();
}

test "comparison and hash" {
    var h = support.heap();
    const a = str(&h, "abc");
    const b = str(&h, "abcd");
    const c = str(&h, "日本語テキスト");
    const e = str(&h, "");
    try testing.expectEqual(1, s.lean_string_dec_lt(a, b));
    try testing.expectEqual(0, s.lean_string_dec_lt(b, a));
    try testing.expectEqual(0, s.lean_string_dec_lt(a, a));
    try testing.expectEqual(1, s.lean_string_dec_eq(a, a));
    try testing.expectEqual(0, s.lean_string_dec_eq(a, b));
    try testing.expectEqual(13471000911841882655, s.lean_string_hash(a));
    try testing.expectEqual(9877294847684254529, s.lean_string_hash(e));
    try testing.expectEqual(10074661044560905498, s.lean_string_hash(c));
    rt.object.lean_inc(c);
    const bytes = try s.lean_string_to_utf8(&h, c);
    try testing.expectEqual(10074661044560905498, rt.array.lean_byte_array_hash(bytes));
    try testing.expectEqual(1, s.lean_string_validate_utf8(bytes));
    h.dec(try s.lean_string_from_utf8_unchecked(&h, bytes));
    for ([_]rt.V{ a, b, c, e }) |v| h.dec(v);
    try support.finish(&h);
}

test "lists of characters and intercalate" {
    var h = support.heap();
    const list = try s.lean_string_data(&h, str(&h, "aあ"));
    try support.expectStr(&h, "aあ", try s.lean_string_mk(&h, list));
    const parts = try support.cons(&h, str(&h, "x"), try support.cons(&h, str(&h, "y"), box(0)));
    try support.expectStr(&h, "x, y", try s.lean_string_intercalate(&h, str(&h, ", "), parts));
    try support.expectStr(&h, "", try s.lean_string_intercalate(&h, str(&h, ", "), box(0)));
    try support.finish(&h);
}
