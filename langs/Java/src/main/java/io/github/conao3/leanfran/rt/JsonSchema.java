package io.github.conao3.leanfran.rt;

import java.math.BigInteger;
import java.util.*;
import java.util.function.Function;

/** Per-document state shared by generated types, including types in other packages. */
public final class JsonSchema {
    private final boolean openApi;
    private final String definitionsKey;
    private final Set<String> active = new HashSet<>();
    private final Map<String, Object> definitions = new HashMap<>();

    private JsonSchema(String target) {
        openApi = "openapi-3.0".equals(target);
        boolean latest = "draft-2020-12".equals(target);
        if (!latest && !openApi && !"draft-07".equals(target)) {
            throw new IllegalArgumentException("Unsupported JSON Schema target: " + target);
        }
        definitionsKey = latest ? "$defs" : "definitions";
    }

    public static String of(String target, Class<?> type, Function<JsonSchema, Map<String, Object>> describe) {
        var context = new JsonSchema(target);
        var root = context.named(type, describe);
        boolean latest = "draft-2020-12".equals(target);
        var document = new HashMap<String, Object>();
        if (!context.definitions.isEmpty()) document.put(context.definitionsKey, context.definitions);
        if (!latest && root.containsKey("$ref")) document.put("allOf", List.of(root));
        else document.putAll(root);
        if (!context.openApi) document.put("$schema", latest
                ? "https://json-schema.org/draft/2020-12/schema"
                : "http://json-schema.org/draft-07/schema#");
        return Json.write(document);
    }

    public Map<String, Object> named(Class<?> type, Function<JsonSchema, Map<String, Object>> describe) {
        String name = type.getName();
        // A back edge reserves a definition. Fill it when the enclosing visit completes.
        if (!definitions.containsKey(name) && active.add(name)) {
            var schema = describe.apply(this);
            active.remove(name);
            if (!definitions.containsKey(name)) return schema;
            definitions.put(name, schema);
        } else {
            definitions.putIfAbsent(name, Map.of());
        }
        return Map.of("$ref", "#/" + definitionsKey + "/" + name);
    }

    public Map<String, Object> type(String name) {
        return Map.of("type", name);
    }

    public Map<String, Object> unit() {
        return openApi ? Map.of("type", "string", "nullable", true, "enum", Collections.singletonList(null))
                : type("null");
    }

    public Map<String, Object> bytes() {
        // Padding constrains the unused low bits of the final sextet.
        String pattern = "^(?:[A-Za-z0-9+/]{4})*(?:[A-Za-z0-9+/][AQgw]==|[A-Za-z0-9+/]{2}[AEIMQUYcgkosw048]=)?(?![\\s\\S])";
        return Map.of("type", "string", "pattern", pattern,
                openApi ? "format" : "contentEncoding", openApi ? "byte" : "base64");
    }

    public Map<String, Object> scalar() {
        return Map.of("type", "integer", "minimum", 0, "maximum", 0x10ffff,
                "not", Map.of("minimum", 0xd800, "maximum", 0xdfff));
    }

    public Map<String, Object> floating(int bits) {
        // Halfway between the greatest finite magnitude and the next power of two.
        int exponent = bits == 32 ? 128 : 1024;
        int precision = bits == 32 ? 24 : 53;
        var limit = BigInteger.ONE.shiftLeft(exponent).subtract(BigInteger.ONE.shiftLeft(exponent - precision - 1));
        var number = bound(type("number"), "exclusiveMinimum", limit.negate().toString());
        return choice(bound(number, "exclusiveMaximum", limit.toString()), enumeration("NaN", "Infinity", "-Infinity"));
    }

    public Map<String, Object> integer(boolean signed, int bits) {
        var limit = BigInteger.ONE.shiftLeft(signed ? bits - 1 : bits);
        return Map.of("type", "integer", "minimum", signed ? limit.negate() : BigInteger.ZERO,
                "maximum", limit.subtract(BigInteger.ONE));
    }

    public Map<String, Object> bound(Map<String, Object> schema, String key, String literal) {
        var value = new BigInteger(literal);
        var result = new HashMap<>(schema);
        boolean exclusive = key.startsWith("exclusive");
        String base = switch (key) {
            case "exclusiveMinimum" -> "minimum";
            case "exclusiveMaximum" -> "maximum";
            default -> key;
        };
        if (value.signum() < 0 && (base.endsWith("Length") || base.endsWith("Items"))) {
            if (base.startsWith("max")) result.put("not", Map.of());
            return result;
        }
        boolean numeric = base.equals("minimum") || base.equals("maximum");
        String strict = base.equals("minimum") ? "exclusiveMinimum" : "exclusiveMaximum";
        boolean wasStrict = numeric && result.containsKey(strict);
        String previous = wasStrict && !openApi ? strict : base;
        if (result.containsKey(previous)) {
            int order = value.compareTo(new BigInteger(result.get(previous).toString()));
            if (base.startsWith("max")) order = -order;
            if (order < 0 || (order == 0 && !exclusive)) return schema;
            result.remove(previous);
            if (wasStrict) result.remove(strict);
        }
        result.put(openApi ? base : key, value);
        if (openApi && exclusive) result.put(key, true);
        return result;
    }

    public Map<String, Object> enumeration(String... names) {
        return Map.of("type", "string", "enum", List.of(names));
    }

    public Map<String, Object> array(Map<String, Object> items) {
        return Map.of("type", "array", "items", items);
    }

    public record Field(String name, Map<String, Object> schema) {}

    public Map<String, Object> object(Field... fields) {
        var properties = new LinkedHashMap<String, Object>();
        for (var field : fields) properties.put(field.name(), field.schema());
        var schema = new HashMap<String, Object>();
        schema.put("type", "object");
        schema.put("properties", properties);
        schema.put("additionalProperties", false);
        if (!properties.isEmpty()) schema.put("required", List.copyOf(properties.keySet()));
        return schema;
    }

    @SafeVarargs
    public final Map<String, Object> choice(Map<String, Object>... alternatives) {
        var schemas = new ArrayList<Map<String, Object>>();
        for (var alternative : alternatives) schemas.add(alternative);
        return Map.of("oneOf", schemas);
    }

    public Map<String, Object> variant(String name, Map<String, Object> fields) {
        return object(new Field("ctor", enumeration(name)), new Field("fields", fields));
    }

    public Map<String, Object> option(Map<String, Object> item) {
        return choice(object(), object(new Field("value", item)));
    }

    public Map<String, Object> pair(Map<String, Object> fst, Map<String, Object> snd) {
        return object(new Field("fst", fst), new Field("snd", snd));
    }

    public Map<String, Object> except(Map<String, Object> error, Map<String, Object> value) {
        return choice(object(new Field("error", error)), object(new Field("value", value)));
    }
}
