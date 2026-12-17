package io.github.conao3.leanfran.rt;

import io.github.conao3.leanfran.*;
import java.util.ArrayList;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Optional;
import java.util.StringJoiner;
import java.util.regex.Pattern;

/** JSON for generated values and the compiler protocol. */
public final class Json {
    public interface Value {
        String toJson();
    }

    // Preserve integer syntax, the sign of zero and the original precision.
    record Numeric(String token) {}
    private String path = "$";
    private static final Pattern NUMBER = Pattern.compile("-?(?:0|[1-9][0-9]*)(?:\\.[0-9]+)?(?:[eE][+-]?[0-9]+)?");
    private final String text;
    private final int maxDepth;
    private int at;

    private Json(String text, int maxDepth) {
        this.maxDepth = maxDepth;
        this.text = text;
    }

    public static Object parse(String text) {
        return parse(text, 256);
    }

    static Object parse(String text, int maxDepth) {
        Lean.require(text, "$");
        Json p = new Json(text, maxDepth);
        Object result;
        try {
            result = p.value(0);
        } catch (StackOverflowError e) {
            throw p.error("too many nested values");
        }
        p.space();
        if (p.at != text.length()) throw p.error("unexpected trailing input");
        return result;
    }

    private ValidationException error(String reason) {
        return new ValidationException(path, reason + " at offset " + at);
    }

    private void space() {
        while (at < text.length() && " \t\r\n".indexOf(text.charAt(at)) >= 0) at++;
    }

    private boolean take(String token) {
        if (!text.startsWith(token, at)) return false;
        at += token.length();
        return true;
    }

    private Object value(int depth) {
        String parent = path;
        if (depth > maxDepth) throw error("too many nested values");
        space();
        if (take("{")) {
            var map = new LinkedHashMap<String, Object>();
            space();
            if (take("}")) return map;
            do {
                space();
                String key = string();
                path = parent + "." + key;
                space();
                if (!take(":")) throw error("expected ':'");
                if (map.containsKey(key)) throw error("duplicate key");
                map.put(key, value(depth + 1));
                path = parent;
                space();
            } while (take(","));
            if (!take("}")) throw error("expected '}'");
            return map;
        }
        if (take("[")) {
            var list = new ArrayList<>();
            space();
            if (take("]")) return list;
            do {
                path = parent + "[" + list.size() + "]";
                list.add(value(depth + 1));
                path = parent;
                space();
            } while (take(","));
            if (!take("]")) throw error("expected ']'");
            return list;
        }
        if (take("true")) return true;
        if (take("false")) return false;
        if (take("null")) return null;
        if (text.startsWith("\"", at)) return string();
        var match = NUMBER.matcher(text).region(at, text.length());
        if (!match.lookingAt()) throw error("expected a value");
        at = match.end();
        return new Numeric(match.group());
    }

    private String string() {
        if (!take("\"")) throw error("expected a string");
        var out = new StringBuilder();
        while (at < text.length()) {
            char c = text.charAt(at++);
            if (c == '"') return Lean.string(out.toString(), path);
            if (c < 32) throw error("unexpected control character");
            if (c == '\\') {
                if (at == text.length()) break;
                char escape = text.charAt(at++);
                int index = "\"\\/bfnrt".indexOf(escape);
                if (index >= 0) c = "\"\\/\b\f\n\r\t".charAt(index);
                else if (escape == 'u' && text.length() - at >= 4) {
                    int code = 0;
                    for (int i = 0; i < 4; i++) {
                        char digit = text.charAt(at++);
                        int n = Character.digit(digit, 16);
                        if (digit > 127 || n < 0) throw error("invalid hex digit");
                        code = code * 16 + n;
                    }
                    c = (char) code;
                } else throw error("invalid escape");
            }
            out.append(c);
        }
        throw error("unterminated string");
    }

    public static String variant(String ctor, String fields) {
        return object("ctor", ctor, "fields", (Value) () -> fields);
    }

    public static String object(Object... fields) {
        var items = new StringJoiner(",", "{", "}");
        for (int i = 0; i < fields.length; i += 2)
            items.add(write(fields[i]) + ":" + write(fields[i + 1]));
        return items.toString();
    }

    public static String write(Object value) {
        if (value instanceof Value v) return v.toJson();
        if (value instanceof Numeric n) return n.token();
        if (value instanceof LeanBytes b) return write(b.toString());
        if (value == LeanUnit.INSTANCE) return "null";
        if (value instanceof Float f && !Float.isFinite(f)) return write(f.toString());
        if (value instanceof Double d && !Double.isFinite(d)) return write(d.toString());
        if (value instanceof Optional<?> o) return o.isEmpty() ? "{}" : object("value", o.get());
        if (value instanceof Pair<?, ?> p) return object("fst", p.fst(), "snd", p.snd());
        if (value instanceof Except.Err<?, ?> e) return object("error", e.error());
        if (value instanceof Except.Ok<?, ?> o) return object("value", o.value());
        if (value instanceof Map<?, ?> map) {
            var items = new StringJoiner(",", "{", "}");
            map.keySet().stream().map(String.class::cast).sorted()
                    .forEach(k -> items.add(write(k) + ":" + write(map.get(k))));
            return items.toString();
        }
        if (value instanceof List<?> list) {
            var items = new StringJoiner(",", "[", "]");
            list.forEach(v -> items.add(write(v)));
            return items.toString();
        }
        if (!(value instanceof String s)) return String.valueOf(value);
        var out = new StringBuilder("\"");
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c == '"' || c == '\\') out.append('\\').append(c);
            else if (c < 32) out.append(String.format("\\u%04x", (int) c));
            else out.append(c);
        }
        return out.append('"').toString();
    }
}
