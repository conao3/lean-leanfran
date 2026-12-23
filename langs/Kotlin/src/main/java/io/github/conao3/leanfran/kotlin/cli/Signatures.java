package io.github.conao3.leanfran.kotlin.cli;

import io.github.conao3.leanfran.kotlin.cli.Declarations.Alias;
import io.github.conao3.leanfran.kotlin.cli.Declarations.Function;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.HashSet;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Set;

/**
 * The parameters of the marked functions, as far as the sources tell their types without a compiler. The random tests
 * call the functions with them, and the translation compares them with those that the compiler resolved.
 */
final class Signatures {
    private static final String API = "io.github.conao3.leanfran.kotlin.";
    /** The types of a number that is a Lean {@code Nat} only below their greatest value. */
    static final Set<String> NARROW = Set.of("kotlin.Int", "kotlin.Long");
    /** The types that a name without an import refers to. */
    private static final Map<String, String> DEFAULT = new HashMap<>(Map.of("List", "kotlin.collections.List"));
    /** The types that the random tests know in a package imported with {@code *}. */
    private static final Set<String> LIBRARY = Set.of("java.math.BigInteger", API + "LeanBytes", API + "LeanChar",
            API + "LeanExcept", API + "LeanSome", API + "Nat");

    static {
        for (String name : ("Boolean Byte Double Float Int Long Pair Short String UByte UInt ULong UShort Unit").split(" ")) {
            DEFAULT.put(name, "kotlin." + name);
        }
    }

    private record Target(Declarations source, Alias alias) {}

    private static final class Unsupported extends RuntimeException {
        private static final long serialVersionUID = 1L;

        Unsupported(String message) {
            super(message);
        }
    }

    private final Set<String> declared = new HashSet<>();
    private final Map<String, Target> aliases = new HashMap<>();

    /** {@code generated} has the objects of the Lean blocks. */
    Signatures(List<Declarations> sources, List<String> generated) {
        declared.addAll(generated);
        for (Declarations source : sources) {
            for (var type : source.types) declared.add(source.packageName + "." + type.name());
            for (Alias alias : source.aliases) aliases.put(source.packageName + "." + alias.name(), new Target(source, alias));
        }
    }

    private String resolve(Declarations source, String name) {
        int dot = name.indexOf('.');
        String head = dot < 0 ? name : name.substring(0, dot);
        String rest = dot < 0 ? "" : name.substring(dot);
        String own = source.packageName + "." + head;
        String full = source.imports.get(head);
        if (full == null && declared.contains(own)) full = own;
        for (String star : source.stars) {
            String item = star + "." + head;
            if (full == null && (declared.contains(item) || LIBRARY.contains(item))) full = item;
        }
        if (full == null) full = DEFAULT.getOrDefault(head, head);
        // This name is a typealias of the class for Java.
        return (full + rest).equals("io.github.conao3.leanfran.LeanBytes") ? API + "LeanBytes" : full + rest;
    }

    /** Reads the types from the token {@code at} up to {@code to}. */
    private final class Reader {
        private final Declarations source;
        private final int to;
        private final int depth;
        private int at;

        Reader(Declarations source, int at, int to, int depth) {
            this.source = source;
            this.at = at;
            this.to = to;
            this.depth = depth;
        }

        boolean is(String text) {
            return at < to && source.is(at, text);
        }

        private boolean nat() {
            boolean nat = false;
            while (is("@")) {
                var name = new StringBuilder();
                source.qualified(at + 1, name);
                nat |= resolve(source, name.toString()).equals(API + "Nat");
                at = source.afterAnnotations(at);
            }
            return nat;
        }

        Map<String, Object> type() {
            boolean nat = nat();
            if (is("(") || is("suspend")) throw new Unsupported("a function type");
            if (at >= to || !source.name(at)) throw new Unsupported("an unsupported type");
            var name = new StringBuilder(source.tokens.get(at++).text());
            while (is(".") && at + 1 < to && source.name(at + 1)) {
                name.append('.').append(source.tokens.get(at + 1).text());
                at += 2;
            }
            String full = resolve(source, name.toString());
            var type = new LinkedHashMap<String, Object>();
            Target target = aliases.get(full);
            if (target != null) {
                if (depth > 20) throw new Unsupported("a recursive typealias");
                var reader = new Reader(target.source(), target.alias().target(), target.source().tokens.size(), depth + 1);
                type.putAll(reader.type());
            } else {
                type.put("type", full);
            }
            if (is("<")) {
                at++;
                var args = new ArrayList<Object>();
                while (!is(">")) {
                    if (is("*") || is("in") || is("out")) throw new Unsupported("a type projection");
                    args.add(type());
                    if (is(",")) at++;
                    else if (!is(">")) throw new Unsupported("an unsupported type");
                }
                at++;
                type.put("args", args);
            }
            while (is("?")) {
                type.put("nullable", true);
                at++;
            }
            if (is("-") || is("&") || is(".")) throw new Unsupported("an unsupported type");
            if (nat) type.put("nat", true);
            return type;
        }

        private boolean modifier(int i) {
            return (source.is(i, "vararg") || source.is(i, "noinline") || source.is(i, "crossinline")) && !source.is(i + 1, ":");
        }

        /** Whether a parameter starts at {@code i}, which a comma of a default value does not precede. */
        private boolean parameter(int i) {
            while (source.is(i, "@")) i = source.afterAnnotations(i);
            while (modifier(i)) i++;
            return i >= to || source.name(i) && source.is(i + 1, ":");
        }

        List<Object> params() {
            var params = new ArrayList<Object>();
            while (at < to) {
                while (is("@")) at = source.afterAnnotations(at);
                if (is("vararg") && modifier(at)) throw new Unsupported("a vararg parameter");
                while (modifier(at)) at++;
                String name = source.tokens.get(at).text();
                at += 2;
                params.add(Map.of("name", name, "type", type()));
                // The tests pass every argument.
                while (at < to && !(is(",") && parameter(at + 1))) at = source.closing(at) >= 0 ? source.closing(at) + 1 : at + 1;
                at++;
            }
            return params;
        }
    }

    /** The package and the parameters of a function, or the reason for which the generated code cannot call it. */
    Map<String, Object> host(Declarations source, Function function) {
        var host = new LinkedHashMap<String, Object>();
        host.put("package", source.packageName);
        try {
            for (String modifier : List.of("private", "suspend", "context")) {
                if (function.modifiers().contains(modifier)) {
                    throw new Unsupported(modifier.equals("context") ? "a function with context parameters" : "a " + modifier + " function");
                }
            }
            if (source.is(function.from(), "<")) throw new Unsupported("a generic function");
            if (function.from() < function.named()) {
                var reader = new Reader(source, function.from(), function.named() - 1, 0);
                host.put("receiver", reader.type());
            }
            int open = function.named() + 1;
            host.put("params", new Reader(source, open + 1, source.closing(open), 0).params());
        } catch (Unsupported e) {
            host.remove("receiver");
            host.put("error", e.getMessage());
        }
        return host;
    }
}
