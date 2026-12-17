package io.github.conao3.leanfran.rt;

import io.github.conao3.leanfran.*;
import java.math.BigInteger;
import java.util.*;
import java.util.function.Function;
import java.util.function.Supplier;

/** Typed reads from a parsed JSON tree with the location of each boundary check. */
public record JsonInput(Object value, String path) {
    public static JsonInput parse(String text) { return new JsonInput(Json.parse(text, Integer.MAX_VALUE), "$"); }

    public ValidationException error(String reason) { return new ValidationException(path, reason); }

    public String text() {
        if (value instanceof String s) return s;
        throw error("expected string");
    }

    public boolean bool() {
        if (value instanceof Boolean b) return b;
        throw error("expected boolean");
    }

    public LeanUnit unit() {
        if (value == null) return LeanUnit.INSTANCE;
        throw error("expected null");
    }

    public LeanBytes bytes() {
        String encoded = text();
        try {
            var bytes = LeanBytes.copyOf(Base64.getDecoder().decode(encoded));
            if (bytes.toString().equals(encoded)) return bytes;
        } catch (IllegalArgumentException ignored) {
            // Noncanonical padding and invalid alphabet characters share one diagnostic.
        }
        throw error("expected canonical Base64");
    }

    public BigInteger integer() {
        if (value instanceof Json.Numeric n) {
            try {
                return new BigInteger(n.token());
            } catch (NumberFormatException ignored) {
                throw error("expected integer");
            }
        }
        throw error("expected integer");
    }

    public long signed(int bits) {
        var n = integer();
        if (n.bitLength() >= bits) throw error("integer out of range");
        return n.longValue();
    }

    private String floating() {
        if (value instanceof Json.Numeric n) return n.token();
        if (value instanceof String s && (s.equals("NaN") || s.equals("Infinity") || s.equals("-Infinity"))) return s;
        throw error("expected floating point value");
    }

    public double float64() {
        double d = Double.parseDouble(floating());
        if (value instanceof Json.Numeric && !Double.isFinite(d)) throw error("Float out of range");
        return d;
    }

    public float float32() {
        float f = Float.parseFloat(floating());
        if (value instanceof Json.Numeric && !Float.isFinite(f)) throw error("Float32 out of range");
        return f;
    }

    private Map<?, ?> object() {
        if (value instanceof Map<?, ?> m) return m;
        throw error("expected object");
    }

    public JsonInput field(String name) {
        var map = object();
        String child = path + "." + name;
        if (!map.containsKey(name)) throw new ValidationException(child, "missing field");
        return new JsonInput(map.get(name), child);
    }

    public void fields(String... names) {
        var allowed = Set.of(names);
        for (Object key : object().keySet())
            if (!allowed.contains(key)) throw new ValidationException(path + "." + key, "unknown field");
        for (String name : names) field(name);
    }

    public <T> T construct(String type, Supplier<T> constructor) {
        try {
            return constructor.get();
        } catch (ValidationException e) {
            if (!e.path().startsWith(type + ".")) throw e;
            throw new ValidationException(path + e.path().substring(type.length()), e.getMessage());
        }
    }

    public <T> List<T> list(Function<JsonInput, T> read) {
        if (!(value instanceof List<?> items)) throw error("expected array");
        var result = new ArrayList<T>(items.size());
        for (Object item : items) result.add(read.apply(new JsonInput(item, path + "[" + result.size() + "]")));
        return List.copyOf(result);
    }

    public <T> Optional<T> option(Function<JsonInput, T> read) {
        if (object().isEmpty()) return Optional.empty();
        fields("value");
        return Optional.of(read.apply(field("value")));
    }

    public <A, B> Pair<A, B> pair(Function<JsonInput, A> fst, Function<JsonInput, B> snd) {
        fields("fst", "snd");
        return new Pair<>(fst.apply(field("fst")), snd.apply(field("snd")));
    }

    public <E, A> Except<E, A> except(Function<JsonInput, E> err, Function<JsonInput, A> ok) {
        if (object().containsKey("error")) {
            fields("error");
            return new Except.Err<>(err.apply(field("error")));
        }
        fields("value");
        return new Except.Ok<>(ok.apply(field("value")));
    }
}
