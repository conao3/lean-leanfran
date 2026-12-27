package io.github.conao3.leanfran.rt;

import java.math.BigInteger;
import java.util.ArrayDeque;
import java.util.Arrays;
import java.util.Objects;

abstract class RtCore {
    static final Long ZERO = 0L;
    static final Long ONE = 1L;

    static int bool(boolean value) {
        return value ? 1 : 0;
    }

    public static Object box(long value) {
        return value;
    }

    public static long unbox(Object value) {
        return ((Long) value).longValue();
    }

    public static Object boxFloat(double value) {
        return box(Double.doubleToRawLongBits(value));
    }

    public static double unboxFloat(Object value) {
        return Double.longBitsToDouble(unbox(value));
    }

    public static Object boxFloat32(float value) {
        return box(Integer.toUnsignedLong(Float.floatToRawIntBits(value)));
    }

    public static float unboxFloat32(Object value) {
        return Float.intBitsToFloat((int) unbox(value));
    }

    public static int tag(Object value) {
        return switch (value) {
            case Long n -> n.intValue();
            case Ctor c -> c.tag;
            case Closure ignored -> 245;
            case LArray ignored -> 246;
            case LByteArray ignored -> 248;
            case LFloatArray ignored -> 248;
            case LString ignored -> 249;
            case BigInteger ignored -> 250;
            case Thunk ignored -> 251;
            default -> throw new InternalPanic("Unknown runtime object");
        };
    }

    public static void inc(Object value) {
        inc(value, 1);
    }

    public static void inc(Object value, int count) {
        if (value instanceof RC object && object.rc != 0) {
            object.rc = Math.addExact(object.rc, count);
        }
    }

    static Object own(Object value) {
        inc(value);
        return value;
    }

    public static void dec(Object value) {
        dec(value, 1);
    }

    public static void dec(Object value, int count) {
        if (!(value instanceof RC root) || root.rc == 0 || (root.rc -= count) != 0) {
            return;
        }
        // Walk linear chains without allocating a worklist. Queue only branches.
        ArrayDeque<RC> pending = null;
        RC next = root;
        while (next != null) {
            RC current = next;
            current.release();
            next = null;
            for (int i = 0, n = current.childCount(); i < n; i++) {
                if (current.child(i) instanceof RC child && child.rc != 0 && --child.rc == 0) {
                    if (next == null) {
                        next = child;
                    } else {
                        if (pending == null) {
                            pending = new ArrayDeque<>();
                        }
                        pending.push(child);
                    }
                }
            }
            if (next == null && pending != null) {
                next = pending.poll();
            }
        }
    }

    public static Object persistent(Object value) {
        if (!(value instanceof RC root) || root.rc == 0) {
            return value;
        }
        ArrayDeque<RC> pending = new ArrayDeque<>();
        pending.push(root);
        while (!pending.isEmpty()) {
            RC object = pending.pop();
            if (object.rc == 0) {
                continue;
            }
            object.rc = 0;
            for (int i = 0, n = object.childCount(); i < n; i++) {
                if (object.child(i) instanceof RC child && child.rc != 0) {
                    pending.push(child);
                }
            }
        }
        return value;
    }

    public static int isShared(Object value) {
        // IR isShared means non-exclusive, including persistent values.
        return 1 - isExclusive(value);
    }

    public static int isExclusive(Object value) {
        return bool(value instanceof RC object && object.rc == 1);
    }

    public static Ctor ctor(int tag, int objCount, int scalarBytes) {
        return new Ctor(tag, objCount, scalarBytes);
    }

    static Ctor construct(int tag, Object... fields) {
        Ctor c = ctor(tag, fields.length, 0);
        System.arraycopy(fields, 0, c.objs, 0, fields.length);
        return c;
    }

    public static Object getObj(Object object, int index) {
        return ((Ctor) object).objs[index];
    }

    public static void setObj(Object object, int index, Object value) {
        ((Ctor) object).objs[index] = value;
    }

    public static void setTag(Object object, int tag) {
        ((Ctor) object).tag = tag;
    }

    public static Object reset(Object object, int count) {
        if (object instanceof Ctor c && c.rc == 1) {
            for (int i = 0; i < count; i++) {
                lean_ctor_release(c, i);
            }
            return c;
        }
        dec(object);
        return ZERO;
    }

    public static Ctor reuse(Object object, int tag, int objCount, int scalarBytes) {
        return reuse(object, tag, objCount, scalarBytes, true);
    }

    public static Ctor reuse(Object object, int tag, int objCount, int scalarBytes, boolean updateTag) {
        if (!(object instanceof Ctor c)) {
            return ctor(tag, objCount, scalarBytes);
        }
        if (c.objs.length != objCount || c.scalars.length < scalarBytes) {
            // Reuse can shrink the layout. Transfer the still-live fields.
            Ctor resized = ctor(updateTag ? tag : c.tag, objCount, scalarBytes);
            int moved = Math.min(objCount, c.objs.length);
            System.arraycopy(c.objs, 0, resized.objs, 0, moved);
            Arrays.fill(c.objs, 0, moved, null);
            System.arraycopy(c.scalars, 0, resized.scalars, 0, Math.min(c.scalars.length, scalarBytes));
            dec(c);
            return resized;
        }
        if (updateTag) {
            c.tag = tag;
        }
        return c;
    }

    private static long readBits(Object object, int offset, int width) {
        byte[] scalars = ((Ctor) object).scalars;
        long result = 0;
        for (int i = 0; i < width; i++) {
            result |= (long) Byte.toUnsignedInt(scalars[offset + i]) << (8 * i);
        }
        return result;
    }

    private static void writeBits(Object object, int offset, int width, long bits) {
        byte[] scalars = ((Ctor) object).scalars;
        for (int i = 0; i < width; i++) {
            scalars[offset + i] = (byte) (bits >>> (8 * i));
        }
    }

    public static int scalarOffset(Object object, int offset) {
        return offset - ((Ctor) object).objs.length * Long.BYTES;
    }

    public static int getScalar8(Object x, int i) { return (int) readBits(x, i, 1); }
    public static int getScalar16(Object x, int i) { return (int) readBits(x, i, 2); }
    public static int getScalar32(Object x, int i) { return (int) readBits(x, i, 4); }
    public static long getScalar64(Object x, int i) { return readBits(x, i, 8); }
    public static double getFloat(Object x, int i) { return Double.longBitsToDouble(getScalar64(x, i)); }
    public static float getFloat32(Object x, int i) { return Float.intBitsToFloat(getScalar32(x, i)); }
    public static void setScalar8(Object x, int i, int n) { writeBits(x, i, 1, n); }
    public static void setScalar16(Object x, int i, int n) { writeBits(x, i, 2, n); }
    public static void setScalar32(Object x, int i, int n) { writeBits(x, i, 4, n); }
    public static void setScalar64(Object x, int i, long n) { writeBits(x, i, 8, n); }
    public static void setFloat(Object x, int i, double n) {
        setScalar64(x, i, Double.doubleToRawLongBits(n));
    }
    public static void setFloat32(Object x, int i, float n) {
        setScalar32(x, i, Float.floatToRawIntBits(n));
    }

    public static Closure closure(Fn fn, int arity, Object... fixed) {
        return new Closure(Objects.requireNonNull(fn), arity, fixed.clone());
    }

    public static TailCall tail(Fn fn, Object... args) {
        return new TailCall(fn, null, args);
    }

    public static TailCall tailApply(Object fn, Object... args) {
        return new TailCall(null, fn, args);
    }

    public static Object apply(Object fn, Object... args) {
        return trampoline(tailApply(fn, args));
    }

    public static Object trampoline(Object result) {
        ArrayDeque<Object[]> pending = null;
        while (true) {
            if (!(result instanceof TailCall call)) {
                if (pending == null || pending.isEmpty()) {
                    return result;
                }
                result = tailApply(result, pending.pop());
            } else if (call.fn != null) {
                result = call.fn.apply(call.args);
            } else {
                Closure c = (Closure) call.closure;
                int missing = c.arity - c.fixed.length;
                int supplied = Math.min(call.args.length, missing);
                if (call.args.length > missing) {
                    if (pending == null) {
                        pending = new ArrayDeque<>();
                    }
                    pending.push(Arrays.copyOfRange(call.args, missing, call.args.length));
                }
                Object[] args = call.args;
                if (c.fixed.length != 0 || supplied != call.args.length) {
                    args = Arrays.copyOf(c.fixed, c.fixed.length + supplied);
                    for (Object fixed : c.fixed) {
                        inc(fixed);
                    }
                    System.arraycopy(call.args, 0, args, c.fixed.length, supplied);
                }
                dec(c);
                result = supplied == missing ? c.fn.apply(args) : new Closure(c.fn, c.arity, args);
            }
        }
    }

    public static Object trampoline(Fn fn, Object... args) {
        return trampoline(tail(fn, args));
    }

    private static final class Thunk extends RC {
        Object value;
        boolean forced;

        Thunk(Object value, boolean forced) {
            this.value = value;
            this.forced = forced;
        }

        @Override
        int childCount() { return 1; }

        @Override
        Object child(int index) { return value; }

        synchronized Object force() {
            if (!forced) {
                value = apply(value, ZERO);
                if (rc == 0) {
                    persistent(value);
                }
                forced = true;
            }
            return value;
        }
    }

    public static Object lean_mk_thunk(Object fn) { return new Thunk(fn, false); }
    public static Object lean_thunk_pure(Object x) { return new Thunk(x, true); }
    public static Object lean_thunk_get(Object x) { return ((Thunk) x).force(); }
    public static Object lean_thunk_get_own(Object x) { return own(lean_thunk_get(x)); }

    public static Object lean_box(long x) { return box(x); }
    public static long lean_unbox(Object x) { return unbox(x); }
    public static Object lean_box_float(double x) { return boxFloat(x); }
    public static double lean_unbox_float(Object x) { return unboxFloat(x); }
    public static Object lean_box_float32(float x) { return boxFloat32(x); }
    public static float lean_unbox_float32(Object x) { return unboxFloat32(x); }
    public static Object lean_inc_ret(Object x) { return own(x); }
    public static int lean_is_scalar(Object x) { return bool(x instanceof Long); }
    public static int lean_is_exclusive(Object x) { return isExclusive(x); }
    public static int lean_is_exclusive_obj(Object x) { return isExclusive(x); }
    public static int lean_is_shared(Object x) { return bool(x instanceof RC object && object.rc > 1); }
    public static long lean_obj_tag(Object x) { return tag(x); }
    public static Object lean_obj_tag_nat(Object x) { return box(tag(x)); }
    public static Object lean_mark_persistent(Object x) { return persistent(x); }
    public static Object lean_runtime_mark_persistent(Object x) { return persistent(x); }
    public static Object lean_runtime_mark_multi_threaded(Object x) { return persistent(x); }
    public static void lean_ctor_release(Object x, int index) {
        Ctor c = (Ctor) x;
        dec(c.objs[index]);
        c.objs[index] = null;
    }
    public static Object lean_void_mk(Object x) {
        dec(x);
        return ZERO;
    }
    public static Object lean_system_platform_nbits(Object unit) { return box(64); }
    public static Object lean_sorry(int synthetic) { throw new InternalPanic("executed 'sorry'"); }
    public static Object lean_panic_fn(Object fallback, Object message) {
        throw new InternalPanic(message.toString());
    }
    public static Object lean_panic_fn_borrowed(Object fallback, Object message) {
        return lean_panic_fn(fallback, message);
    }
    public static void lean_internal_panic_unreachable() {
        throw new InternalPanic("Reached unreachable Lean code");
    }
}
