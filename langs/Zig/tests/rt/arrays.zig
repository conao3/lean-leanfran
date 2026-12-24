const std = @import("std");
const leanfran = @import("leanfran");
const support = @import("support.zig");
const rt = leanfran.rt;
const a = rt.array;
const object = rt.object;
const testing = std.testing;
const V = rt.V;
const box = rt.box;

fn expectItems(expected: []const usize, v: V) !void {
    try testing.expectEqual(expected.len, a.lean_array_size(v));
    for (expected, a.items(v)) |e, x| try testing.expectEqual(box(e), x);
}

test "push works in place on one reference and copies a shared array" {
    var h = support.heap();
    var x = try a.lean_mk_empty_array_with_capacity(&h, box(4));
    const memory = x;
    for (1..5) |i| x = try a.lean_array_push(&h, x, box(i));
    try testing.expectEqual(memory, x);
    x = try a.lean_array_push(&h, x, box(5));
    try expectItems(&.{ 1, 2, 3, 4, 5 }, x);

    object.lean_inc(x);
    const y = try a.lean_array_push(&h, x, box(6));
    try testing.expect(x != y);
    try testing.expectEqual(1, rt.value.ptr(x).rc);
    try expectItems(&.{ 1, 2, 3, 4, 5 }, x);
    try expectItems(&.{ 1, 2, 3, 4, 5, 6 }, y);
    h.dec(x);
    h.dec(y);
    try support.finish(&h);
}

test "a copy shares the elements" {
    var h = support.heap();
    const s = support.str(&h, "shared");
    const x = try a.lean_mk_array(&h, box(3), s);
    try testing.expectEqual(3, rt.value.ptr(s).rc);
    object.lean_inc(x);
    const y = try a.lean_array_fset(&h, x, box(1), box(0));
    try testing.expectEqual(5, rt.value.ptr(s).rc);
    // Changes of an array with one reference stay in its memory.
    try testing.expectEqual(y, try a.lean_array_uset(&h, y, 0, box(9)));
    try testing.expectEqual(4, rt.value.ptr(s).rc);
    try testing.expectEqual(y, try a.lean_array_fswap(&h, y, box(0), box(2)));
    try testing.expectEqual(s, a.items(y)[0]);
    try testing.expectEqual(y, try a.lean_array_pop(&h, y));
    try testing.expectEqual(box(2), a.lean_array_get_size(y));
    const got = a.lean_array_fget(x, box(2));
    try testing.expectEqual(s, got);
    h.dec(got);
    h.dec(x);
    h.dec(y);
    try support.finish(&h);
}

test "operations out of bounds" {
    var h = support.heap();
    var x = try a.mkArray(&h, &.{ box(1), box(2) });
    x = try a.lean_array_swap(&h, x, box(0), box(5));
    x = try a.lean_array_swap(&h, x, box(0), box(1));
    try expectItems(&.{ 2, 1 }, x);
    for (0..3) |_| x = try a.lean_array_pop(&h, x);
    try expectItems(&.{}, x);
    h.dec(x);
    const huge = support.nat(&h, "36893488147419103232");
    try testing.expectError(error.OutOfMemory, a.lean_mk_empty_array_with_capacity(&h, huge));
    h.dec(huge);
    try testing.expectError(error.OutOfMemory, a.lean_mk_empty_array_with_capacity(&h, box(std.math.maxInt(u62))));
    try support.finish(&h);

    var diag: leanfran.Diagnostics = .{};
    var p: rt.Heap = .init(.{ .gpa = testing.allocator, .diag = &diag, .on_panic = .proceed });
    const y = try a.mkArray(&p, &.{box(1)});
    try testing.expectEqual(box(1), try a.lean_array_get(&p, box(7), y, box(0)));
    try testing.expectEqualStrings("", diag.message());
    try testing.expectEqual(box(7), try a.lean_array_get(&p, box(7), y, box(1)));
    try testing.expect(diag.message().len > 0);
    p.dec(y);
    try support.finish(&p);
}

test "lists" {
    var h = support.heap();
    const list = try support.cons(&h, support.str(&h, "x"), try support.cons(&h, box(2), box(0)));
    const x = try a.lean_array_mk(&h, list);
    try testing.expectEqual(box(2), a.lean_array_get_size(x));
    const back = try a.lean_array_to_list(&h, x);
    try testing.expectEqualStrings("x", rt.string.bytes(object.lean_ctor_get(back, 0)));
    h.dec(back);
    try support.finish(&h);
}

test "ByteArray" {
    var h = support.heap();
    var x = try a.lean_mk_empty_byte_array(&h, box(3));
    const memory = x;
    for ("abc") |c| x = try a.lean_byte_array_push(&h, x, c);
    try testing.expectEqual(memory, x);
    object.lean_inc(x);
    const y = try a.lean_byte_array_push(&h, x, 'd');
    try testing.expectEqualStrings("abc", a.sarrayBytes(x));
    try testing.expectEqualStrings("abcd", a.sarrayBytes(y));
    try testing.expectEqual('d', a.lean_byte_array_get(y, box(3)));
    try testing.expectEqual(0, a.lean_byte_array_get(y, box(4)));
    x = try a.lean_byte_array_fset(&h, x, box(0), 'z');
    x = try a.lean_byte_array_set(&h, x, box(3), 'z');
    try testing.expectEqualStrings("zbc", a.sarrayBytes(x));

    // Within, over the end of, and into the source itself.
    x = try a.lean_byte_array_copy_slice(&h, y, box(1), x, box(2), box(9), 1);
    try testing.expectEqualStrings("zbbcd", a.sarrayBytes(x));
    object.lean_inc(x);
    x = try a.lean_byte_array_copy_slice(&h, x, box(0), x, box(1), box(4), 0);
    try testing.expectEqualStrings("zzbbc", a.sarrayBytes(x));
    h.dec(y);
    // `src` was borrowed: the copy left the original with one reference.
    try testing.expectEqual(2, h.live);
    h.deinit();
}

test "ByteArray and FloatArray from arrays" {
    var h = support.heap();
    const x = try a.lean_byte_array_mk(&h, try a.mkArray(&h, &.{ box(1), box(255) }));
    try testing.expectEqualSlices(u8, &.{ 1, 255 }, a.sarrayBytes(x));
    const y = try a.lean_byte_array_data(&h, x);
    try expectItems(&.{ 1, 255 }, y);
    h.dec(y);
    var f = try a.lean_mk_empty_float_array(&h, box(0));
    for (0..100) |i| f = try a.lean_float_array_push(&h, f, @floatFromInt(i));
    const memory = f;
    f = try a.lean_float_array_fset(&h, f, box(99), -0.5);
    try testing.expectEqual(memory, f);
    try testing.expectEqual(-0.5, a.lean_float_array_fget(f, box(99)));
    try testing.expectEqual(0, a.lean_float_array_get(f, box(100)));
    try testing.expectEqual(box(100), a.lean_float_array_size(f));
    const d = try a.lean_float_array_data(&h, f);
    try testing.expectEqual(98, object.lean_unbox_float(a.items(d)[98]));
    h.dec(try a.lean_float_array_mk(&h, d));
    try support.finish(&h);
}
