package io.github.conao3.leanfran.kotlin.cli.translate;

import io.github.conao3.leanfran.kotlin.cli.translate.FunctionModel.Val;
import io.github.conao3.leanfran.kotlin.cli.translate.Type.Num;
import java.util.List;
import java.util.Map;

/** The declarations of the standard library with a Lean model. Each other one is unsupported. */
final class Operations {
    /** The Lean term of a call. A checked one may throw. */
    record Result(String text, boolean checked, Type type) {}

    /** The signature that the compiler resolved. {@code receiver} is that of an extension. */
    record Signature(String id, String receiver, List<String> params, String returns) {}

    private Operations() {}

    private static Result pure(String text, Type type) {
        return new Result(text, false, type);
    }

    private static Result checked(String text, Type type) {
        return new Result(text, true, type);
    }

    private static String app(String function, String... args) {
        return "(_root_." + function + " " + String.join(" ", args) + ")";
    }

    /** Extends or cuts in the signedness of the source, then keeps the bits: the conversions of Kotlin. */
    static String convert(String text, Num from, Num to) {
        if (from.equals(to)) return text;
        String resized = (from.signed() ? "Int" : "UInt") + to.bits();
        if (!from.lean().equals(resized)) text = app(from.lean() + ".to" + resized, text);
        return resized.equals(to.lean()) ? text : app(resized + ".to" + to.lean(), text);
    }

    private static String toInt(String text, Num from) {
        return from.signed() ? app(from.lean() + ".toInt", text) : app("Int.ofNat", app(from.lean() + ".toNat", text));
    }

    /** The conversion of an element of a progression from Int. */
    static String ofInt(Type element) {
        Num n = element.number();
        return n.signed() ? "_root_." + n.lean() + ".ofInt" : n.space() + "ofInt";
    }

    static String comparison(String op, String a, String b) {
        String symbol = switch (op) {
            case "LT" -> "<";
            case "LT_EQ" -> "≤";
            case "GT" -> ">";
            case "GT_EQ" -> "≥";
            default -> throw new IllegalArgumentException("unsupported comparison " + op);
        };
        return "(_root_.Decidable.decide (" + a + " " + symbol + " " + b + "))";
    }

    /** The operands in the type in which {@code compareTo} compares them, or null. */
    static List<String> comparands(Signature s, List<Val> xs) {
        if (xs.size() != 2 || !s.id().endsWith(".compareTo") || s.receiver() != null) return null;
        Val x = xs.get(0);
        Val y = xs.get(1);
        if (s.id().equals("java/math/BigInteger.compareTo") && x.type().equals(Type.BIG) && y.type().equals(Type.BIG)) {
            return List.of(x.text(), y.text());
        }
        Num a = x.type().number();
        Num b = y.type().number();
        if (a == null || b == null || a.signed() != b.signed() || !s.id().equals(x.type().id() + ".compareTo")) return null;
        Num wide = a.bits() == b.bits() ? a : wide(Math.max(a.bits(), b.bits()), a.signed());
        return List.of(convert(x.text(), a, wide), convert(y.text(), b, wide));
    }

    private static Num wide(int bits, boolean signed) {
        return Type.NUMBERS.get("kotlin/" + (signed ? "" : "U") + (bits == 64 ? "Long" : "Int"));
    }

    /** The text of a value in a string template, or null. */
    static String text(Val x) {
        Type t = x.type();
        if (t.equals(Type.NULL)) return "\"null\"";
        if (!Type.NUMBERS.containsKey(t.id()) && !t.required().equals(Type.STRING) && !t.required().equals(Type.BOOLEAN)
                && !t.required().equals(Type.BIG)) return null;
        if (t.nullable()) return app("Kotlin.text", x.text());
        return t.equals(Type.STRING) ? x.text() : app("ToString.toString", x.text());
    }

    static Result call(Signature s, List<Val> xs, Type expected) {
        Type first = xs.isEmpty() ? null : xs.getFirst().type();
        if (s.receiver() == null && first != null && first.number() != null && s.id().startsWith(first.id() + ".")) {
            return member(s, s.id().substring(first.id().length() + 1), xs);
        }
        if (s.receiver() != null && first != null && first.number() != null && s.receiver().equals(first.id())
                && s.id().startsWith("kotlin/")) {
            Result result = extension(s, s.id().substring(s.id().lastIndexOf('/') + 1), xs);
            if (result != null) return result;
        }
        if (first != null && Type.PROGRESSIONS.containsKey(first.id()) && !first.nullable()) return progression(s, xs);
        if (first != null && first.is("kotlin/collections/List")) return list(s, xs, expected);
        if (first != null && first.equals(Type.BIG)) return big(s, xs);
        String x = xs.isEmpty() ? "" : xs.getFirst().text();
        String y = xs.size() < 2 ? "" : xs.get(1).text();
        String signature = s.id() + "[" + (s.receiver() == null ? "" : s.receiver()) + "](" + String.join(",", s.params()) + ")";
        return switch (signature) {
            case "kotlin/Boolean.not[]()" -> pure("(!" + x + ")", Type.BOOLEAN);
            case "kotlin/Boolean.and[](kotlin/Boolean)" -> pure("(" + x + " && " + y + ")", Type.BOOLEAN);
            case "kotlin/Boolean.or[](kotlin/Boolean)" -> pure("(" + x + " || " + y + ")", Type.BOOLEAN);
            case "kotlin/Boolean.xor[](kotlin/Boolean)" -> pure("(" + x + " != " + y + ")", Type.BOOLEAN);
            case "kotlin/String.plus[](kotlin/Any?)", "kotlin/plus[kotlin/String?](kotlin/Any?)" -> {
                String a = text(xs.get(0));
                String b = text(xs.get(1));
                yield a == null || b == null ? null : checked(app("Kotlin.concat", a, b), Type.STRING);
            }
            case "kotlin/String.toString[]()" -> pure(x, Type.STRING);
            case "kotlin/Boolean.toString[]()" -> pure(app("ToString.toString", x), Type.STRING);
            case "kotlin/text/substring[kotlin/String](kotlin/Int)" ->
                checked(app("Kotlin.substring", x, y, app("Kotlin.length", x)), Type.STRING);
            case "kotlin/text/substring[kotlin/String](kotlin/Int,kotlin/Int)" ->
                checked(app("Kotlin.substring", x, y, xs.get(2).text()), Type.STRING);
            case "kotlin/text/isEmpty[kotlin/CharSequence]()" ->
                first.equals(Type.STRING) ? pure(app("String.isEmpty", x), Type.BOOLEAN) : null;
            case "kotlin/text/isNotEmpty[kotlin/CharSequence]()" ->
                first.equals(Type.STRING) ? pure("(!" + app("String.isEmpty", x) + ")", Type.BOOLEAN) : null;
            case "kotlin/require[](kotlin/Boolean)", "kotlin/check[](kotlin/Boolean)" ->
                checked(app("Kotlin.require", x), Type.UNIT);
            case "kotlin/requireNotNull[](*)", "kotlin/checkNotNull[](*)", "kotlin/requireNotNull[](*?)", "kotlin/checkNotNull[](*?)" ->
                first.nullable() && !first.equals(Type.NULL) ? checked(app("Kotlin.requireNotNull", x), first.required()) : null;
            case "kotlin/collections/emptyList[]()", "kotlin/collections/listOf[]()" -> pure("([] : " + expected.lean() + ")", expected);
            case "kotlin/Pair.Pair[](*,*)", "kotlin/to[*](*)" ->
                pure(app("Prod.mk", x, y), new Type("kotlin/Pair", false, List.of(first, xs.get(1).type())));
            case "kotlin/Pair.component1[]()" -> pure(app("Prod.fst", x), first.args().get(0));
            case "kotlin/Pair.component2[]()" -> pure(app("Prod.snd", x), first.args().get(1));
            case "kotlin/comparisons/maxOf[](kotlin/Int,kotlin/Int)", "kotlin/comparisons/maxOf[](kotlin/Long,kotlin/Long)",
                    "kotlin/comparisons/maxOf[](kotlin/UInt,kotlin/UInt)", "kotlin/comparisons/maxOf[](kotlin/ULong,kotlin/ULong)",
                    "kotlin/math/max[](kotlin/Int,kotlin/Int)", "kotlin/math/max[](kotlin/Long,kotlin/Long)" ->
                pure(app("Kotlin.maxOf", x, y), first);
            case "kotlin/comparisons/minOf[](kotlin/Int,kotlin/Int)", "kotlin/comparisons/minOf[](kotlin/Long,kotlin/Long)",
                    "kotlin/comparisons/minOf[](kotlin/UInt,kotlin/UInt)", "kotlin/comparisons/minOf[](kotlin/ULong,kotlin/ULong)",
                    "kotlin/math/min[](kotlin/Int,kotlin/Int)", "kotlin/math/min[](kotlin/Long,kotlin/Long)" ->
                pure(app("Kotlin.minOf", x, y), first);
            case "kotlin/math/abs[](kotlin/Int)", "kotlin/math/abs[](kotlin/Long)" -> pure(app("Kotlin.abs", x), first);
            default -> null;
        };
    }

    /** A member of an integer type. */
    private static Result member(Signature s, String name, List<Val> xs) {
        Type type = xs.getFirst().type();
        Num self = type.number();
        String x = xs.getFirst().text();
        if (xs.size() == 1) {
            Num to = name.startsWith("to") ? Type.NUMBERS.get("kotlin/" + name.substring(2)) : null;
            if (to != null) return pure(convert(x, self, to), Type.simple("kotlin/" + name.substring(2)));
            return switch (name) {
                case "inc" -> pure("(" + x + " + 1)", type);
                case "dec" -> pure("(" + x + " - 1)", type);
                case "inv" -> pure("(~~~" + x + ")", type);
                case "toString" -> pure(app("ToString.toString", x), Type.STRING);
                case "unaryMinus", "unaryPlus" -> {
                    Num wide = wide(self.bits(), self.signed());
                    String value = convert(x, self, wide);
                    yield returns(s, name.equals("unaryPlus") ? value : "(-" + value + ")", false, wide);
                }
                default -> null;
            };
        }
        Num other = xs.size() == 2 ? xs.get(1).type().number() : null;
        if (other == null || !s.params().equals(List.of(xs.get(1).type().id()))) return null;
        String y = xs.get(1).text();
        if (List.of("shl", "shr", "ushr").contains(name)) {
            boolean defined = self.bits() >= 32 && other.equals(Type.INT.number()) && (self.signed() || !name.equals("ushr"));
            return defined ? pure("(" + self.space() + name + " " + x + " " + y + ")", type) : null;
        }
        if (self.signed() != other.signed()) return null;
        var both = comparands(s, xs);
        if (both != null) return pure(app("Kotlin.compare", both.get(0), both.get(1)), Type.INT);
        String bits = switch (name) {
            case "and" -> "&&&";
            case "or" -> "|||";
            case "xor" -> "^^^";
            default -> null;
        };
        if (bits != null) return self.equals(other) ? pure("(" + x + " " + bits + " " + y + ")", type) : null;
        Num wide = wide(Math.max(self.bits(), other.bits()), self.signed());
        if (name.equals("rangeTo") || name.equals("rangeUntil")) return range(s, xs, name);
        x = convert(x, self, wide);
        y = convert(y, other, wide);
        return switch (name) {
            case "plus" -> returns(s, "(" + x + " + " + y + ")", false, wide);
            case "minus" -> returns(s, "(" + x + " - " + y + ")", false, wide);
            case "times" -> returns(s, "(" + x + " * " + y + ")", false, wide);
            case "div", "rem" -> returns(s, "(" + wide.space() + name + " " + x + " " + y + ")", true, wide);
            default -> null;
        };
    }

    /** The result has the type of the model only when the compiler resolved the same promotion. */
    private static Result returns(Signature s, String text, boolean checked, Num wide) {
        return wide.equals(Type.NUMBERS.get(s.returns())) ? new Result(text, checked, Type.simple(s.returns())) : null;
    }

    private static Result range(Signature s, List<Val> xs, String name) {
        String element = Type.PROGRESSIONS.get(s.returns());
        if (element == null) return null;
        Num n = Type.NUMBERS.get(element);
        Num a = xs.get(0).type().number();
        Num b = xs.get(1).type().number();
        if (b == null || a.signed() != n.signed() || b.signed() != n.signed()) return null;
        String x = toInt(xs.get(0).text(), a);
        String y = toInt(xs.get(1).text(), b);
        Type type = Type.simple(s.returns());
        if (!name.equals("rangeUntil")) return pure(app("Kotlin.Progression." + name, x, y), type);
        String max = "(" + (n.bits() == 32 ? "4294967295" : "18446744073709551615") + " : _root_.Int)";
        String min = n.signed() ? "(" + app(n.lean() + ".toInt", "_root_." + n.lean() + ".minValue") + ")" : "0";
        String none = n.signed() ? "⟨1, 0, 1⟩" : "⟨" + max + ", 0, 1⟩";
        return pure(app("Kotlin.Progression.rangeUntil", none, min, x, y), type);
    }

    /** An extension function of an integer type. */
    private static Result extension(Signature s, String name, List<Val> xs) {
        Type type = xs.getFirst().type();
        Num self = type.number();
        String x = xs.getFirst().text();
        if (xs.size() == 1) {
            Num to = name.startsWith("toU") ? Type.NUMBERS.get("kotlin/" + name.substring(2)) : null;
            if (to != null && s.id().equals("kotlin/" + name)) {
                return pure(convert(x, self, to), Type.simple("kotlin/" + name.substring(2)));
            }
            return s.id().equals("kotlin/toBigInteger") ? pure(toInt(x, self), Type.BIG) : null;
        }
        for (int i = 1; i < xs.size(); i++) {
            if (xs.get(i).type().number() == null || !xs.get(i).type().id().equals(s.params().get(i - 1))) return null;
        }
        if (xs.size() == 2 && (s.id().equals("kotlin/ranges/until") || s.id().equals("kotlin/ranges/downTo"))) {
            return range(s, xs, name.equals("until") ? "rangeUntil" : name);
        }
        for (Val value : xs) if (!value.type().equals(type)) return null;
        if (self.bits() < 32) return null;
        String y = xs.get(1).text();
        return switch (s.id()) {
            case "kotlin/mod", "kotlin/floorDiv" ->
                self.signed() ? checked("(" + self.space() + name + " " + x + " " + y + ")", type) : null;
            case "kotlin/ranges/coerceAtLeast" -> pure(app("Kotlin.maxOf", x, y), type);
            case "kotlin/ranges/coerceAtMost" -> pure(app("Kotlin.minOf", x, y), type);
            case "kotlin/ranges/coerceIn" ->
                xs.size() == 3 ? checked(app("Kotlin.coerceIn", x, y, xs.get(2).text()), type) : null;
            default -> null;
        };
    }

    private static Result progression(Signature s, List<Val> xs) {
        Type type = xs.getFirst().type();
        String x = xs.getFirst().text();
        String id = s.id();
        Type element = Type.simple(Type.PROGRESSIONS.get(type.id()));
        if (xs.size() == 1) {
            if (id.equals("kotlin/ranges/reversed") && Type.PROGRESSIONS.containsKey(String.valueOf(s.returns()))) {
                return pure(app("Kotlin.Progression.reversed", x), Type.simple(s.returns()));
            }
            boolean own = id.equals(type.id() + ".isEmpty") || id.equals(type.id().replace("Range", "Progression") + ".isEmpty");
            return own ? pure(app("Kotlin.Progression.isEmpty", x), Type.BOOLEAN) : null;
        }
        if (xs.size() != 2 || xs.get(1).type().number() == null) return null;
        Val y = xs.get(1);
        if (id.equals("kotlin/ranges/step") && Type.PROGRESSIONS.containsKey(String.valueOf(s.returns()))) {
            return checked(app("Kotlin.Progression.withStep", x, toInt(y.text(), y.type().number())), Type.simple(s.returns()));
        }
        // The contains of a progression with a step is another function.
        if (id.equals(type.id() + ".contains") && id.contains("Range") && y.type().equals(element)) {
            return pure(app("Kotlin.Progression.contains", x, toInt(y.text(), y.type().number())), Type.BOOLEAN);
        }
        return null;
    }

    private static Result list(Signature s, List<Val> xs, Type expected) {
        Type type = xs.getFirst().type();
        Type element = type.args().getFirst();
        String x = xs.getFirst().text();
        String id = s.id();
        if (xs.size() == 1) {
            return switch (id) {
                case "kotlin/collections/List.isEmpty" -> pure(app("List.isEmpty", x), Type.BOOLEAN);
                case "kotlin/collections/isNotEmpty" -> pure("(!" + app("List.isEmpty", x) + ")", Type.BOOLEAN);
                case "kotlin/collections/first" -> checked(app("Kotlin.first", x), element);
                case "kotlin/collections/last" -> checked(app("Kotlin.last", x), element);
                default -> null;
            };
        }
        if (xs.size() != 2) return null;
        Val y = xs.get(1);
        return switch (id) {
            case "kotlin/collections/List.get" ->
                y.type().equals(Type.INT) ? checked(app("Kotlin.get", x, y.text()), element) : null;
            case "kotlin/collections/getOrNull" ->
                y.type().equals(Type.INT) && !element.nullable()
                        ? pure(app("Kotlin.getOrNull", x, y.text()), new Type(element.id(), true, element.args())) : null;
            case "kotlin/collections/List.contains" ->
                element.comparable() && y.type().equals(element) ? pure(app("List.elem", y.text(), x), Type.BOOLEAN) : null;
            case "kotlin/collections/plus" -> {
                if (!type.equals(expected)) yield null;
                if (s.params().equals(List.of("*")) && y.type().equals(element)) yield pure("(" + x + " ++ [" + y.text() + "])", type);
                if (s.params().equals(List.of("kotlin/collections/Iterable")) && y.type().equals(type)) {
                    yield pure("(" + x + " ++ " + y.text() + ")", type);
                }
                yield null;
            }
            default -> null;
        };
    }

    private static Result big(Signature s, List<Val> xs) {
        String x = xs.getFirst().text();
        if (xs.size() == 1) return s.id().equals("kotlin/unaryMinus") ? pure("(-" + x + ")", Type.BIG) : null;
        if (xs.size() != 2 || !xs.get(1).type().equals(Type.BIG)) return null;
        String y = xs.get(1).text();
        return switch (s.id()) {
            case "kotlin/plus" -> pure("(" + x + " + " + y + ")", Type.BIG);
            case "kotlin/minus" -> pure("(" + x + " - " + y + ")", Type.BIG);
            case "kotlin/times" -> pure("(" + x + " * " + y + ")", Type.BIG);
            case "kotlin/div" -> checked(app("Kotlin.bigDiv", x, y), Type.BIG);
            case "kotlin/rem" -> checked(app("Kotlin.bigRem", x, y), Type.BIG);
            case "java/math/BigInteger.compareTo" -> pure(app("Kotlin.compare", x, y), Type.INT);
            default -> null;
        };
    }

    private static final Map<String, String> PARTS = Map.of("first", "first", "last", "last", "start", "first", "endInclusive", "last");

    /** A property of a value, or of a companion object when {@code x} is null. */
    static Result property(String id, Val x) {
        String name = id.substring(id.lastIndexOf('.') + 1);
        if (x == null) {
            for (String type : Type.NUMBERS.keySet()) {
                Num n = Type.NUMBERS.get(type);
                if (!id.equals(type + ".Companion." + name)) continue;
                if (name.equals("MIN_VALUE")) {
                    return pure(n.signed() ? "_root_." + n.lean() + ".minValue" : "(0 : _root_." + n.lean() + ")", Type.simple(type));
                }
                if (name.equals("MAX_VALUE")) {
                    return pure(n.signed() ? "_root_." + n.lean() + ".maxValue" : "(~~~(0 : _root_." + n.lean() + "))", Type.simple(type));
                }
            }
            return null;
        }
        Type type = x.type();
        if (type.is("kotlin/collections/List")) {
            String size = app("Int32.ofNat", app("List.length", x.text()));
            return switch (id) {
                case "kotlin/collections/List.size" -> pure(size, Type.INT);
                case "kotlin/collections/lastIndex" -> pure("(" + size + " - 1)", Type.INT);
                case "kotlin/collections/indices" ->
                    pure(app("Kotlin.Progression.rangeTo", "0", app("Int32.toInt", "(" + size + " - 1)")), Type.simple("kotlin/ranges/IntRange"));
                default -> null;
            };
        }
        if (Type.PROGRESSIONS.containsKey(type.id()) && !type.nullable()) {
            String owner = id.substring(0, id.lastIndexOf('.') < 0 ? 0 : id.lastIndexOf('.'));
            if (!Type.PROGRESSIONS.containsKey(owner) || !PARTS.containsKey(name)) return null;
            Type element = Type.simple(Type.PROGRESSIONS.get(type.id()));
            return pure("(" + ofInt(element) + " (_root_.Kotlin.Progression." + PARTS.get(name) + " " + x.text() + "))", element);
        }
        if (type.equals(Type.STRING) && id.equals("kotlin/String.length")) return pure(app("Kotlin.length", x.text()), Type.INT);
        if (type.is("kotlin/Pair") && id.equals("kotlin/Pair.first")) return pure(app("Prod.fst", x.text()), type.args().get(0));
        if (type.is("kotlin/Pair") && id.equals("kotlin/Pair.second")) return pure(app("Prod.snd", x.text()), type.args().get(1));
        return null;
    }
}
