package io.github.conao3.leanfran.rt;

import io.github.conao3.leanfran.LeanBytes;
import java.util.Arrays;

abstract class RtArrays extends RtFloats {
    private static final int MAX_CAPACITY = Integer.MAX_VALUE - 8;

    static int capacity(Object n) {
        if (n instanceof Long size && size >= 0 && size <= MAX_CAPACITY) {
            return size.intValue();
        }
        throw new InternalPanic("Array capacity exceeds JVM limits");
    }

    static int grow(int current, int minimum) {
        if (minimum < 0 || minimum > MAX_CAPACITY) {
            throw new InternalPanic("Array capacity exceeds JVM limits");
        }
        return (int) Math.max(minimum, Math.min(MAX_CAPACITY, 2L * current + 1));
    }

    static int bounded(Object value, int max) {
        return value instanceof Long n && n < max ? Math.max(0, n.intValue()) : max;
    }

    static boolean inBounds(Object offset, int length) {
        return offset instanceof Long n && n >= 0 && n < length;
    }

    public static LArray array(Object... fields) {
        return new LArray(fields.clone(), fields.length);
    }

    public static int arraySize(Object array) { return ((LArray) array).size; }
    public static Object arrayGet(Object array, int i) { return ((LArray) array).data[i]; }

    public static Object lean_mk_empty_array() { return new LArray(new Object[0], 0); }

    public static Object lean_mk_empty_array_with_capacity(Object n) {
        return new LArray(new Object[capacity(n)], 0);
    }

    public static Object lean_mk_array(Object n, Object value) {
        int size = capacity(n);
        Object[] fields = new Object[size];
        Arrays.fill(fields, value);
        if (size > 0) {
            inc(value, size - 1);
        } else {
            dec(value);
        }
        return new LArray(fields, size);
    }

    public static Object lean_array_mk(Object list) {
        LArray array = new LArray(new Object[0], 0);
        for (Object cell = list; cell instanceof Ctor; cell = getObj(cell, 1)) {
            lean_array_push(array, own(getObj(cell, 0)));
        }
        dec(list);
        return array;
    }

    public static Object lean_array_to_list(Object array) {
        LArray a = (LArray) array;
        Object result = ZERO;
        for (int i = a.size - 1; i >= 0; i--) {
            result = construct(1, own(a.data[i]), result);
        }
        dec(a);
        return result;
    }

    public static long lean_array_size(Object array) { return arraySize(array); }
    public static Object lean_array_get_size(Object array) { return box(arraySize(array)); }
    public static Object lean_array_sz(Object array) {
        Object size = lean_array_get_size(array);
        dec(array);
        return size;
    }

    public static Object lean_array_uget_borrowed(Object a, long i) { return arrayGet(a, Math.toIntExact(i)); }
    public static Object lean_array_uget(Object a, long i) { return own(lean_array_uget_borrowed(a, i)); }
    public static Object lean_array_fget_borrowed(Object a, Object i) {
        return lean_array_uget_borrowed(a, unbox(i));
    }
    public static Object lean_array_fget(Object a, Object i) { return lean_array_uget(a, unbox(i)); }
    public static Object lean_array_get_panic(Object fallback) {
        throw new InternalPanic("Array index out of bounds");
    }
    public static Object lean_array_get(Object fallback, Object a, Object i) {
        return inBounds(i, arraySize(a)) ? lean_array_fget(a, i) : lean_array_get_panic(fallback);
    }
    public static Object lean_array_get_borrowed(Object fallback, Object a, Object i) {
        return inBounds(i, arraySize(a)) ? lean_array_fget_borrowed(a, i) : lean_array_get_panic(fallback);
    }

    public static Object lean_copy_array(Object array) {
        LArray a = (LArray) array;
        Object[] fields = Arrays.copyOf(a.data, a.size);
        for (Object value : fields) {
            inc(value);
        }
        return new LArray(fields, a.size);
    }

    public static LArray lean_ensure_exclusive_array(Object array) {
        LArray a = (LArray) array;
        if (a.rc == 1) {
            return a;
        }
        LArray copy = (LArray) lean_copy_array(a);
        dec(a);
        return copy;
    }

    public static Object lean_array_push(Object array, Object x) {
        LArray a = lean_ensure_exclusive_array(array);
        if (a.size == a.data.length) {
            a.data = Arrays.copyOf(a.data, grow(a.data.length, a.size + 1));
        }
        a.data[a.size++] = x;
        return a;
    }

    public static Object lean_array_uset(Object array, long i, Object x) {
        LArray a = lean_ensure_exclusive_array(array);
        int index = Math.toIntExact(i);
        dec(a.data[index]);
        a.data[index] = x;
        return a;
    }

    public static Object lean_array_fset(Object a, Object i, Object x) {
        return lean_array_uset(a, unbox(i), x);
    }

    public static Object lean_array_set_panic(Object a, Object x) {
        throw new InternalPanic("Array index out of bounds");
    }
    public static Object lean_array_set(Object a, Object i, Object x) {
        return inBounds(i, arraySize(a)) ? lean_array_fset(a, i, x) : lean_array_set_panic(a, x);
    }

    public static Object lean_array_pop(Object array) {
        if (arraySize(array) == 0) {
            return array;
        }
        LArray a = lean_ensure_exclusive_array(array);
        dec(a.data[--a.size]);
        a.data[a.size] = null;
        return a;
    }

    public static Object lean_array_uswap(Object array, long i, long j) {
        if (i == j) {
            return array;
        }
        LArray a = lean_ensure_exclusive_array(array);
        int left = Math.toIntExact(i);
        int right = Math.toIntExact(j);
        Object x = a.data[left];
        a.data[left] = a.data[right];
        a.data[right] = x;
        return a;
    }
    public static Object lean_array_fswap(Object a, Object i, Object j) {
        return lean_array_uswap(a, unbox(i), unbox(j));
    }
    public static Object lean_array_swap(Object a, Object i, Object j) {
        int size = arraySize(a);
        return inBounds(i, size) && inBounds(j, size) ? lean_array_fswap(a, i, j) : a;
    }
    public static Object lean_array_extract(Object array, Object start, Object stop) {
        LArray a = (LArray) array;
        int from = bounded(start, a.size);
        int to = Math.max(from, bounded(stop, a.size));
        Object[] fields = Arrays.copyOfRange(a.data, from, to);
        for (Object field : fields) {
            inc(field);
        }
        return new LArray(fields, fields.length);
    }

    public static Object lean_array_propagate_mark(Object src, Object dst) { return dst; }

    public static long lean_sarray_size(Object array) {
        return array instanceof LByteArray bytes ? bytes.size : ((LFloatArray) array).size;
    }

    public static int lean_sarray_dec_eq(Object left, Object right) {
        if (left == right) {
            return 1;
        }
        if (left instanceof LByteArray a && right instanceof LByteArray b) {
            return bool(Arrays.equals(a.data, 0, a.size, b.data, 0, b.size));
        }
        if (!(left instanceof LFloatArray a) || !(right instanceof LFloatArray b) || a.size != b.size) {
            return 0;
        }
        for (int i = 0; i < a.size; i++) {
            if (Double.doubleToRawLongBits(a.data[i]) != Double.doubleToRawLongBits(b.data[i])) {
                return 0;
            }
        }
        return 1;
    }

    public static Object bytes(LeanBytes value) {
        byte[] data = value.toByteArray();
        return new LByteArray(data, data.length);
    }

    public static LeanBytes asBytes(Object value) {
        LByteArray a = (LByteArray) value;
        return LeanBytes.copyOf(a.data, a.size);
    }

    public static Object lean_mk_empty_byte_array(Object n) {
        return new LByteArray(new byte[capacity(n)], 0);
    }

    public static Object lean_byte_array_mk(Object array) {
        LArray a = (LArray) array;
        byte[] bytes = new byte[a.size];
        for (int i = 0; i < a.size; i++) {
            bytes[i] = (byte) unbox(a.data[i]);
        }
        dec(a);
        return new LByteArray(bytes, bytes.length);
    }

    public static Object lean_byte_array_data(Object array) {
        LByteArray a = (LByteArray) array;
        Object[] objects = new Object[a.size];
        for (int i = 0; i < a.size; i++) {
            objects[i] = box(Byte.toUnsignedInt(a.data[i]));
        }
        dec(a);
        return new LArray(objects, objects.length);
    }

    public static Object lean_byte_array_size(Object a) { return box(((LByteArray) a).size); }
    private static int compareBytes(Object left, Object right) {
        LByteArray a = (LByteArray) left;
        LByteArray b = (LByteArray) right;
        return Arrays.compareUnsigned(a.data, 0, a.size, b.data, 0, b.size);
    }
    public static int lean_byte_array_dec_lt(Object a, Object b) { return bool(compareBytes(a, b) < 0); }
    public static int lean_byte_array_compare(Object a, Object b) { return Integer.signum(compareBytes(a, b)) + 1; }
    public static int lean_byte_array_uget(Object a, long i) {
        return Byte.toUnsignedInt(((LByteArray) a).data[Math.toIntExact(i)]);
    }
    public static int lean_byte_array_fget(Object a, Object i) { return lean_byte_array_uget(a, unbox(i)); }
    public static int lean_byte_array_get(Object a, Object i) {
        return inBounds(i, ((LByteArray) a).size) ? lean_byte_array_fget(a, i) : 0;
    }

    private static LByteArray exclusiveBytes(Object value) {
        LByteArray a = (LByteArray) value;
        if (a.rc == 1) {
            return a;
        }
        LByteArray copy = new LByteArray(Arrays.copyOf(a.data, a.size), a.size);
        dec(a);
        return copy;
    }

    public static Object lean_byte_array_push(Object array, int b) {
        LByteArray a = exclusiveBytes(array);
        if (a.size == a.data.length) {
            a.data = Arrays.copyOf(a.data, grow(a.data.length, a.size + 1));
        }
        a.data[a.size++] = (byte) b;
        return a;
    }
    public static Object lean_byte_array_uset(Object array, long i, int b) {
        LByteArray a = exclusiveBytes(array);
        a.data[Math.toIntExact(i)] = (byte) b;
        return a;
    }
    public static Object lean_byte_array_fset(Object a, Object i, int b) {
        return lean_byte_array_uset(a, unbox(i), b);
    }
    public static Object lean_byte_array_set(Object a, Object i, int b) {
        return inBounds(i, ((LByteArray) a).size) ? lean_byte_array_fset(a, i, b) : a;
    }

    public static long lean_byte_array_hash(Object a) {
        LByteArray bytes = (LByteArray) a;
        return hashBytes(bytes.data, bytes.size);
    }

    public static Object lean_byte_array_copy_slice(Object src, Object srcOff, Object dst, Object dstOff,
                                                     Object length, int exact) {
        LByteArray source = (LByteArray) src;
        int from = bounded(srcOff, source.size);
        int count = bounded(length, source.size - from);
        if (count == 0) {
            return dst;
        }
        byte[] data = source.data;
        LByteArray dest = exclusiveBytes(dst);
        int to = bounded(dstOff, dest.size);
        int needed = Math.addExact(to, count);
        if (needed > dest.data.length) {
            dest.data = Arrays.copyOf(dest.data, exact == 0 ? grow(dest.data.length, needed) : needed);
        }
        System.arraycopy(data, from, dest.data, to, count);
        dest.size = Math.max(dest.size, needed);
        return dest;
    }

    static long hashBytes(byte[] data, int length) {
        long multiplier = 0xc6a4a7935bd1e995L;
        long hash = 11 ^ length * multiplier;
        int i = 0;
        while (length - i >= 8) {
            long word = 0;
            for (int j = 0; j < 8; j++, i++) {
                word |= (long) Byte.toUnsignedInt(data[i]) << (8 * j);
            }
            word *= multiplier;
            hash = (hash ^ (word ^ (word >>> 47)) * multiplier) * multiplier;
        }
        if (i < length) {
            long tail = 0;
            for (int shift = 0; i < length; i++, shift += 8) {
                tail |= (long) Byte.toUnsignedInt(data[i]) << shift;
            }
            hash = (hash ^ tail) * multiplier;
        }
        hash = (hash ^ (hash >>> 47)) * multiplier;
        return hash ^ (hash >>> 47);
    }

    public static Object lean_mk_empty_float_array(Object n) {
        return new LFloatArray(new double[capacity(n)], 0);
    }

    public static Object lean_float_array_mk(Object array) {
        LArray a = (LArray) array;
        double[] data = new double[a.size];
        for (int i = 0; i < a.size; i++) {
            data[i] = unboxFloat(a.data[i]);
        }
        dec(a);
        return new LFloatArray(data, data.length);
    }

    public static Object lean_float_array_data(Object array) {
        LFloatArray a = (LFloatArray) array;
        Object[] objects = new Object[a.size];
        for (int i = 0; i < a.size; i++) {
            objects[i] = boxFloat(a.data[i]);
        }
        dec(a);
        return new LArray(objects, objects.length);
    }

    public static Object lean_float_array_size(Object a) { return box(((LFloatArray) a).size); }
    public static double lean_float_array_uget(Object a, long i) {
        return ((LFloatArray) a).data[Math.toIntExact(i)];
    }
    public static double lean_float_array_fget(Object a, Object i) { return lean_float_array_uget(a, unbox(i)); }
    public static double lean_float_array_get(Object a, Object i) {
        return inBounds(i, ((LFloatArray) a).size) ? lean_float_array_fget(a, i) : 0.0;
    }

    private static LFloatArray exclusiveFloats(Object value) {
        LFloatArray a = (LFloatArray) value;
        if (a.rc == 1) {
            return a;
        }
        LFloatArray copy = new LFloatArray(Arrays.copyOf(a.data, a.size), a.size);
        dec(a);
        return copy;
    }

    public static Object lean_float_array_push(Object array, double value) {
        LFloatArray a = exclusiveFloats(array);
        if (a.size == a.data.length) {
            a.data = Arrays.copyOf(a.data, grow(a.data.length, a.size + 1));
        }
        a.data[a.size++] = value;
        return a;
    }
    public static Object lean_float_array_uset(Object array, long i, double value) {
        LFloatArray a = exclusiveFloats(array);
        a.data[Math.toIntExact(i)] = value;
        return a;
    }
    public static Object lean_float_array_fset(Object a, Object i, double value) {
        return lean_float_array_uset(a, unbox(i), value);
    }
    public static Object lean_float_array_set(Object a, Object i, double value) {
        return inBounds(i, ((LFloatArray) a).size) ? lean_float_array_fset(a, i, value) : a;
    }
}
