package io.github.conao3.leanfran.rt;

import java.nio.charset.StandardCharsets;
import java.util.Arrays;

abstract class RtStrings extends RtArrays {
    public static LString string(String value) {
        byte[] data = value.getBytes(StandardCharsets.UTF_8);
        return new LString(data, data.length, value.codePointCount(0, value.length()));
    }

    public static String asString(Object value) { return ((LString) value).toString(); }

    public static Object lean_mk_string(String value) { return string(value); }
    public static Object lean_nat_repr(Object n) { return string(n.toString()); }
    public static Object lean_int_repr(Object n) { return string(n.toString()); }
    public static Object lean_string_of_usize(long n) { return string(Long.toUnsignedString(n)); }
    public static Object lean_string_length(Object x) { return box(((LString) x).count); }
    public static long lean_string_len(Object x) { return ((LString) x).count; }
    public static long lean_string_size(Object x) { return ((LString) x).size + 1L; }
    public static Object lean_string_utf8_byte_size(Object x) { return box(((LString) x).size); }

    private static LString exclusiveString(Object value) {
        LString a = (LString) value;
        if (a.rc == 1) {
            return a;
        }
        LString copy = new LString(Arrays.copyOf(a.data, a.size), a.size, a.count);
        dec(a);
        return copy;
    }

    private static void ensureCapacity(LString a, int size) {
        if (size > a.data.length) {
            a.data = Arrays.copyOf(a.data, grow(a.data.length, size));
        }
    }

    public static Object lean_string_append(Object left, Object right) {
        LString a = exclusiveString(left);
        LString b = (LString) right;
        int next = Math.addExact(a.size, b.size);
        ensureCapacity(a, next);
        System.arraycopy(b.data, 0, a.data, a.size, b.size);
        a.size = next;
        a.count += b.count;
        return a;
    }

    private static int scalar(int c) {
        return Character.isValidCodePoint(c) && !(0xd800 <= c && c <= 0xdfff) ? c : 0xfffd;
    }

    private static int width(int c) {
        if (c < 0x80) {
            return 1;
        }
        if (c < 0x800) {
            return 2;
        }
        return c < 0x10000 ? 3 : 4;
    }

    private static void encode(byte[] data, int offset, int c, int n) {
        for (int i = n - 1; i > 0; i--) {
            data[offset + i] = (byte) (0x80 | (c & 0x3f));
            c >>>= 6;
        }
        data[offset] = (byte) (c | switch (n) {
            case 1 -> 0;
            case 2 -> 0xc0;
            case 3 -> 0xe0;
            default -> 0xf0;
        });
    }

    private static boolean continuation(byte value) { return (value & 0xc0) == 0x80; }

    private static int utf8Width(byte value) {
        int lead = Byte.toUnsignedInt(value);
        if (lead < 0x80) {
            return 1;
        }
        if (lead < 0xc2 || lead > 0xf4) {
            return 0;
        }
        return lead < 0xe0 ? 2 : lead < 0xf0 ? 3 : 4;
    }

    private static int decode(byte[] data, int offset, int n) {
        int mask = switch (n) {
            case 1 -> 0x7f;
            case 2 -> 0x1f;
            case 3 -> 0x0f;
            default -> 0x07;
        };
        int value = data[offset] & mask;
        for (int i = 1; i < n; i++) {
            value = (value << 6) | (data[offset + i] & 0x3f);
        }
        return value;
    }

    private static int validWidth(byte[] bytes, int i, int size) {
        int n = utf8Width(bytes[i]);
        if (n == 0 || n > size - i) {
            return 0;
        }
        for (int j = 1; j < n; j++) {
            if (!continuation(bytes[i + j])) {
                return 0;
            }
        }
        int cp = decode(bytes, i, n);
        return scalar(cp) == cp && width(cp) == n ? n : 0;
    }

    private static int runeWidth(LString s, Object i) {
        return inBounds(i, s.size) ? validWidth(s.data, (int) unbox(i), s.size) : 0;
    }

    public static Object lean_string_push(Object value, int c) {
        LString a = exclusiveString(value);
        int cp = scalar(c);
        int width = width(cp);
        int size = Math.addExact(a.size, width);
        ensureCapacity(a, size);
        encode(a.data, a.size, cp, width);
        a.size = size;
        a.count++;
        return a;
    }

    public static Object lean_string_mk(Object list) {
        LString s = new LString(new byte[0], 0, 0);
        for (Object cell = list; cell instanceof Ctor; cell = getObj(cell, 1)) {
            lean_string_push(s, (int) unbox(getObj(cell, 0)));
        }
        dec(list);
        return s;
    }

    public static int lean_string_dec_eq(Object left, Object right) {
        LString a = (LString) left;
        LString b = (LString) right;
        return bool(a == b || Arrays.equals(a.data, 0, a.size, b.data, 0, b.size));
    }

    private static int compareStrings(Object left, Object right) {
        LString a = (LString) left;
        LString b = (LString) right;
        return Arrays.compareUnsigned(a.data, 0, a.size, b.data, 0, b.size);
    }

    public static int lean_string_dec_lt(Object left, Object right) { return bool(compareStrings(left, right) < 0); }
    public static int lean_string_lt(Object left, Object right) { return lean_string_dec_lt(left, right); }
    public static int lean_string_compare(Object left, Object right) {
        return Integer.signum(compareStrings(left, right)) + 1;
    }

    public static int lean_string_is_valid_pos(Object value, Object i) {
        LString a = (LString) value;
        return bool(i instanceof Long n && n >= 0
                && (n == a.size || n < a.size && !continuation(a.data[n.intValue()])));
    }

    public static int lean_string_utf8_at_end(Object value, Object i) {
        return bool(!inBounds(i, ((LString) value).size));
    }

    public static int lean_string_utf8_get(Object value, Object i) {
        LString a = (LString) value;
        int n = runeWidth(a, i);
        return n == 0 ? 'A' : decode(a.data, (int) unbox(i), n);
    }
    public static int lean_string_utf8_get_fast(Object a, Object i) { return lean_string_utf8_get(a, i); }
    public static Object lean_string_utf8_get_opt(Object value, Object i) {
        LString a = (LString) value;
        int n = runeWidth(a, i);
        return n == 0 ? ZERO : construct(1, box(decode(a.data, (int) unbox(i), n)));
    }
    public static int lean_string_utf8_get_bang(Object value, Object i) {
        LString a = (LString) value;
        int n = runeWidth(a, i);
        if (n == 0) {
            throw new InternalPanic("Invalid String.Pos at String.get!");
        }
        return decode(a.data, (int) unbox(i), n);
    }

    public static int lean_string_uget_byte_fast(Object value, long i) {
        LString a = (LString) value;
        return i == a.size ? 0 : Byte.toUnsignedInt(a.data[Math.toIntExact(i)]);
    }
    public static int lean_string_get_byte_fast(Object value, Object i) {
        return lean_string_uget_byte_fast(value, unbox(i));
    }

    public static Object lean_string_utf8_next(Object value, Object i) {
        return lean_nat_add(i, box(Math.max(1, runeWidth((LString) value, i))));
    }
    public static Object lean_string_utf8_next_fast(Object value, Object i) {
        return lean_string_utf8_next(value, i);
    }
    public static Object lean_string_utf8_prev(Object value, Object i) {
        LString a = (LString) value;
        if (!(i instanceof Long offset) || offset > a.size) {
            return lean_nat_pred(i);
        }
        int p = offset.intValue();
        while (p > 0 && continuation(a.data[--p])) {
            // Skip continuation bytes.
        }
        return box(p);
    }

    public static Object lean_string_utf8_extract(Object value, Object start, Object end) {
        LString a = (LString) value;
        if (lean_string_is_valid_pos(a, start) == 0) {
            return string("");
        }
        int from = (int) unbox(start);
        int to = lean_string_is_valid_pos(a, end) == 0 ? a.size : (int) unbox(end);
        if (to <= from) {
            return string("");
        }
        int count = 0;
        for (int i = from; i < to; i++) {
            if (!continuation(a.data[i])) {
                count++;
            }
        }
        return new LString(Arrays.copyOfRange(a.data, from, to), to - from, count);
    }

    public static Object lean_string_utf8_extract_fast(Object a, Object start, Object end) {
        return lean_string_utf8_extract(a, start, end);
    }

    public static Object lean_string_utf8_set(Object value, Object i, int c) {
        LString a = (LString) value;
        int old = runeWidth(a, i);
        if (old == 0) {
            return value;
        }
        a = exclusiveString(a);
        int start = (int) unbox(i);
        int cp = scalar(c);
        int next = width(cp);
        int size = Math.addExact(a.size, next - old);
        if (old != next) {
            ensureCapacity(a, size);
            System.arraycopy(a.data, start + old, a.data, start + next, a.size - start - old);
        }
        encode(a.data, start, cp, next);
        a.size = size;
        return a;
    }

    public static Object lean_string_to_utf8(Object value) {
        LString a = (LString) value;
        LByteArray bytes = new LByteArray(Arrays.copyOf(a.data, a.size), a.size);
        dec(value);
        return bytes;
    }

    public static int lean_string_validate_utf8(Object value) {
        LByteArray a = (LByteArray) value;
        for (int i = 0; i < a.size;) {
            int n = validWidth(a.data, i, a.size);
            if (n == 0) {
                return 0;
            }
            i += n;
        }
        return 1;
    }

    public static Object lean_string_from_utf8_unchecked(Object value) {
        LByteArray a = (LByteArray) value;
        byte[] data = a.rc == 1 ? a.data : Arrays.copyOf(a.data, a.size);
        int count = 0;
        for (int i = 0; i < a.size; i++) {
            if (!continuation(data[i])) {
                count++;
            }
        }
        dec(a);
        return new LString(data, a.size, count);
    }

    private static int compareRanges(Object left, Object right, Object leftOffset, Object rightOffset,
                                     Object length) {
        int x = capacity(leftOffset);
        int y = capacity(rightOffset);
        int n = capacity(length);
        return Arrays.compareUnsigned(((LString) left).data, x, x + n, ((LString) right).data, y, y + n);
    }

    public static int lean_string_memcmp_lt(Object left, Object right, Object leftOffset, Object rightOffset,
                                            Object length) {
        return bool(compareRanges(left, right, leftOffset, rightOffset, length) < 0);
    }

    public static int lean_string_memcmp_compare(Object left, Object right, Object leftOffset,
                                                 Object rightOffset, Object length) {
        return Integer.signum(compareRanges(left, right, leftOffset, rightOffset, length)) + 1;
    }

    public static int lean_string_memcmp(Object left, Object right, Object leftOffset, Object rightOffset,
                                         Object length) {
        if (ZERO.equals(length)) {
            return 1;
        }
        LString a = (LString) left;
        LString b = (LString) right;
        int x = capacity(leftOffset);
        int y = capacity(rightOffset);
        int n = capacity(length);
        if (n > a.size - x || n > b.size - y) {
            throw new InternalPanic("String comparison exceeds the available byte range");
        }
        return bool(Arrays.equals(a.data, x, x + n, b.data, y, y + n));
    }

    public static long lean_string_hash(Object value) {
        LString a = (LString) value;
        return hashBytes(a.data, a.size);
    }

    public static int lean_name_eq(Object a, Object b) {
        while (a != b) {
            if (!(a instanceof Ctor x) || !(b instanceof Ctor y)) {
                return bool(a.equals(b));
            }
            if (x.tag != y.tag) {
                return 0;
            }
            int same = x.tag == 1 ? lean_string_dec_eq(x.objs[1], y.objs[1])
                    : lean_nat_dec_eq(x.objs[1], y.objs[1]);
            if (same == 0) {
                return 0;
            }
            a = x.objs[0];
            b = y.objs[0];
        }
        return 1;
    }
}
