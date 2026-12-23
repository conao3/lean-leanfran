package io.github.conao3.leanfran.kotlin.cli.translate;

import io.github.conao3.leanfran.kotlin.cli.translate.NeutralTree.Node;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.stream.Collectors;

/** A type with a Lean model. */
record Type(String id, boolean nullable, List<Type> args) {
    /** A fixed-width integer type. {@code space} has the operations of its width, for 32 and 64 bits. */
    record Num(String lean, int bits, boolean signed) {
        String space() {
            return "_root_.Kotlin." + (signed ? "I" : "U") + bits + ".";
        }
    }

    static final Map<String, Num> NUMBERS = Map.of(
            "kotlin/Byte", new Num("Int8", 8, true), "kotlin/Short", new Num("Int16", 16, true),
            "kotlin/Int", new Num("Int32", 32, true), "kotlin/Long", new Num("Int64", 64, true),
            "kotlin/UByte", new Num("UInt8", 8, false), "kotlin/UShort", new Num("UInt16", 16, false),
            "kotlin/UInt", new Num("UInt32", 32, false), "kotlin/ULong", new Num("UInt64", 64, false));
    /** The element types of the ranges and progressions. */
    static final Map<String, String> PROGRESSIONS = Map.of(
            "kotlin/ranges/IntRange", "kotlin/Int", "kotlin/ranges/IntProgression", "kotlin/Int",
            "kotlin/ranges/LongRange", "kotlin/Long", "kotlin/ranges/LongProgression", "kotlin/Long",
            "kotlin/ranges/UIntRange", "kotlin/UInt", "kotlin/ranges/UIntProgression", "kotlin/UInt",
            "kotlin/ranges/ULongRange", "kotlin/ULong", "kotlin/ranges/ULongProgression", "kotlin/ULong");
    private static final Map<String, String> SIMPLE =
            Map.of("kotlin/Boolean", "Bool", "kotlin/String", "String", "kotlin/Unit", "Unit", "java/math/BigInteger", "Int");

    static final Type INT = simple("kotlin/Int");
    static final Type BOOLEAN = simple("kotlin/Boolean");
    static final Type STRING = simple("kotlin/String");
    static final Type UNIT = simple("kotlin/Unit");
    static final Type BIG = simple("java/math/BigInteger");
    static final Type NOTHING = simple("kotlin/Nothing");
    /** The type of {@code null}. */
    static final Type NULL = new Type("kotlin/Nothing", true, List.of());

    static Type simple(String id) {
        return new Type(id, false, List.of());
    }

    static Type list(Type element) {
        return new Type("kotlin/collections/List", false, List.of(element));
    }

    static String describe(Node t) {
        if (t == null || !"class".equals(t.text("k"))) return "*";
        String args = t.children("args").stream().map(Type::describe).collect(Collectors.joining(",", "<", ">"));
        return t.text("id") + (args.equals("<>") ? "" : args) + (t.flag("null") ? "?" : "");
    }

    /** The type as {@code scan} writes it from the source. */
    static Map<String, Object> written(Node t) {
        var type = new LinkedHashMap<String, Object>();
        type.put("type", String.valueOf(t.text("id")).replace('/', '.'));
        if (!t.children("args").isEmpty()) type.put("args", t.children("args").stream().map(Type::written).toList());
        if (t.flag("null")) type.put("nullable", true);
        if (t.flag("nat")) type.put("nat", true);
        return type;
    }

    /** Whether an argument of the type has {@code @Nat}. */
    static boolean nestedNat(Node t) {
        return t.children("args").stream().anyMatch(a -> a.flag("nat") || nestedNat(a));
    }

    /** The class of a type in the signature of a declaration, or * for a type parameter. */
    static String erased(Node t) {
        return t == null ? null : "class".equals(t.text("k")) ? t.text("id") + (t.flag("null") ? "?" : "") : "*";
    }

    static Type parse(Node t) {
        String id = t == null ? null : t.text("id");
        if (id == null || !"class".equals(t.text("k"))) throw new IllegalArgumentException("unresolved or unsupported type");
        int arity = switch (id) {
            case "kotlin/collections/List" -> 1;
            case "kotlin/Pair" -> 2;
            case "kotlin/Nothing" -> 0;
            default -> NUMBERS.containsKey(id) || PROGRESSIONS.containsKey(id) || SIMPLE.containsKey(id) ? 0 : -1;
        };
        var args = t.children("args");
        if (args.size() != arity) throw new IllegalArgumentException("unsupported type " + describe(t));
        return new Type(id, t.flag("null"), args.stream().map(Type::parse).toList());
    }

    Type required() {
        return new Type(id, false, args);
    }

    Num number() {
        return nullable ? null : NUMBERS.get(id);
    }

    boolean is(String name) {
        return !nullable && id.equals(name);
    }

    String lean() {
        String base;
        if (NUMBERS.containsKey(id)) base = "_root_." + NUMBERS.get(id).lean();
        else if (PROGRESSIONS.containsKey(id)) base = "_root_.Kotlin.Progression";
        else if (SIMPLE.containsKey(id)) base = "_root_." + SIMPLE.get(id);
        else if (id.equals("kotlin/collections/List")) base = "(_root_.List " + args.get(0).lean() + ")";
        else if (id.equals("kotlin/Pair")) base = "(_root_.Prod " + args.get(0).lean() + " " + args.get(1).lean() + ")";
        else throw new IllegalArgumentException("unsupported type " + this);
        return nullable ? "(_root_.Option " + base + ")" : base;
    }

    /** Whether {@code ==} of Kotlin on this type is equality of the Lean values. */
    boolean comparable() {
        return !PROGRESSIONS.containsKey(id) && !id.equals("kotlin/Nothing") && args.stream().allMatch(Type::comparable);
    }

    @Override
    public String toString() {
        String list = args.isEmpty() ? "" : args.stream().map(Type::toString).collect(Collectors.joining(", ", "<", ">"));
        return id.substring(id.lastIndexOf('/') + 1) + list + (nullable ? "?" : "");
    }
}
