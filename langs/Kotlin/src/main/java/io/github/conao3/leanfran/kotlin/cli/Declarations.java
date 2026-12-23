package io.github.conao3.leanfran.kotlin.cli;

import io.github.conao3.leanfran.kotlin.cli.Lexer.Token;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.TreeMap;

/** The package, the annotations of leanfran and the declarations that they mark, in one file. */
final class Declarations {
    private static final String API = "io.github.conao3.leanfran.kotlin.";
    private static final String JAVA_API = "io.github.conao3.leanfran.";
    private static final Set<String> ANNOTATIONS = Set.of("LeanBlock", "Model", "Ensure");
    private static final Set<String> MODIFIERS = Set.of("public", "private", "internal", "protected", "open", "final",
            "abstract", "sealed", "data", "enum", "annotation", "value", "inline", "infix", "operator", "tailrec",
            "suspend", "external", "const", "lateinit", "override", "expect", "actual");

    /** An argument with its tokens {@code from} to {@code to}; {@code name} is null for a positional one. */
    record Argument(String name, int from, int to) {}

    /** An annotation of leanfran at the offset {@code start}. */
    record Annotation(String type, int start, List<Argument> arguments) {}

    /** A top-level class, object or interface, or typealias. */
    record Type(String name, int start) {}

    /** A typealias without type parameters. {@code target} is the index of the first token of its type. */
    record Alias(String name, int target) {}

    /**
     * A top-level function, or one of the top-level object {@code owner}. {@code start} is the offset of {@code fun}.
     * {@code from} and {@code named} are the indices of the tokens after {@code fun} and of the name. The modifiers of the
     * object that hide the function are among {@code modifiers}.
     */
    record Function(String owner, String name, int start, List<Annotation> annotations, int from, int named,
            Set<String> modifiers) {}

    record Block(String owner, Annotation annotation) {}

    private record Group(int end, List<Annotation> annotations) {}

    final SourceFile file;
    final List<Token> tokens;
    final List<Type> types = new ArrayList<>();
    final List<Block> blocks = new ArrayList<>();
    final List<Function> functions = new ArrayList<>();
    final List<Alias> aliases = new ArrayList<>();
    final Map<String, String> imports = new HashMap<>();
    /** The packages and types of the imports with {@code *}. */
    final List<String> stars = new ArrayList<>();
    String packageName = "";
    private final int[] match;
    private final Map<Integer, Group> groups = new HashMap<>();
    private int apiStar = -1;
    private int javaStar = -1;

    Declarations(SourceFile file) {
        this.file = file;
        tokens = Lexer.tokens(file);
        match = Lexer.brackets(file, tokens);
        int body = header();
        for (int i = 0; i < tokens.size(); i++) {
            if (annotationAt(i)) groups.put(i, group(i));
        }
        var attached = new ArrayList<Annotation>();
        walk(body, tokens.size(), null, Set.of(), attached);
        for (Group group : groups.values()) {
            for (Annotation annotation : group.annotations()) {
                // Two equal annotations are at different offsets.
                if (!attached.contains(annotation)) throw misplaced(annotation);
            }
        }
    }

    private SourceError misplaced(Annotation annotation) {
        return file.error(annotation.start(), annotation.type().equals("LeanBlock")
                ? "@LeanBlock requires a top-level class, object or interface"
                : "@" + annotation.type() + " requires a top-level function or a function of a top-level object");
    }

    boolean is(int i, String text) {
        return i >= 0 && i < tokens.size() && tokens.get(i).is(text);
    }

    boolean name(int i) {
        return i < tokens.size() && tokens.get(i).name();
    }

    /** Whether the token follows the one before it without a space or comment. */
    private boolean adjacent(int i) {
        return i > 0 && tokens.get(i - 1).end() == tokens.get(i).start();
    }

    private static boolean plain(String name) {
        return name.matches("[a-zA-Z0-9_]+");
    }

    /** Reads the package and the imports, and returns the index of the token after them. */
    private int header() {
        int i = 0;
        while (is(i, "@") && is(i + 1, "file")) i = fileAnnotation(i);
        if (is(i, "package")) {
            var name = new StringBuilder();
            i = qualified(i + 1, name);
            packageName = name.toString();
        }
        while (is(i, ";")) i++;
        while (is(i, "import")) {
            int start = tokens.get(i).start();
            var name = new StringBuilder();
            i = qualified(i + 1, name);
            boolean star = is(i, ".") && is(i + 1, "*");
            if (star) i += 2;
            String full = name.toString();
            String simple = full.substring(full.lastIndexOf('.') + 1);
            String alias = simple;
            if (is(i, "as") && name(i + 1)) {
                alias = tokens.get(i + 1).text();
                i += 2;
            }
            while (is(i, ";")) i++;
            if (star) {
                stars.add(full);
                if (full.equals(API.substring(0, API.length() - 1))) apiStar = start;
                if (full.equals(JAVA_API.substring(0, JAVA_API.length() - 1))) javaStar = start;
                continue;
            }
            if (ANNOTATIONS.contains(simple)) {
                if (full.equals(JAVA_API + simple)) throw javaAnnotation(start, simple);
                if (full.equals(API + simple) && !alias.equals(simple)) {
                    throw file.error(start, "import " + full + " without an alias");
                }
            }
            imports.put(alias, full);
        }
        return i;
    }

    private SourceError javaAnnotation(int offset, String simple) {
        return file.error(offset, JAVA_API + simple + " is the annotation for Java; use " + API + simple);
    }

    private int fileAnnotation(int i) {
        i += 2;
        if (is(i, ":")) i++;
        if (is(i, "[")) return match[i] + 1;
        i = qualified(i, new StringBuilder());
        return is(i, "(") && adjacent(i) ? match[i] + 1 : i;
    }

    /** The index of the token that closes the bracket at {@code i}, or -1. */
    int closing(int i) {
        return match[i];
    }

    /** The index of the token after the annotations at {@code i}. */
    int afterAnnotations(int i) {
        Group group = groups.get(i);
        return group == null ? i : group.end();
    }

    int qualified(int i, StringBuilder name) {
        if (!name(i)) return i;
        name.append(tokens.get(i++).text());
        while (is(i, ".") && name(i + 1)) {
            name.append('.').append(tokens.get(i + 1).text());
            i += 2;
        }
        return i;
    }

    /** `@` directly after a name is a label, as in `this@Model`. */
    private boolean annotationAt(int i) {
        return is(i, "@") && !(adjacent(i) && tokens.get(i - 1).name());
    }

    private Group group(int at) {
        var found = new ArrayList<Annotation>();
        int start = tokens.get(at).start();
        int i = at + 1;
        String site = null;
        if (name(i) && is(i + 1, ":")) {
            site = tokens.get(i).text();
            i += 2;
        }
        if (is(i, "[")) {
            int end = match[i++];
            while (i < end) {
                int next = annotation(i, tokens.get(i).start(), site, found);
                i = Math.max(next, i + 1);
            }
            return new Group(end + 1, found);
        }
        return new Group(annotation(i, start, site, found), found);
    }

    private int annotation(int i, int start, String site, List<Annotation> found) {
        var name = new StringBuilder();
        i = qualified(i, name);
        if (is(i, "<")) {
            int depth = 0;
            do {
                if (is(i, "<")) depth++;
                if (is(i, ">")) depth--;
                i++;
            } while (depth > 0 && i < tokens.size());
        }
        var arguments = new ArrayList<Argument>();
        int end = i;
        if (is(i, "(") && adjacent(i)) {
            end = match[i] + 1;
            arguments(i + 1, match[i], arguments);
        }
        String type = resolve(name.toString(), start);
        if (type != null) {
            if (site != null) {
                throw file.error(start, "@" + type + " cannot have the use-site target '" + site + "'");
            }
            found.add(new Annotation(type, start, List.copyOf(arguments)));
        }
        return end;
    }

    /** The annotation of leanfran that the name refers to, or null for another one. */
    private String resolve(String name, int start) {
        String simple = name.substring(name.lastIndexOf('.') + 1);
        if (!ANNOTATIONS.contains(simple)) return null;
        if (name.equals(API + simple)) return simple;
        if (name.equals(JAVA_API + simple)) throw javaAnnotation(start, simple);
        if (!name.equals(simple)) return null;
        String full = imports.get(simple);
        if (full != null) return full.equals(API + simple) ? simple : null;
        if (apiStar >= 0) throw file.error(apiStar, "import " + API + simple + " by name instead of '*'");
        if (javaStar >= 0) throw javaAnnotation(javaStar, simple);
        // Without an import, the compiler reports the name or finds a type of the same package.
        if (simple.equals("LeanBlock")) throw file.error(start, "import " + API + simple);
        return null;
    }

    private void arguments(int from, int to, List<Argument> arguments) {
        int start = from;
        for (int i = from; i <= to; i++) {
            if (i < to && match[i] >= 0) {
                i = match[i];
            } else if (i == to || is(i, ",")) {
                if (i > start) {
                    boolean named = name(start) && is(start + 1, "=");
                    arguments.add(new Argument(named ? tokens.get(start).text() : null, named ? start + 2 : start, i));
                }
                start = i + 1;
            }
        }
    }

    /** Reads the declarations of the file, or of the body of the top-level object {@code owner}. */
    private void walk(int from, int to, String owner, Set<String> hidden, List<Annotation> attached) {
        var pending = new ArrayList<Annotation>();
        var modifiers = new HashSet<String>(hidden);
        for (int i = from; i < to;) {
            Token token = tokens.get(i);
            Group group = groups.get(i);
            if (group != null) {
                pending.addAll(group.annotations());
                i = group.end();
                continue;
            }
            if (token.kind() == Lexer.Kind.NAME && MODIFIERS.contains(token.text()) || token.is("fun") && is(i + 1, "interface")) {
                modifiers.add(token.text());
                i++;
                continue;
            }
            if (token.is("context") && is(i + 1, "(")) {
                modifiers.add("context");
                i = match[i + 1] + 1;
                continue;
            }
            if (token.is("fun")) {
                int name = functionName(i + 1, to);
                if (name >= 0) {
                    var marks = List.copyOf(pending);
                    if (marks.stream().noneMatch(a -> a.type().equals("LeanBlock"))) {
                        attached.addAll(marks);
                        if (!marks.isEmpty()) {
                            functions.add(new Function(owner, tokens.get(name).text(), token.start(), marks, i + 1, name,
                                    Set.copyOf(modifiers)));
                        }
                    }
                    pending.clear();
                    modifiers = new HashSet<>(hidden);
                    i = name + 1;
                    continue;
                }
            }
            boolean type = token.is("class") && !is(i - 1, "::") || token.is("interface") || token.is("object");
            if (owner == null && (type || token.is("typealias")) && name(i + 1)) {
                String name = tokens.get(i + 1).text();
                types.add(new Type(name, token.start()));
                if (type) {
                    for (Annotation annotation : pending) {
                        if (!annotation.type().equals("LeanBlock")) continue;
                        attached.add(annotation);
                        blocks.add(new Block(name, annotation));
                    }
                } else {
                    var target = new StringBuilder();
                    if (is(i + 2, "=")) {
                        qualified(i + 3, target);
                        aliases.add(new Alias(name, i + 3));
                    }
                    if (!target.isEmpty() && resolve(target.toString(), token.start()) != null) {
                        throw file.error(token.start(), "@" + target + " cannot be used through a typealias");
                    }
                }
                pending.clear();
                i += 2;
                if (token.is("object")) {
                    int body = objectBody(i, to);
                    if (body >= 0) {
                        walk(body + 1, match[body], name, modifiers.contains("private") ? Set.of("private") : Set.of(), attached);
                        i = match[body] + 1;
                    }
                }
                modifiers = new HashSet<>(hidden);
                continue;
            }
            pending.clear();
            modifiers = new HashSet<>(hidden);
            i = match[i] >= 0 ? match[i] + 1 : i + 1;
        }
    }

    /** The name of the function whose declaration continues at {@code i}, or -1 for an anonymous function. */
    private int functionName(int i, int to) {
        int depth = 0;
        for (; i < to; i++) {
            if (is(i, "<")) depth++;
            else if (is(i, ">")) depth--;
            else if (depth == 0 && is(i, "(")) {
                if (tokens.get(i - 1).name() && !is(i - 1, "fun")) return i - 1;
                // The parentheses of a receiver type.
                i = match[i];
                if (!is(i + 1, ".") && !is(i + 1, "?")) return -1;
            } else if (is(i, "{") || is(i, "=")) {
                return -1;
            }
        }
        return -1;
    }

    private int objectBody(int i, int to) {
        if (is(i, "{")) return i;
        if (!is(i, ":")) return -1;
        for (; i < to; i++) {
            if (is(i, "{")) return i;
            for (String start : List.of("fun", "val", "var", "class", "object", "interface", "typealias", "@")) {
                if (is(i, start)) return -1;
            }
            if (match[i] >= 0) i = match[i];
        }
        return -1;
    }

    /** The value of an argument that is one string literal. */
    LiteralMap literal(Argument argument, String what) {
        return literal(argument.from(), argument.to(), what);
    }

    private LiteralMap literal(int from, int to, String what) {
        if (from >= to) throw file.error(tokens.get(from).start(), "expected a string literal for " + what);
        Token token = tokens.get(from);
        if (token.kind() != Lexer.Kind.STRING) {
            throw file.error(token.start(), "expected a string literal for " + what
                    + ", not a constant or another expression");
        }
        if (token.template() >= 0) {
            throw file.error(token.template(), "the string literal for " + what + " has a template"
                    + "; write $$\"\"\"...\"\"\" to keep '$' as text");
        }
        if (to > from + 1) {
            Token next = tokens.get(from + 1);
            if (is(from + 1, ".") && is(from + 2, "trimIndent")) {
                throw file.error(next.start(), ".trimIndent() is not a constant before language version 2.5; remove it,"
                        + " since leanfran removes the common indentation");
            }
            if (is(from + 1, ".") && is(from + 2, "trimMargin")) {
                throw file.error(next.start(), ".trimMargin() is not supported; leanfran removes the common indentation");
            }
            throw file.error(next.start(), "expected a single string literal for " + what);
        }
        if (token.dollars() != 0 && token.dollars() != 2) {
            throw file.error(token.start(), "expected a string literal for " + what + " with no '$' or '$$' before it");
        }
        return LiteralMap.of(file, token);
    }

    /** The literals of an array argument, by the offsets of their tokens. */
    Map<Integer, String> literals(Argument argument, String what) {
        int open = argument.from();
        if (is(open, "arrayOf")) open++;
        boolean bracket = open == argument.from() ? is(open, "[") : is(open, "(");
        if (!bracket || match[open] + 1 != argument.to()) {
            throw file.error(tokens.get(argument.from()).start(), "expected an array of string literals for " + what);
        }
        var items = new ArrayList<Argument>();
        arguments(open + 1, match[open], items);
        var result = new TreeMap<Integer, String>();
        for (Argument item : items) {
            result.put(tokens.get(item.from()).start(), literal(item, what).value());
        }
        return result;
    }

    /** The arguments by parameter name. */
    Map<String, Argument> named(Annotation annotation, List<String> parameters) {
        var result = new HashMap<String, Argument>();
        int position = 0;
        for (Argument argument : annotation.arguments()) {
            String name = argument.name();
            if (name == null && position < parameters.size()) name = parameters.get(position);
            position++;
            if (!parameters.contains(name) || result.put(name, argument) != null) {
                throw file.error(annotation.start(), "expected the arguments " + String.join(", ", parameters)
                        + " for @" + annotation.type());
            }
        }
        return result;
    }

    /** Whether generated Kotlin can write the names of the path without backquotes. */
    static boolean path(String path) {
        for (String part : path.split("\\.", -1)) {
            if (!plain(part) || Character.isDigit(part.charAt(0)) || part.matches("_+") || part.startsWith("Lf_")
                    || KEYWORDS.contains(part)) return false;
        }
        return true;
    }

    private static final Set<String> KEYWORDS = Set.of("as", "break", "class", "continue", "do", "else", "false", "for",
            "fun", "if", "in", "interface", "is", "null", "object", "package", "return", "super", "this", "throw",
            "true", "try", "typealias", "typeof", "val", "var", "when", "while");
}
