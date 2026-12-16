package io.github.conao3.leanfran.cli;

import io.github.conao3.leanfran.Except;
import io.github.conao3.leanfran.LeanUnit;
import io.github.conao3.leanfran.Pair;
import java.lang.reflect.ParameterizedType;
import java.lang.reflect.Type;
import java.math.BigInteger;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Optional;
import java.util.Random;

/** Deterministic boundary cases followed by bounded random trees. Every shrink reduces size or magnitude. */
final class Inputs {
    private Inputs() {}

    private static Class<?> boxed(Class<?> type) {
        if (type == byte.class) return Byte.class;
        if (type == short.class) return Short.class;
        if (type == int.class) return Integer.class;
        if (type == long.class) return Long.class;
        if (type == float.class) return Float.class;
        if (type == double.class) return Double.class;
        if (type == boolean.class) return Boolean.class;
        return type;
    }

    static boolean compatible(Type t, Object value) {
        if (t instanceof Class<?> c) return boxed(c).isInstance(value);
        if (!(t instanceof ParameterizedType p) || !((Class<?>) p.getRawType()).isInstance(value)) return false;
        Type[] args = p.getActualTypeArguments();
        return switch (value) {
            case List<?> xs -> xs.stream().allMatch(v -> compatible(args[0], v));
            case Optional<?> x -> x.isEmpty() || compatible(args[0], x.get());
            case Pair<?, ?> x -> compatible(args[0], x.fst()) && compatible(args[1], x.snd());
            case Except.Ok<?, ?> x -> compatible(args[1], x.value());
            case Except.Err<?, ?> x -> compatible(args[0], x.error());
            default -> false;
        };
    }

    private static Object number(Class<?> type, BigInteger x) {
        if (type == Byte.class) return x.byteValue();
        if (type == Short.class) return x.shortValue();
        if (type == Integer.class) return x.intValue();
        if (type == Long.class) return x.longValue();
        if (type == BigInteger.class) return x;
        throw new IllegalArgumentException("no generator for " + type);
    }

    static Object sample(Type type, Random r, long index, boolean nat, int depth) throws ReflectiveOperationException {
        if (depth > 10) throw new IllegalArgumentException("recursive value exceeds generator depth");
        if (type instanceof ParameterizedType p) {
            var args = p.getActualTypeArguments();
            if (p.getRawType() == List.class) {
                var xs = new ArrayList<>();
                int n = index == 0 || depth > 6 ? 0 : index == 1 ? 1 : r.nextInt(5);
                for (int i = 0; i < n; i++) xs.add(sample(args[0], r, index + i, false, depth + 1));
                return List.copyOf(xs);
            }
            if (p.getRawType() == Optional.class) {
                return index == 0 || depth > 6 || index > 1 && r.nextBoolean() ? Optional.empty()
                        : Optional.of(sample(args[0], r, index, false, depth + 1));
            }
            if (p.getRawType() == Pair.class) {
                return new Pair<>(sample(args[0], r, index, false, depth + 1), sample(args[1], r, index + 1, false, depth + 1));
            }
            if (p.getRawType() == Except.class) {
                return index % 2 == 0 ? new Except.Err<>(sample(args[0], r, index, false, depth + 1))
                        : new Except.Ok<>(sample(args[1], r, index, false, depth + 1));
            }
            throw new IllegalArgumentException("no generator for " + type);
        }
        var c = boxed((Class<?>) type);
        if (c == Boolean.class) return index < 2 ? index == 1 : r.nextBoolean();
        if (c == LeanUnit.class) return LeanUnit.INSTANCE;
        if (c == String.class) {
            String[] cases = {"", "a", "\n", "😀", "a😀b", "λ"};
            if (index < cases.length) return cases[(int) index];
            var s = new StringBuilder();
            for (int n = r.nextInt(12); n > 0; n--) s.append(cases[r.nextInt(cases.length)]);
            return s.toString();
        }
        if (c == Float.class || c == Double.class) {
            double[] cases = {0, 1, -1, -0.0, Double.NaN, Double.POSITIVE_INFINITY, Double.NEGATIVE_INFINITY};
            if (c == Float.class) return index < cases.length ? (float) cases[(int) index] : Float.intBitsToFloat(r.nextInt());
            return index < cases.length ? cases[(int) index] : Double.longBitsToDouble(r.nextLong());
        }
        if (c.isEnum()) {
            Object[] choices = c.getEnumConstants();
            return choices[(int) (index % choices.length)];
        }
        if (c.isSealed()) {
            var variants = c.getPermittedSubclasses();
            return sample(variants[(int) (index % variants.length)], r, index, false, depth + 1);
        }
        if (c.isRecord()) {
            var fields = c.getRecordComponents();
            var constructor = c.getDeclaredConstructor(Arrays.stream(fields).map(f -> f.getType()).toArray(Class<?>[]::new));
            Object[] values = new Object[fields.length];
            for (int attempt = 0; attempt < 100; attempt++) {
                for (int i = 0; i < fields.length; i++) {
                    values[i] = sample(fields[i].getGenericType(), r, index + attempt + i, false, depth + 1);
                }
                try {
                    return constructor.newInstance(values);
                } catch (java.lang.reflect.InvocationTargetException e) {
                    if (attempt == 99) throw e;
                }
            }
        }
        int bits = c == Byte.class ? 8 : c == Short.class ? 16 : c == Integer.class ? 32 : c == Long.class ? 64 : 128;
        BigInteger limit = BigInteger.ONE.shiftLeft(bits - 1);
        BigInteger[] cases = {BigInteger.ZERO, BigInteger.ONE, BigInteger.ONE.negate(), limit.negate(),
                limit.subtract(BigInteger.ONE), limit.subtract(BigInteger.TWO)};
        BigInteger x = index < cases.length ? cases[(int) index]
                : r.nextBoolean() ? BigInteger.valueOf(r.nextInt(513) - 256) : new BigInteger(bits, r).subtract(limit);
        return number(c, nat ? x.abs().min(limit.subtract(BigInteger.ONE)) : x);
    }

    static List<Object> shrink(Object value) throws ReflectiveOperationException {
        var values = new ArrayList<Object>();
        if (value instanceof Float f) {
            if (!f.equals(0f)) values.add(0f);
        } else if (value instanceof Double d) {
            if (!d.equals(0d)) values.add(0d);
        } else if (value instanceof Number n) {
            BigInteger x = n instanceof BigInteger b ? b : BigInteger.valueOf(n.longValue());
            if (x.signum() != 0) {
                values.add(number(value.getClass(), BigInteger.ZERO));
                for (int i = x.abs().bitLength() - 1; i >= 0; i--) {
                    BigInteger delta = BigInteger.valueOf(x.signum()).shiftLeft(i);
                    values.add(number(value.getClass(), x.subtract(delta)));
                }
            }
        } else if (Boolean.TRUE.equals(value)) values.add(false);
        else if (value instanceof String s && !s.isEmpty()) {
            values.add("");
            for (int i = 0; i < s.length(); ) {
                int end = s.offsetByCodePoints(i, 1);
                values.add(s.substring(0, i) + s.substring(end));
                i = end;
            }
        } else if (value instanceof List<?> xs && !xs.isEmpty()) {
            values.add(List.of());
            for (int i = 0; i < xs.size(); i++) {
                var copy = new ArrayList<Object>(xs);
                copy.remove(i);
                values.add(List.copyOf(copy));
                for (var v : shrink(xs.get(i))) {
                    var replaced = new ArrayList<Object>(xs);
                    replaced.set(i, v);
                    values.add(List.copyOf(replaced));
                }
            }
        } else if (value instanceof Optional<?> x && x.isPresent()) {
            values.add(Optional.empty());
            for (var v : shrink(x.get())) values.add(Optional.of(v));
        } else if (value.getClass().isRecord()) {
            var fields = value.getClass().getRecordComponents();
            var ctor = value.getClass().getDeclaredConstructor(Arrays.stream(fields).map(f -> f.getType()).toArray(Class<?>[]::new));
            Object[] args = new Object[fields.length];
            for (int i = 0; i < fields.length; i++) args[i] = fields[i].getAccessor().invoke(value);
            for (int i = 0; i < fields.length; i++) {
                Object old = args[i];
                for (var smaller : shrink(old)) {
                    args[i] = smaller;
                    try {
                        values.add(ctor.newInstance(args));
                    } catch (java.lang.reflect.InvocationTargetException invalid) {
                        // The smaller value does not satisfy the generated invariant.
                    }
                }
                args[i] = old;
            }
        }
        return values;
    }
}
