package io.github.conao3.leanfran.kotlin.cli.translate;

import io.github.conao3.leanfran.kotlin.cli.translate.NeutralTree.Effects;
import io.github.conao3.leanfran.kotlin.cli.translate.NeutralTree.Node;
import io.github.conao3.leanfran.kotlin.cli.translate.Operations.Signature;
import java.math.BigInteger;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.function.BiFunction;
import java.util.function.Function;
import java.util.function.Supplier;
import java.util.stream.IntStream;

/**
 * The Lean model of one function. A term is built from the end of the function to its start: the continuation of an
 * expression makes the rest of the function from its value. Each assignment makes a new Lean variable.
 */
final class FunctionModel {
    /** A Lean term. A checked one has the type {@code Kotlin.M}. */
    record Term(String text, boolean checked) {
        String lift(boolean needed) {
            return needed && !checked ? "(_root_.Except.ok " + text + ")" : text;
        }
    }

    /** A Lean value that neither throws nor depends on a later assignment. */
    record Val(String text, Type type) {}

    /** The text is null before the first assignment. */
    private record Var(String text, Type type, String name) {}

    private record Loop(Function<Env, Term> exit, Function<Env, Term> next) {}

    private record Env(Map<String, Var> vars, Function<Val, Term> result, Loop loop) {
        Env with(String symbol, Var value) {
            var copy = new HashMap<>(vars);
            copy.put(symbol, value);
            return new Env(copy, result, loop);
        }
    }

    private interface Next {
        Term then(Val value, Env env);
    }

    private static final int FUEL = 100_000;
    private static final Val UNIT = new Val("()", Type.UNIT);
    private final Translator project;
    private final Translator.Source source;
    private int fresh;
    private int size;
    private boolean recursive;

    FunctionModel(Translator project, Translator.Source source) {
        this.project = project;
        this.source = source;
    }

    private static IllegalArgumentException unsupported(Node node, String what) {
        var at = node.at();
        return new IllegalArgumentException("unsupported Kotlin construct: " + what + (at == null ? "" : " at line " + (at.line() + 1)));
    }

    private static Term pure(String text) {
        return new Term(text, false);
    }

    private static Term checked(String text) {
        return new Term(text, true);
    }

    private static Term thrown(String exception) {
        return checked("(_root_.Except.error _root_.Kotlin.Exc." + exception + ")");
    }

    private Term bind(Term x, String type, Function<String, Term> next) {
        if (!x.checked()) return next.apply(x.text());
        String v = "_v" + fresh++;
        Term rest = next.apply(v);
        if (!rest.checked() && rest.text().equals(v)) return x;
        return checked("(" + x.text() + " >>= fun (" + v + " : " + type + ") => " + rest.lift(true) + ")");
    }

    private static Term choose(String test, Term yes, Term no) {
        boolean checked = yes.checked() || no.checked();
        return new Term("(if " + test + " then " + yes.lift(checked) + " else " + no.lift(checked) + ")", checked);
    }

    private static Term let(String name, String type, String value, Term rest) {
        return new Term("(let " + name + " : " + type + " := " + value + "; " + rest.text() + ")", rest.checked());
    }

    /** The match of an option. */
    private Term option(String value, Function<String, Term> some, Supplier<Term> none) {
        String v = "_v" + fresh++;
        Term yes = some.apply(v);
        Term no = none.get();
        boolean checked = yes.checked() || no.checked();
        return new Term("(match " + value + " with | .some " + v + " => " + yes.lift(checked) + " | .none => "
                + no.lift(checked) + ")", checked);
    }

    /** A name that no other variable of the function has, nor a keyword. */
    private String variable(String name) {
        String base = name.replaceAll("[^A-Za-z0-9_]", "");
        return (base.isEmpty() || Character.isDigit(base.charAt(0)) ? "x" + base : base) + "_" + fresh++;
    }

    private static Val coerce(Node at, Val v, Type to) {
        Type from = v.type();
        if (from.equals(to)) return v;
        if (to.nullable()) {
            if (from.equals(Type.NULL)) return new Val("(_root_.Option.none : " + to.lean() + ")", to);
            if (from.equals(to.required())) return new Val("(_root_.Option.some " + v.text() + ")", to);
        } else if (Type.PROGRESSIONS.containsKey(from.id()) && from.id().replace("Range", "Progression").equals(to.id())
                && !from.nullable()) {
            return new Val(v.text(), to);
        }
        throw unsupported(at, "conversion from " + from + " to " + to);
    }

    /** Assigns the variables from the components of a value. */
    private Term open(List<String> symbols, String value, Env from, Env env, Function<Env, Term> next) {
        var names = new ArrayList<String[]>();
        for (int i = 0; i < symbols.size(); i++) {
            Var old = from.vars().get(symbols.get(i));
            String name = variable(old.name());
            names.add(new String[] {name, old.type().lean(), component(value, i, symbols.size())});
            env = env.with(symbols.get(i), new Var(name, old.type(), old.name()));
        }
        Term term = next.apply(env);
        for (int i = names.size() - 1; i >= 0; i--) term = let(names.get(i)[0], names.get(i)[1], names.get(i)[2], term);
        return term;
    }

    private static String component(String value, int i, int count) {
        if (count == 1) return value;
        return value + ".2".repeat(i) + (i == count - 1 ? "" : ".1");
    }

    private static String tuple(List<String> values) {
        return values.isEmpty() ? "()" : values.size() == 1 ? values.getFirst() : "(" + String.join(", ", values) + ")";
    }

    private static String product(List<String> types) {
        return types.isEmpty() ? "_root_.Unit" : types.size() == 1 ? types.getFirst() : "(" + String.join(" × ", types) + ")";
    }

    private static List<String> values(Node at, List<String> symbols, Env env) {
        var values = new ArrayList<String>();
        for (String symbol : symbols) {
            Var variable = env.vars().get(symbol);
            if (variable.text() == null) throw unsupported(at, "variable " + variable.name() + " without a value on every path");
            values.add(variable.text());
        }
        return values;
    }

    private static List<String> types(List<String> symbols, Env env) {
        return symbols.stream().map(symbol -> env.vars().get(symbol).type().lean()).toList();
    }

    /**
     * An expression with branches, whose rest occurs once. The branches return the assigned variables and the value,
     * which is absent without a type. Only the rest of a branch beside a jump is copied into the branch.
     */
    private Term join(Node node, Type type, Env env, Next k, Function<Next, Term> build) {
        var effects = Effects.of(node);
        if (effects.jumps) {
            return build.apply((v, e) -> k.then(type == null ? UNIT : coerce(node, v, type), e));
        }
        var symbols = effects.writes.stream().filter(env.vars()::containsKey).toList();
        boolean[] reached = new boolean[1];
        Term term = build.apply((v, e) -> {
            reached[0] = true;
            var parts = new ArrayList<>(values(node, symbols, e));
            if (type != null) parts.addFirst(coerce(node, v, type).text());
            return pure(tuple(parts));
        });
        // Every branch throws.
        if (!reached[0]) return checked(term.text());
        if (type == null && symbols.isEmpty() && !term.checked()) return k.then(UNIT, env);
        var types = new ArrayList<>(types(symbols, env));
        if (type != null) types.addFirst(type.lean());
        String product = product(types);
        if (symbols.isEmpty()) return bind(term, product, v -> k.then(type == null ? UNIT : new Val(v, type), env));
        return bind(term, product, value -> {
            String r = "_v" + fresh++;
            String rest = type == null ? r : r + ".2";
            Term body = open(symbols, rest, env, env, e -> k.then(type == null ? UNIT : new Val(r + ".1", type), e));
            return let(r, product, value, body);
        });
    }

    private Term all(List<Node> nodes, Env env, BiFunction<List<Val>, Env, Term> k) {
        return all(nodes, 0, env, List.of(), k);
    }

    private Term all(List<Node> nodes, int i, Env env, List<Val> done, BiFunction<List<Val>, Env, Term> k) {
        if (i == nodes.size()) return k.apply(done, env);
        return expr(nodes.get(i), env, true, (v, e) -> {
            var values = new ArrayList<>(done);
            values.add(v);
            return all(nodes, i + 1, e, values, k);
        });
    }

    private Term expr(Node node, Env env, boolean wanted, Next k) {
        if (++size > 20_000) throw new IllegalArgumentException("function too large");
        return switch (node.kind()) {
            case "literal" -> k.then(literal(node), env);
            case "block" -> block(node.children("stmts"), 0, env, wanted, k);
            case "let" -> declare(node, env, k);
            case "assign" -> assign(node, env, k);
            case "return" -> expr(node.child("e"), env, true, (v, e) -> e.result().apply(v));
            case "break", "continue" -> {
                if (!"0".equals(node.text("depth")) || env.loop() == null) throw unsupported(node, "jump out of an inner loop");
                yield (node.kind().equals("break") ? env.loop().exit() : env.loop().next()).apply(env);
            }
            case "throw" -> raise(node, env);
            case "while", "dowhile" -> whileLoop(node, env, k);
            case "when" -> {
                Type type = wanted && node.flag("used") ? result(node) : null;
                yield join(node, type, env, k, next -> node.child("subject") == null
                        ? branches(node, node.children("branches"), 0, env, type, next)
                        : declare(node.child("subject"), env, (v, e) -> branches(node, node.children("branches"), 0, e, type, next)));
            }
            case "elvis" -> expr(node.child("lhs"), env, true, (v, e) -> {
                if (v.type().equals(Type.NULL)) return expr(node.child("rhs"), e, true, k);
                if (!v.type().nullable()) return k.then(v, e);
                return join(node, Type.parse(node.child("t")), e, k, next ->
                        option(v.text(), x -> next.then(new Val(x, v.type().required()), e),
                                () -> expr(node.child("rhs"), e, true, next)));
            });
            case "safecall" -> expr(node.child("receiver"), env, true, (v, e) -> {
                if (!v.type().nullable() || v.type().equals(Type.NULL)) throw unsupported(node, "safe call of a value of type " + v.type());
                Type type = Type.parse(node.child("t"));
                return join(node, type, e, k, next ->
                        option(v.text(), x -> expr(node.child("selector"),
                                e.with(node.text("subject"), new Var(x, v.type().required(), "it")), true, next),
                                () -> next.then(new Val("()", Type.NULL), e)));
            });
            case "notnull" -> expr(node.child("e"), env, true, (v, e) -> {
                if (v.type().equals(Type.NULL)) return thrown("nullPointer");
                if (!v.type().nullable()) return k.then(v, e);
                return present(v, e, k);
            });
            case "smartcast" -> expr(node.child("e"), env, true, (v, e) -> {
                if (!node.flag("stable")) throw unsupported(node, "smart cast of a value that may change");
                Type to = "class".equals(node.child("to").text("k")) && "kotlin/Nothing".equals(node.child("to").text("id"))
                        ? v.type() : Type.parse(node.child("to"));
                if (to.equals(v.type())) return k.then(v, e);
                if (!to.equals(v.type().required())) throw unsupported(node, "smart cast from " + v.type() + " to " + to);
                return present(v, e, k);
            });
            case "logic" -> logic(node, env, k);
            case "equals" -> all(node.children("args"), env, (values, e) -> k.then(equality(node, values), e));
            case "compare" -> {
                Node call = node.child("call");
                yield invoke(call, env, (signature, values, e) -> {
                    var both = Operations.comparands(signature, values);
                    if (both == null) throw unsupported(node, "comparison of " + values.getFirst().type());
                    return k.then(new Val(Operations.comparison(node.text("op"), both.get(0), both.get(1)), Type.BOOLEAN), e);
                });
            }
            case "concat" -> all(node.children("args"), env, (values, e) -> concat(node, values, 0, null, text -> k.then(text, e)));
            case "get" -> read(node, env, k);
            case "call" -> call(node, env, k);
            case "error" -> throw unsupported(node, "unresolved expression");
            case "unsupported" -> throw unsupported(node, node.text("repr"));
            default -> throw unsupported(node, node.kind());
        };
    }

    /** The type of an expression, which is null when it never has a value. */
    private static Type result(Node node) {
        Type type = Type.parse(node.child("t"));
        return type.equals(Type.NOTHING) ? null : type;
    }

    private Term present(Val v, Env env, Next k) {
        Type type = v.type().required();
        return bind(checked("(_root_.Kotlin.notNull " + v.text() + ")"), type.lean(), x -> k.then(new Val(x, type), env));
    }

    private Term block(List<Node> stmts, int i, Env env, boolean wanted, Next k) {
        if (i == stmts.size()) return k.then(UNIT, env);
        if (stmts.size() == 2 && i == 0 && "<iterator>".equals(stmts.getFirst().text("name"))) return forLoop(stmts, env, k);
        boolean last = i + 1 == stmts.size();
        return expr(stmts.get(i), env, wanted && last, (v, e) -> last ? k.then(v, e) : block(stmts, i + 1, e, wanted, k));
    }

    private static Val literal(Node node) {
        String value = node.text("value");
        if ("Null".equals(node.text("kind"))) return new Val("()", Type.NULL);
        Type type = Type.parse(node.child("t"));
        Type.Num number = type.number();
        if (number != null) {
            var n = new BigInteger(value);
            if (!number.signed()) n = n.mod(BigInteger.ONE.shiftLeft(number.bits()));
            return new Val("(" + n + " : _root_." + number.lean() + ")", type);
        }
        if (type.equals(Type.BOOLEAN)) return new Val("_root_.Bool." + value, type);
        if (!type.equals(Type.STRING)) throw unsupported(node, "literal of type " + type);
        var text = new StringBuilder("\"");
        for (char c : value.toCharArray()) {
            if (c == '"' || c == '\\') text.append('\\').append(c);
            else if (c < 32 || c == 127) text.append(String.format("\\x%02x", (int) c));
            else text.append(c);
        }
        return new Val(text.append('"').toString(), type);
    }

    private Term declare(Node node, Env env, Next k) {
        Type type = Type.parse(node.child("declared"));
        String symbol = node.text("sym");
        String name = node.text("name");
        if (node.child("init") == null) return k.then(UNIT, env.with(symbol, new Var(null, type, name)));
        return expr(node.child("init"), env, true, (v, e) -> store(symbol, name, coerce(node, v, type), e, k));
    }

    private Term store(String symbol, String name, Val value, Env env, Next k) {
        String variable = variable(name);
        return let(variable, value.type().lean(), value.text(),
                k.then(UNIT, env.with(symbol, new Var(variable, value.type(), name))));
    }

    private Term assign(Node node, Env env, Next k) {
        Node callee = node.child("target").child("callee");
        String symbol = callee == null || !"local".equals(callee.text("k")) ? null : callee.text("sym");
        if (symbol == null || !env.vars().containsKey(symbol)) throw unsupported(node, "assignment to a value other than a local variable");
        Var variable = env.vars().get(symbol);
        return expr(node.child("e"), env, true, (v, e) -> store(symbol, variable.name(), coerce(node, v, variable.type()), e, k));
    }

    private Term raise(Node node, Env env) {
        Node e = node.child("e");
        Node callee = e.child("callee");
        String id = callee == null ? null : callee.text("id");
        // The constructors of these classes keep the message and do nothing else.
        if (id == null || "Source".equals(callee.text("origin"))
                || !id.matches("java/(lang|util|io)/(\\w+(?:Exception|Error))\\.\\2")) throw unsupported(node, "exception");
        return all(e.children("args").stream().map(a -> a.child("e")).toList(), env, (values, last) -> thrown("thrown"));
    }

    private Term branches(Node node, List<Node> branches, int i, Env env, Type type, Next k) {
        if (i == branches.size()) return node.flag("used") ? thrown("noWhenBranch") : k.then(UNIT, env);
        Node branch = branches.get(i);
        Node result = branch.child("result");
        if (branch.child("cond").kind().equals("else")) return expr(result, env, type != null, k);
        return expr(branch.child("cond"), env, true, (test, e) -> choose(coerce(node, test, Type.BOOLEAN).text(),
                expr(result, e, type != null, k), branches(node, branches, i + 1, e, type, k)));
    }

    private Term logic(Node node, Env env, Next k) {
        boolean and = switch (node.text("op")) {
            case "AND" -> true;
            case "OR" -> false;
            default -> throw unsupported(node, "operator");
        };
        return expr(node.child("lhs"), env, true, (l, e) -> {
            Term[] right = new Term[1];
            Term term = join(node.child("rhs"), Type.BOOLEAN, e, k, next -> {
                right[0] = expr(node.child("rhs"), e, true, next);
                Term constant = next.then(new Val("_root_.Bool." + !and, Type.BOOLEAN), e);
                if (!Effects.of(node.child("rhs")).jumps && !right[0].checked() && constant.text().equals("_root_.Bool." + !and)) {
                    return pure("(" + l.text() + (and ? " && " : " || ") + right[0].text() + ")");
                }
                return and ? choose(l.text(), right[0], constant) : choose(l.text(), constant, right[0]);
            });
            return term;
        });
    }

    private static Val equality(Node node, List<Val> values) {
        String op = node.text("op");
        if (!op.equals("EQ") && !op.equals("NOT_EQ")) throw unsupported(node, "comparison of identity");
        Val a = values.get(0);
        Val b = values.get(1);
        String text;
        if (a.type().equals(Type.NULL) || b.type().equals(Type.NULL)) {
            Val other = a.type().equals(Type.NULL) ? b : a;
            text = !other.type().nullable() ? "_root_.Bool.false" : other.type().equals(Type.NULL) ? "_root_.Bool.true"
                    : "(_root_.Option.isNone " + other.text() + ")";
        } else {
            if (a.type().nullable()) b = coerce(node, b, a.type());
            else if (b.type().nullable()) a = coerce(node, a, b.type());
            if (!a.type().equals(b.type()) || !a.type().comparable()) throw unsupported(node, "equality of " + a.type() + " and " + b.type());
            text = "(" + a.text() + " == " + b.text() + ")";
        }
        return new Val(op.equals("EQ") ? text : "(!" + text + ")", Type.BOOLEAN);
    }

    private Term concat(Node node, List<Val> values, int i, String done, Function<Val, Term> k) {
        if (i == values.size()) return k.apply(new Val(done == null ? "\"\"" : done, Type.STRING));
        String text = Operations.text(values.get(i));
        if (text == null) throw unsupported(node, "text of a value of type " + values.get(i).type());
        if (done == null) return concat(node, values, i + 1, text, k);
        return bind(checked("(_root_.Kotlin.concat " + done + " " + text + ")"), "_root_.String",
                joined -> concat(node, values, i + 1, joined, k));
    }

    private Term read(Node node, Env env, Next k) {
        Node callee = node.child("callee");
        if ("local".equals(callee.text("k"))) {
            Var variable = env.vars().get(callee.text("sym"));
            if (variable == null || variable.text() == null) throw unsupported(node, "variable without a value");
            return k.then(new Val(variable.text(), variable.type()), env);
        }
        if (!"prop".equals(callee.text("k")) || node.flag("context")) throw unsupported(node, "unresolved name");
        String id = callee.text("id");
        if ("Source".equals(callee.text("origin"))) {
            Node constant = project.constant(id);
            if (constant == null) throw unsupported(node, "property " + id);
            Type type = Type.parse(constant.child("t"));
            var empty = new Env(Map.of(), v -> {
                throw unsupported(node, "property " + id);
            }, null);
            return expr(Node.parse(constant.text("init")), empty, true, (v, e) -> k.then(coerce(node, v, type), env));
        }
        Node receiver = node.child("extension") == null ? node.child("dispatch") : node.child("extension");
        if (receiver == null || receiver.kind().equals("qualifier")) return k.then(property(node, id, null), env);
        return expr(receiver, env, true, (v, e) -> k.then(property(node, id, v), e));
    }

    private static Val property(Node node, String id, Val receiver) {
        var result = Operations.property(id, receiver);
        if (result == null) throw unsupported(node, "property " + id);
        return new Val(result.text(), result.type());
    }

    private interface Invocation {
        Term then(Signature signature, List<Val> values, Env env);
    }

    /** Evaluates the receiver and the arguments in the order of the source, and passes them in that of the parameters. */
    private Term invoke(Node node, Env env, Invocation k) {
        Node callee = node.child("callee");
        if (!node.kind().equals("call") || !"fun".equals(callee.text("k"))) {
            throw unsupported(node, "unresolved call" + (callee == null || callee.text("name") == null ? "" : " of " + callee.text("name")));
        }
        var signature = new Signature(callee.text("id"), Type.erased(callee.child("receiver")),
                callee.children("params").stream().map(Type::erased).toList(), Type.erased(callee.child("returns")));
        if (node.flag("context")) throw unsupported(node, "context parameters");
        String name = signature.id().substring(Math.max(signature.id().lastIndexOf('/'), signature.id().lastIndexOf('.')) + 1);
        if (project.ambiguous(name)) throw unsupported(node, "call of " + name + ", which another function with an unresolved type overloads");
        var nodes = new ArrayList<Node>();
        Node dispatch = node.child("dispatch");
        if (dispatch != null && (dispatch.kind().equals("this") || dispatch.kind().equals("qualifier"))) {
            // An object of the sources, whose initialization the callee checks.
            if (!"Source".equals(callee.text("origin")) || dispatch.text("id") == null
                    || !dispatch.text("id").equals(callee.child("dispatch").text("id"))) throw unsupported(node, "call of " + signature.id());
        } else if (dispatch != null) {
            nodes.add(dispatch);
        }
        if (node.child("extension") != null) nodes.add(node.child("extension"));
        int receivers = nodes.size();
        int count = signature.params().size();
        int[] order = new int[node.children("args").size()];
        for (int i = 0; i < order.length; i++) {
            Node argument = node.children("args").get(i);
            order[i] = Integer.parseInt(argument.text("param"));
            nodes.add(argument.child("e"));
        }
        if (order.length < count) throw unsupported(node, "omitted default argument of " + signature.id());
        if (!Arrays.equals(Arrays.stream(order).sorted().toArray(), IntStream.range(0, count).toArray())) {
            throw unsupported(node, "arguments of " + signature.id());
        }
        // Kotlin evaluates the left operand of `in` first, but the tree has the call of the right one.
        if (name.equals("contains") && nodes.stream().anyMatch(n -> !Effects.of(n).writes.isEmpty())) {
            throw unsupported(node, "assignment in an operand of " + signature.id());
        }
        return all(nodes, env, (values, e) -> {
            var sorted = new ArrayList<>(values);
            for (int i = 0; i < order.length; i++) sorted.set(receivers + order[i], values.get(receivers + i));
            return k.then(signature, sorted, e);
        });
    }

    private Term call(Node node, Env env, Next k) {
        Node callee = node.child("callee");
        String id = callee.text("id");
        if ("Source".equals(callee.text("origin"))) return invoke(node, env, (signature, values, e) -> own(node, values, e, k));
        if ("kotlin/collections/listOf".equals(id) && node.children("args").size() == 1
                && node.children("args").getFirst().child("e").kind().equals("vararg")) {
            Type type = Type.parse(node.child("t"));
            return all(node.children("args").getFirst().child("e").children("args"), env, (values, e) -> k.then(new Val("(["
                    + String.join(", ", values.stream().map(v -> coerce(node, v, type.args().getFirst()).text()).toList())
                    + "] : " + type.lean() + ")", type), e));
        }
        return invoke(node, env, (signature, values, e) -> {
            boolean constant = id.endsWith("List") && values.isEmpty();
            if (id.equals("kotlin/collections/listOf") && !values.isEmpty()) {
                Type type = Type.parse(node.child("t"));
                if (!signature.params().equals(List.of("*"))) throw unsupported(node, "call of " + id);
                return k.then(new Val("([" + coerce(node, values.getFirst(), type.args().getFirst()).text() + "] : " + type.lean() + ")", type), e);
            }
            Type expected = constant || id.equals("kotlin/collections/plus") ? Type.parse(node.child("t")) : null;
            var result = Operations.call(signature, values, expected);
            if (result == null) throw unsupported(node, "call of " + signature.id());
            return bind(new Term(result.text(), result.checked()), result.type().lean(), x -> k.then(new Val(x, result.type()), e));
        });
    }

    private Term own(Node node, List<Val> values, Env env, Next k) {
        var target = project.resolve(node.child("callee"));
        if (target == null) throw unsupported(node, "call of " + node.child("callee").text("id"));
        boolean checked = target == source || project.call(source, target).checked();
        if (target.natural()) throw unsupported(node, "call of " + target.id() + ", which has a @Nat parameter");
        var types = target.types();
        var texts = new ArrayList<String>();
        for (int i = 0; i < values.size(); i++) texts.add(coerce(node, values.get(i), types.get(i)).text());
        Type type = Type.parse(target.node().child("returns"));
        String name = "_root_." + target.model();
        if (target == source) {
            recursive = true;
            // The function under definition is not in the root namespace yet.
            name = target.model() + ".fuel _fuel";
        }
        String text = texts.isEmpty() && target != source ? name : "(" + name + (texts.isEmpty() ? "" : " ") + String.join(" ", texts) + ")";
        return bind(new Term(text, checked), type.lean(), x -> k.then(new Val(x, type), env));
    }

    /** A loop. Its result is the assigned variables, or the result of the function when the body returns one. */
    private Term loop(Node node, Env env, Effects effects, Next k, Function<Env, Function<Env, Term>> next,
            BiFunction<Env, String, Term> body, Function<String[], String> call) {
        var symbols = effects.writes.stream().filter(env.vars()::containsKey).toList();
        var initial = tuple(values(node, symbols, env));
        String state = product(types(symbols, env));
        Type returned = Type.parse(source.node().child("returns"));
        String result = effects.returns ? "(_root_.Sum " + state + " " + returned.lean() + ")" : state;
        String s = "_v" + fresh++;
        Function<Env, String> pack = e -> tuple(values(node, symbols, e));
        Function<String, String> done = text -> effects.returns ? "(_root_.Sum.inl " + text + ")" : text;
        Function<Env, Term> exit = e -> pure("(_root_.Sum.inr " + done.apply(pack.apply(e)) + ")");
        Function<Env, Term> again = e -> pure("(_root_.Sum.inl " + pack.apply(e) + ")");
        Function<Val, Term> leave = v -> pure("(_root_.Sum.inr (_root_.Sum.inr " + coerce(node, v, returned).text() + "))");
        var outer = new Env(env.vars(), leave, null);
        Term step = open(symbols, s, env, outer, e -> {
            Function<Env, Term> continued = next == null ? again : next.apply(e);
            var inner = new Env(e.vars(), leave, new Loop(exit, continued));
            return body.apply(inner, s);
        });
        String finish = "(fun (" + s + " : " + state + ") => " + done.apply(s) + ")";
        String text = call.apply(new String[] {s, state, step.lift(true), finish, initial});
        return bind(checked("(" + text + " : _root_.Kotlin.M " + result + ")"), result, r -> {
            Function<String, Term> rest = value -> open(symbols, value, env, env, e -> k.then(UNIT, e));
            if (!effects.returns) return rest.apply(r);
            String left = "_v" + fresh++;
            String right = "_v" + fresh++;
            Term a = rest.apply(left);
            Term b = env.result().apply(new Val(right, returned));
            boolean checked = a.checked() || b.checked();
            return new Term("(match " + r + " with | .inl " + left + " => " + a.lift(checked) + " | .inr " + right + " => "
                    + b.lift(checked) + ")", checked);
        });
    }

    private Term whileLoop(Node node, Env env, Next k) {
        Node cond = node.child("cond");
        Node body = node.child("body");
        boolean first = node.kind().equals("while");
        // The condition may use the variables of the body, so it follows `continue` with the environment there.
        Function<Env, Function<Env, Term>> test = first ? null : ignored -> e -> expr(cond, e, true, (v, last) ->
                choose(v.text(), again(node, env, last), last.loop().exit().apply(last)));
        return loop(node, env, Effects.of(node), k, test, (e, s) -> first
                ? expr(cond, e, true, (v, in) -> choose(v.text(),
                        expr(body, in, false, (u, last) -> last.loop().next().apply(last)), in.loop().exit().apply(in)))
                : expr(body, e, false, (u, last) -> last.loop().next().apply(last)),
                p -> "_root_.Kotlin.loop (fun (" + p[0] + " : " + p[1] + ") => " + p[2] + ") " + FUEL + " " + p[4]);
    }

    private static Term again(Node node, Env outer, Env env) {
        var symbols = Effects.of(node).writes.stream().filter(outer.vars()::containsKey).toList();
        return pure("(_root_.Sum.inl " + tuple(values(node, symbols, env)) + ")");
    }

    /** The compiler turns {@code for} into a loop over an iterator. */
    private Term forLoop(List<Node> stmts, Env env, Next k) {
        Node init = stmts.get(0).child("init");
        Node loop = stmts.get(1);
        String iterator = stmts.get(0).text("sym");
        var body = loop.kind().equals("while") ? loop.child("body").children("stmts") : List.<Node>of();
        if (init == null || body.isEmpty() || !step(init, ".iterator") || !step(loop.child("cond"), ".hasNext")
                || !uses(loop.child("cond"), iterator) || !body.getFirst().kind().equals("let")
                || !step(body.getFirst().child("init"), ".next") || !uses(body.getFirst().child("init"), iterator)) {
            throw unsupported(stmts.getFirst(), "iteration");
        }
        return expr(init.child("dispatch"), env, true, (range, e) -> {
            String progression = range.type().nullable() ? null : Type.PROGRESSIONS.get(range.type().id());
            Type element = progression != null ? Type.simple(progression)
                    : range.type().is("kotlin/collections/List") ? range.type().args().getFirst() : null;
            String owner = init.child("callee").text("id");
            if (element == null || !Type.PROGRESSIONS.containsKey(owner.substring(0, owner.length() - ".iterator".length()))
                    && !owner.equals("kotlin/collections/List.iterator")) throw unsupported(init, "iteration over " + range.type());
            String x = "_v" + fresh++;
            Node item = body.getFirst();
            return loop(loop, e, Effects.of(loop), k, null, (in, s) -> store(item.text("sym"), item.text("name"),
                    coerce(item, new Val(x, element), Type.parse(item.child("declared"))), in,
                    (u, last) -> block(body, 1, last, false, (v, end) -> end.loop().next().apply(end))),
                    p -> {
                        String step = "(fun (" + x + " : " + element.lean() + ") (" + p[0] + " : " + p[1] + ") => " + p[2] + ") " + p[3];
                        return progression == null ? "_root_.Kotlin.forList " + step + " " + range.text() + " " + p[4]
                                : "_root_.Kotlin.forProgression " + Operations.ofInt(element) + " " + step + " " + range.text() + " " + p[4];
                    });
        });
    }

    private static boolean step(Node node, String suffix) {
        return node != null && node.kind().equals("call") && "fun".equals(node.child("callee").text("k"))
                && !"Source".equals(node.child("callee").text("origin")) && node.child("callee").text("id").startsWith("kotlin/")
                && node.child("callee").text("id").endsWith(suffix) && node.child("dispatch") != null;
    }

    private static boolean uses(Node node, String symbol) {
        Node callee = node.child("dispatch").child("callee");
        return callee != null && symbol.equals(callee.text("sym"));
    }

    Translator.Definition translate(Map<?, ?> contract) {
        Node node = source.node();
        for (String flag : List.of("suspend", "external", "context", "generic")) {
            if (node.flag(flag)) throw unsupported(node, flag + " function");
        }
        if (node.text("body") == null) throw unsupported(node, "function without a body");
        var vars = new HashMap<String, Var>();
        var params = new ArrayList<String>();
        var names = new ArrayList<String>();
        var all = new ArrayList<Node>();
        var conversions = new ArrayList<String[]>();
        if (node.child("receiver") != null) all.add(node.child("receiver"));
        for (Node param : node.children("params")) {
            if (param.flag("vararg")) throw unsupported(node, "vararg parameter");
            all.add(param);
        }
        for (Node param : all) {
            String name = param.text("name") == null ? "self" : param.text("name");
            Type type = Type.parse(param.child("t"));
            String variable = variable(name);
            vars.put(param.text("sym"), new Var(variable, type, name));
            if (Type.nestedNat(param.child("t"))) throw unsupported(node, "@Nat inside of a type");
            if (param.child("t").flag("nat")) {
                if (!type.equals(Type.INT) && !type.is("kotlin/Long") && !type.equals(Type.BIG)) {
                    throw unsupported(node, "@Nat parameter of type " + type);
                }
                // The obligation is for every natural number, and the function computes with its own type.
                String natural = variable(name);
                conversions.add(new String[] {variable, type.lean(), "(" + type.lean() + ".ofNat " + natural + ")"});
                params.add("(" + natural + " : _root_.Nat)");
                names.add(natural);
                continue;
            }
            params.add("(" + variable + " : " + type.lean() + ")");
            names.add(variable);
        }
        Type result = Type.parse(node.child("returns"));
        if (result.equals(Type.NOTHING)) throw unsupported(node, "function that never returns");
        var env = new Env(vars, v -> pure(coerce(node, v, result).text()), null);
        Term body = expr(Node.parse(node.text("body")), env, false,
                // Only a function of Unit reaches its end.
                (v, e) -> result.equals(Type.UNIT) ? e.result().apply(UNIT) : thrown("exhausted"));

        for (int i = conversions.size() - 1; i >= 0; i--) {
            body = let(conversions.get(i)[0], conversions.get(i)[1], conversions.get(i)[2], body);
        }
        boolean checked = body.checked() || recursive;
        String model = source.model();
        String signature = params.isEmpty() ? "" : " " + String.join(" ", params);
        String arguments = names.isEmpty() ? "" : " " + String.join(" ", names);
        String type = checked ? "_root_.Kotlin.M " + result.lean() : result.lean();
        String code = body.lift(checked);
        var text = new StringBuilder();
        if (recursive) {
            text.append("def ").append(model).append(".fuel (_n : _root_.Nat)").append(signature).append(" : ").append(type)
                    .append(" :=\n  match _n with\n  | 0 => ").append(thrown("exhausted").text())
                    .append("\n  | _fuel + 1 => ").append(code).append("\n\n");
            code = "_root_." + model + ".fuel " + FUEL + arguments;
        }
        text.append("def ").append(model).append(signature).append(" : ").append(type).append(" :=\n  ").append(code).append("\n\n");
        if (contract != null) obligations(text, contract, signature, arguments, checked, result.lean());
        return new Translator.Definition(text.toString(), checked);
    }

    private void obligations(StringBuilder text, Map<?, ?> contract, String signature, String arguments, boolean checked,
            String result) {
        String model = source.model();
        String head = signature.isEmpty() ? "" : "∀" + signature + ", ";
        String requires = (String) contract.get("requires");
        if (!requires.isEmpty()) head += "(_root_." + requires + arguments + ") = _root_.Bool.true → ";
        String call = "(_root_." + model + arguments + ")";
        String refines = (String) contract.get("refines");
        if (!refines.isEmpty()) {
            // Without the type, Lean would lift the conversion of the natural number of a spec into the monad.
            String spec = "(_root_." + refines + arguments + ")";
            text.append("def ").append(model).append(".obligation.refines : Prop :=\n  ").append(head).append(call).append(" = ")
                    .append(checked ? "(_root_.Except.ok (" + spec + " : " + result + "))" : spec).append("\n\n");
        }
        for (Object item : (List<?>) contract.get("ensures")) {
            var ensure = (Map<?, ?>) item;
            String post = "(_root_." + ensure.get("pred") + arguments + ")";
            text.append("def ").append(model).append(".obligation.").append(ensure.get("label")).append(" : Prop :=\n  ").append(head)
                    .append(checked ? "_root_.Kotlin.Ensures " + call + " " + post : post + " " + call + " = _root_.Bool.true")
                    .append("\n\n");
        }
    }
}
