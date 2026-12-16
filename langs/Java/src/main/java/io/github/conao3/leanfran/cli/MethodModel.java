package io.github.conao3.leanfran.cli;

import static io.github.conao3.leanfran.cli.Translation.*;

import com.sun.source.tree.*;
import com.sun.source.util.TreePath;
import com.sun.source.util.TreeScanner;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.TreeMap;
import java.util.function.Function;
import java.util.function.Supplier;
import javax.lang.model.element.*;
import javax.lang.model.type.TypeMirror;

/** Expression lowering preserves Java evaluation order, including lazy branches and exceptional exits. */
final class MethodModel {
    private final Translation project;
    private final Source source;
    private final String id;
    private final String result;
    private final Map<String, String> projections = new HashMap<>();
    private int fresh;
    private int complexity;
    private boolean recursive;
    private boolean guarded;

    MethodModel(Translation project, Source source) {
        this.project = project;
        this.source = source;
        id = id(source.element());
        result = project.type(source.element().getReturnType());
    }

    private record Term(String text, boolean checked) {
        String lift(boolean needed) {
            return needed && !checked ? "(Except.ok " + text + ")" : text;
        }
    }

    private static Term pure(String s) {
        return new Term(s, false);
    }

    private static Term checked(String s) {
        return new Term(s, true);
    }

    private Term bind(Term x, Function<String, Term> next) {
        if (!x.checked()) return next.apply(x.text());
        String v = "_v" + fresh++;
        return checked("(" + x.text() + " >>= fun " + v + " => " + next.apply(v).lift(true) + ")");
    }

    private Term args(List<? extends ExpressionTree> xs, int i, List<String> values, Function<List<String>, Term> f) {
        if (i == xs.size()) return f.apply(values);
        return bind(expr(xs.get(i)), value -> {
            values.add(value);
            return args(xs, i + 1, values, f);
        });
    }

    private static Term cond(String test, Term yes, Term no) {
        boolean checked = yes.checked() || no.checked();
        return new Term("(if " + test + " then " + yes.lift(checked) + " else " + no.lift(checked) + ")", checked);
    }

    private static String local(Object name) {
        return "«j_" + name + "»";
    }

    private static String apply(String f, List<String> args) {
        return "(" + f + " " + String.join(" ", args) + ")";
    }

    private TreePath path(Tree t) {
        return TreePath.getPath(source.path(), t);
    }

    private Element element(Tree t) {
        return project.trees.getElement(path(t));
    }

    private TypeMirror mirror(Tree t) {
        return project.trees.getTypeMirror(path(t));
    }

    private String type(Tree t) {
        return project.type(mirror(t));
    }

    private static IllegalArgumentException unsupported(Object what) {
        return new IllegalArgumentException("unsupported Java construct: " + what);
    }

    private static boolean fixed(String t) {
        return Set.of("Int8", "Int16", "Int32", "Int64").contains(t);
    }

    private static String cast(String s, String from, String to) {
        if (from.equals(to)) return s;
        if ((fixed(from) && (fixed(to) || to.equals("Int") || to.startsWith("Float")))
                || from.equals("Float32") && to.equals("Float")) return "(" + from + ".to" + to + " " + s + ")";
        throw unsupported("conversion from " + from + " to " + to);
    }

    private Term convert(ExpressionTree expression, String to) {
        String from = type(expression);
        return bind(expr(expression), v -> pure(cast(v, from, to)));
    }

    private static String literal(Object value) {
        if (value instanceof String s) {
            if (s.codePoints().anyMatch(c -> c >= 0xd800 && c <= 0xdfff)) throw unsupported("unpaired surrogate");
            return "\"" + s.replace("\\", "\\\\").replace("\"", "\\\"")
                    .replace("\n", "\\n").replace("\r", "\\r").replace("\t", "\\t") + "\"";
        }
        if (value instanceof Boolean b) return b.toString();
        if (value instanceof Double d) return "(Float.ofBits " + Long.toUnsignedString(Double.doubleToRawLongBits(d)) + ")";
        if (value instanceof Float f) return "(Float32.ofBits " + Integer.toUnsignedString(Float.floatToRawIntBits(f)) + ")";
        String t = switch (value) {
            case Byte b -> "Int8";
            case Short s -> "Int16";
            case Integer i -> "Int32";
            case Long l -> "Int64";
            default -> throw unsupported("literal " + value);
        };
        return "(" + value + " : " + t + ")";
    }

    private Term read(Tree t) {
        if (!(element(t) instanceof VariableElement v)) throw unsupported(t);
        return switch (v.getKind()) {
            case LOCAL_VARIABLE, PARAMETER, BINDING_VARIABLE -> pure(local(v.getSimpleName()));
            case ENUM_CONSTANT -> {
                String key = v.getEnclosingElement() + "." + v.getSimpleName();
                if (key.equals(Contracts.API + "LeanUnit.INSTANCE")) yield pure("()");
                if (!project.variants.containsKey(key)) throw unsupported(t);
                yield pure(project.variants.get(key).ctor());
            }
            case FIELD -> {
                if (t instanceof MemberSelectTree s && !(element(s.getExpression()) instanceof TypeElement)) throw unsupported(t);
                if (v.getEnclosingElement().toString().equals("java.math.BigInteger")) {
                    yield pure(switch (v.getSimpleName().toString()) {
                        case "ZERO" -> "(0 : Int)";
                        case "ONE" -> "(1 : Int)";
                        case "TWO" -> "(2 : Int)";
                        case "TEN" -> "(10 : Int)";
                        default -> throw unsupported(t);
                    });
                }
                if (!v.getEnclosingElement().toString().startsWith("java.lang.") || v.getConstantValue() == null) {
                    throw unsupported(t);
                }
                yield pure(literal(v.getConstantValue()));
            }
            default -> throw unsupported(t);
        };
    }

    private static String promote(String a, String b) {
        if (fixed(a) && fixed(b)) return a.equals("Int64") || b.equals("Int64") ? "Int64" : "Int32";
        if (a.equals("Float") || b.equals("Float")) return "Float";
        if (a.equals("Float32") || b.equals("Float32")) return "Float32";
        if (a.equals(b)) return a;
        throw unsupported("promotion " + a + ", " + b);
    }

    private Term binary(Tree.Kind op, ExpressionTree left, ExpressionTree right) {
        String a = type(left), b = type(right);
        if (op == Tree.Kind.CONDITIONAL_AND || op == Tree.Kind.CONDITIONAL_OR) {
            return bind(expr(left), x -> op == Tree.Kind.CONDITIONAL_AND
                    ? cond(x, expr(right), pure("false")) : cond(x, pure("true"), expr(right)));
        }
        if (op == Tree.Kind.PLUS && (a.equals("String") || b.equals("String"))) {
            return bind(expr(left), x -> bind(expr(right), y ->
                    checked("(Java.concat " + stringify(a, x) + " " + stringify(b, y) + ")")));
        }
        if ((op == Tree.Kind.EQUAL_TO || op == Tree.Kind.NOT_EQUAL_TO)
                && !mirror(left).getKind().isPrimitive() && !mirror(right).getKind().isPrimitive()
                && (element(left) == null || element(left).getKind() != ElementKind.ENUM_CONSTANT)
                && (element(right) == null || element(right).getKind() != ElementKind.ENUM_CONSTANT)) {
            throw unsupported("reference identity");
        }
        boolean shift = op == Tree.Kind.LEFT_SHIFT || op == Tree.Kind.RIGHT_SHIFT || op == Tree.Kind.UNSIGNED_RIGHT_SHIFT;
        String t = shift ? (a.equals("Int64") ? "Int64" : "Int32") : promote(a, b);
        return bind(convert(left, t), x -> bind(convert(right, t), y -> {
            if (shift || fixed(t) && (op == Tree.Kind.DIVIDE || op == Tree.Kind.REMAINDER)) {
                String fn = switch (op) {
                    case LEFT_SHIFT -> "shl";
                    case RIGHT_SHIFT -> "shr";
                    case UNSIGNED_RIGHT_SHIFT -> "ushr";
                    case DIVIDE -> "div";
                    default -> "rem";
                };
                return new Term("(Java.I" + t.substring(3) + "." + fn + " " + x + " " + y + ")", !shift);
            }
            String symbol = switch (op) {
                case PLUS -> "+";
                case MINUS -> "-";
                case MULTIPLY -> "*";
                case DIVIDE -> "/";
                case AND -> t.equals("Bool") ? "&&" : "&&&";
                case OR -> t.equals("Bool") ? "||" : "|||";
                case XOR -> t.equals("Bool") ? "!=" : "^^^";
                case EQUAL_TO -> "==";
                case NOT_EQUAL_TO -> "!=";
                case LESS_THAN -> "<";
                case LESS_THAN_EQUAL -> "≤";
                case GREATER_THAN -> ">";
                case GREATER_THAN_EQUAL -> "≥";
                default -> throw unsupported(op);
            };
            String term = "(" + x + " " + symbol + " " + y + ")";
            return pure(Set.of("<", "≤", ">", "≥").contains(symbol) ? "(decide " + term + ")" : term);
        }));
    }

    private static String stringify(String t, String value) {
        if (t.equals("String")) return value;
        if (fixed(t) || t.equals("Bool") || t.equals("Int")) return "(toString " + value + ")";
        throw unsupported("string conversion of " + t);
    }

    private Term expr(ExpressionTree expression) {
        if (++complexity > 12000) throw unsupported("method too large");
        return switch (expression) {
            case LiteralTree lit -> pure(literal(lit.getValue()));
            case ParenthesizedTree p -> expr(p.getExpression());
            case IdentifierTree i -> read(i);
            case MemberSelectTree s -> read(s);
            case TypeCastTree c -> convert(c.getExpression(), type(c));
            case BinaryTree b -> binary(b.getKind(), b.getLeftOperand(), b.getRightOperand());
            case UnaryTree u -> bind(convert(u.getExpression(), type(u)), x -> switch (u.getKind()) {
                case LOGICAL_COMPLEMENT -> pure("(!" + x + ")");
                case BITWISE_COMPLEMENT -> pure("(~~~" + x + ")");
                case UNARY_MINUS -> pure("(-" + x + ")");
                case UNARY_PLUS -> pure(x);
                default -> throw unsupported(u);
            });
            case MethodInvocationTree call -> invoke(call);
            case NewClassTree n -> construct(n);
            case ConditionalExpressionTree c -> choose(c.getCondition(),
                    () -> convert(c.getTrueExpression(), type(c)), () -> convert(c.getFalseExpression(), type(c)));
            case InstanceOfTree test -> choose(test, () -> pure("true"), () -> pure("false"));
            case SwitchExpressionTree s -> selection(s.getExpression(), s.getCases(), null, type(s), false);
            default -> throw unsupported(expression.getKind());
        };
    }

    private Term construct(NewClassTree n) {
        if (n.getClassBody() != null || n.getEnclosingExpression() != null) throw unsupported(n);
        String name = raw(mirror(n));
        String ctor = switch (name) {
            case Contracts.API + "Pair" -> "Prod.mk";
            case Contracts.API + "Except.Ok" -> "Except.ok";
            case Contracts.API + "Except.Err" -> "Except.error";
            default -> {
                Variant v = project.variants.get(name);
                if (v == null || v.proofs()) throw unsupported("constructor " + name);
                yield v.ctor();
            }
        };
        return args(n.getArguments(), 0, new ArrayList<>(), values -> pure(apply(ctor, values)));
    }

    private Term invoke(MethodInvocationTree call) {
        if (!(element(call) instanceof ExecutableElement target)) throw unsupported(call);
        String owner = target.getEnclosingElement().toString();
        String name = target.getSimpleName().toString();
        var xs = call.getArguments();
        ExpressionTree receiver = call.getMethodSelect() instanceof MemberSelectTree m ? m.getExpression() : null;
        if (target.getModifiers().contains(Modifier.STATIC)) {
            if (receiver != null && !(element(receiver) instanceof TypeElement)) throw unsupported(call);
            return args(xs, 0, new ArrayList<>(), values -> {
                String callee = id(target);
                if (owner.equals("java.math.BigInteger") && name.equals("valueOf") && xs.size() == 1) {
                    return pure(cast(values.getFirst(), type(xs.getFirst()), "Int"));
                }
                if (owner.equals("java.util.Optional")) {
                    if (name.equals("empty")) return pure("none");
                    if (name.equals("of")) return pure(apply("some", values));
                }
                if (owner.equals("java.util.List") && name.equals("of")) return pure("[" + String.join(", ", values) + "]");
                if (project.specs.containsKey(callee)) return pure(apply("_root_." + project.specs.get(callee), values));
                if (!project.methods.containsKey(callee)) throw unsupported("call to " + callee);
                for (int i = 0; i < xs.size(); i++) {
                    var param = target.getParameters().get(i);
                    if (natural(param.asType())) throw unsupported("call to a narrowed parameter");
                    values.set(i, cast(values.get(i), type(xs.get(i)), project.type(param.asType())));
                }
                if (callee.equals(id)) {
                    if (!guarded) throw unsupported("unguarded recursion");
                    recursive = true;
                    return checked(apply(model(id) + ".fuel _fuel", values));
                }
                return new Term(apply(model(callee), values), project.call(id, callee).checked());
            });
        }
        if (receiver == null) throw unsupported(call);
        return bind(expr(receiver), r -> args(xs, 0, new ArrayList<>(), values -> {
            String x = values.isEmpty() ? "" : values.getFirst();
            if (owner.equals("java.math.BigInteger")) {
                return switch (name) {
                    case "add", "subtract", "multiply" -> pure("(" + r
                            + (name.equals("add") ? " + " : name.equals("subtract") ? " - " : " * ") + x + ")");
                    case "divide", "remainder" -> checked("(Java." + (name.equals("divide") ? "div" : "rem")
                            + " " + r + " " + x + ")");
                    case "negate" -> pure("(-" + r + ")");
                    case "abs" -> pure("(Int.ofNat (Int.natAbs " + r + "))");
                    case "compareTo" -> pure("(Java.compare " + r + " " + x + ")");
                    case "signum" -> pure("(Java.compare " + r + " 0)");
                    case "equals" -> pure("(" + r + " == " + x + ")");
                    default -> throw unsupported(call);
                };
            }
            if (owner.equals("java.lang.String")) {
                return switch (name) {
                    case "length" -> pure("(Java.length " + r + ")");
                    case "isEmpty" -> pure("(String.isEmpty " + r + ")");
                    case "equals" -> pure("(" + r + " == " + x + ")");
                    case "concat" -> checked("(Java.concat " + r + " " + x + ")");
                    case "substring" -> checked("(Java.substring " + r + " " + x + " "
                            + (xs.size() == 2 ? values.getLast() : "(Java.length " + r + ")") + ")");
                    default -> throw unsupported(call);
                };
            }
            if (owner.equals("java.util.List")) {
                return switch (name) {
                    case "size" -> pure("(Int32.ofNat (List.length " + r + "))");
                    case "isEmpty" -> pure("(List.isEmpty " + r + ")");
                    case "get" -> checked("(Java.get " + r + " " + x + ")");
                    default -> throw unsupported(call);
                };
            }
            if (owner.equals("java.util.Optional")) {
                return switch (name) {
                    case "isPresent" -> pure("(Option.isSome " + r + ")");
                    case "isEmpty" -> pure("(Option.isNone " + r + ")");
                    case "get" -> checked("(Java.present " + r + ")");
                    case "orElse" -> pure("(Option.getD " + r + " " + x + ")");
                    default -> throw unsupported(call);
                };
            }
            if (!xs.isEmpty()) throw unsupported(call);
            if (owner.equals(Contracts.API + "Pair") && Set.of("fst", "snd").contains(name)) {
                return pure("(Prod." + name + " " + r + ")");
            }
            String binding = projections.get(r + "." + name);
            if (binding != null) return pure(binding);
            var variant = project.variants.get(owner);
            if (variant != null && variant.names().containsKey(name)) {
                String field = variant.proofs() && name.equals("value") ? "val" : (String) variant.names().get(name);
                return pure("(" + r + ".«" + field + "»)");
            }
            throw unsupported(call);
        }));
    }

    private record Arm(String pattern, Term body) {}

    private Term match(String value, List<Arm> arms) {
        boolean checked = arms.stream().anyMatch(a -> a.body().checked());
        var text = new StringBuilder("(match ").append(value).append(" with");
        for (var a : arms) text.append(" | ").append(a.pattern()).append(" => ").append(a.body().lift(checked));
        return new Term(text.append(")").toString(), checked);
    }

    private Arm pattern(BindingPatternTree binding, Supplier<Term> branch) {
        var variable = binding.getVariable();
        String owner = raw(mirror(variable.getType()));
        var v = switch (owner) {
            case Contracts.API + "Except.Ok" -> new Variant("Except.ok", false, List.of("value"), Map.of());
            case Contracts.API + "Except.Err" -> new Variant("Except.error", false, List.of("error"), Map.of());
            default -> project.variants.get(owner);
        };
        if (v == null || v.proofs()) throw unsupported(binding);
        var names = new ArrayList<String>();
        String var = local(variable.getName());
        var saved = new HashMap<>(projections);
        for (Object field : v.fields()) {
            String n = "_field" + fresh++;
            projections.put(var + "." + field, n);
            names.add(n);
        }
        var body = branch.get();
        projections.clear();
        projections.putAll(saved);
        return new Arm(var + "@" + apply(v.ctor(), names), body);
    }

    private Term choose(ExpressionTree condition, Supplier<Term> yes, Supplier<Term> no) {
        guarded = true;
        if (condition instanceof ParenthesizedTree p) return choose(p.getExpression(), yes, no);
        if (condition instanceof InstanceOfTree i && i.getPattern() instanceof BindingPatternTree b) {
            return bind(expr(i.getExpression()), x -> match(x, List.of(pattern(b, yes), new Arm("_", no.get()))));
        }
        return bind(expr(condition), test -> cond(test, yes.get(), no.get()));
    }

    private Term selection(ExpressionTree selector, List<? extends CaseTree> cases, Supplier<Term> rest,
            String expected, boolean inLoop) {
        return bind(expr(selector), value -> {
            var arms = new ArrayList<Arm>();
            boolean hasDefault = false;
            for (var c : cases) {
                if (c.getGuard() != null || c.getCaseKind() != CaseTree.CaseKind.RULE) throw unsupported(c);
                Supplier<Term> arm = () -> switch (c.getBody()) {
                    case ExpressionTree e -> convert(e, expected);
                    case StatementTree s -> statement(s, rest, inLoop);
                    default -> throw unsupported(c);
                };
                for (var label : c.getLabels()) {
                    switch (label) {
                        case DefaultCaseLabelTree d -> {
                            hasDefault = true;
                            arms.add(new Arm("_", arm.get()));
                        }
                        case ConstantCaseLabelTree k -> {
                            var e = k.getConstantExpression();
                            String p = e instanceof LiteralTree lit && lit.getValue() instanceof Number
                                    ? lit.getValue().toString() : expr(e).text();
                            arms.add(new Arm(p, arm.get()));
                        }
                        case PatternCaseLabelTree p when p.getPattern() instanceof BindingPatternTree b ->
                                arms.add(pattern(b, arm));
                        default -> throw unsupported(label);
                    }
                }
            }
            if (!hasDefault && rest != null && (fixed(type(selector)) || type(selector).equals("String"))) {
                arms.add(new Arm("_", rest.get()));
            }
            return match(value, arms);
        });
    }

    private static String writeName(ExpressionTree lhs) {
        if (!(lhs instanceof IdentifierTree identifier)) throw unsupported("non-local assignment");
        return local(identifier.getName());
    }

    private Term let(String name, String type, Term value, Supplier<Term> rest) {
        return bind(value, s -> {
            Term next = rest.get();
            return new Term("(let " + name + " : " + type + " := " + s + "; " + next.text() + ")", next.checked());
        });
    }

    private Term update(ExpressionTree op, Supplier<Term> next) {
        ExpressionTree lhs = switch (op) {
            case AssignmentTree a -> a.getVariable();
            case CompoundAssignmentTree a -> a.getVariable();
            case UnaryTree u -> u.getExpression();
            default -> throw unsupported(op);
        };
        if (!Set.of(ElementKind.LOCAL_VARIABLE, ElementKind.PARAMETER).contains(element(lhs).getKind())) {
            throw unsupported("mutation of non-local state");
        }
        String name = writeName(lhs);
        String t = type(lhs);
        Term value;
        if (op instanceof AssignmentTree a) {
            value = convert(a.getExpression(), t);
        } else if (op instanceof CompoundAssignmentTree a) {
            Tree.Kind kind = Tree.Kind.valueOf(a.getKind().name().replace("_ASSIGNMENT", ""));
            Term computed = binary(kind, lhs, a.getExpression());
            String from = switch (kind) {
                case LEFT_SHIFT, RIGHT_SHIFT, UNSIGNED_RIGHT_SHIFT -> t.equals("Int64") ? t : "Int32";
                default -> fixed(t) ? promote(t, type(a.getExpression())) : t;
            };
            value = bind(computed, v -> pure(cast(v, from, t)));
        } else {
            String symbol = switch (op.getKind()) {
                case PREFIX_INCREMENT, POSTFIX_INCREMENT -> " + ";
                case PREFIX_DECREMENT, POSTFIX_DECREMENT -> " - ";
                default -> throw unsupported(op);
            };
            value = pure("(" + name + symbol + "1)");
        }
        return let(name, t, value, next);
    }

    private Term sequence(List<? extends StatementTree> body, int i, Supplier<Term> rest, boolean inLoop) {
        if (i == body.size()) {
            if (rest == null) throw unsupported("missing result");
            return rest.get();
        }
        return statement(body.get(i), i + 1 == body.size() ? rest : () -> sequence(body, i + 1, rest, inLoop), inLoop);
    }

    private Term loop(StatementTree body, ExpressionTree test, List<? extends StatementTree> updates,
            Supplier<Term> rest, boolean nested) {
        if (nested || test == null || rest == null) throw unsupported("nested or unbounded loop");
        var state = new TreeMap<String, String>();
        var locals = new ArrayList<Element>();
        var writes = new TreeScanner<Void, Void>() {
            @Override
            public Void visitVariable(VariableTree var, Void ignored) {
                locals.add(element(var));
                return super.visitVariable(var, ignored);
            }

            @Override
            public Void visitExpressionStatement(ExpressionStatementTree stmt, Void ignored) {
                ExpressionTree target = switch (stmt.getExpression()) {
                    case AssignmentTree a -> a.getVariable();
                    case CompoundAssignmentTree a -> a.getVariable();
                    case UnaryTree u -> u.getExpression();
                    default -> throw unsupported(stmt);
                };
                if (!locals.contains(element(target))) state.put(writeName(target), type(target));
                return null;
            }
        };
        writes.scan(body, null);
        writes.scan(updates, null);
        if (state.isEmpty()) throw unsupported("loop with no changing local");
        String variables = String.join(", ", state.keySet());
        if (state.size() > 1) variables = "(" + variables + ")";
        String tuple = variables;
        String types = String.join(" × ", state.values());
        Term step = choose(test, () -> statement(body,
                () -> sequence(updates, 0, () -> pure("(Sum.inl " + tuple + ")"), true), true),
                () -> bind(rest.get(), r -> pure("(Sum.inr " + r + ")")));
        return checked("(Java.loop (fun (_state : " + types + ") => let " + tuple + " := _state; "
                + step.lift(true) + ") 100000 " + tuple + ")");
    }

    private Term statement(StatementTree stmt, Supplier<Term> rest, boolean inLoop) {
        if (++complexity > 12000) throw unsupported("method too large");
        return switch (stmt) {
            case BlockTree b -> sequence(b.getStatements(), 0, rest, inLoop);
            case VariableTree v -> {
                if (v.getInitializer() == null) throw unsupported("uninitialized local");
                String t = project.type(element(v).asType());
                yield let(local(v.getName()), t, convert(v.getInitializer(), t), rest);
            }
            case ExpressionStatementTree e -> update(e.getExpression(), rest);
            case ReturnTree r -> {
                Term value = convert(r.getExpression(), result);
                yield inLoop ? bind(value, x -> pure("(Sum.inr " + x + ")")) : value;
            }
            case ThrowTree t -> {
                if (!(t.getExpression() instanceof NewClassTree n) || n.getClassBody() != null
                        || !raw(mirror(n)).startsWith("java.lang.")
                        || n.getArguments().stream().anyMatch(a -> !(a instanceof LiteralTree))) throw unsupported(t);
                yield checked("(Except.error Java.Exc.thrown)");
            }
            case IfTree i -> choose(i.getCondition(), () -> statement(i.getThenStatement(), rest, inLoop),
                    () -> i.getElseStatement() == null ? rest.get() : statement(i.getElseStatement(), rest, inLoop));
            case SwitchTree s -> selection(s.getExpression(), s.getCases(), rest, result, inLoop);
            case WhileLoopTree w -> loop(w.getStatement(), w.getCondition(), List.of(), rest, inLoop);
            case ForLoopTree f -> sequence(f.getInitializer(), 0,
                    () -> loop(f.getStatement(), f.getCondition(), f.getUpdate(), rest, inLoop), inLoop);
            default -> throw unsupported(stmt.getKind());
        };
    }

    private static boolean natural(TypeMirror t) {
        return t.getAnnotationMirrors().stream().anyMatch(a -> a.getAnnotationType().toString().equals(Contracts.API + "Nat"));
    }

    Definition translate(Map<?, ?> contract) {
        var method = source.element();
        var flags = method.getModifiers();
        if (source.tree().getBody() == null || !flags.contains(Modifier.STATIC) || flags.contains(Modifier.SYNCHRONIZED)
                || !method.getTypeParameters().isEmpty() || method.isVarArgs()) throw unsupported("expected pure static method");
        if (contract != null && (!flags.contains(Modifier.PUBLIC)
                || !method.getEnclosingElement().getModifiers().contains(Modifier.PUBLIC)
                || method.getAnnotationMirrors().stream().noneMatch(a -> a.getAnnotationType().toString().equals(Contracts.API + "Model")))) {
            throw unsupported("expected @Model on a public static method of a public type");
        }
        var params = new ArrayList<String>();
        var names = new ArrayList<String>();
        var conversion = new StringBuilder();
        for (var p : method.getParameters()) {
            String name = local(p.getSimpleName());
            String t = project.type(p.asType());
            if (natural(p.asType())) {
                if (!Set.of("Int32", "Int64", "Int").contains(t)) throw unsupported("invalid @Nat parameter");
                conversion.append("let ").append(name).append(" := ").append(t).append(".ofNat ").append(name).append("; ");
                t = "Nat";
            }
            params.add("(" + name + " : " + t + ")");
            names.add(name);
        }
        String model = model(id);
        String signature = String.join(" ", params);
        String arguments = String.join(" ", names);
        Term body = statement(source.tree().getBody(), null, false);
        String type = (body.checked() ? "Java.M " : "") + result;
        String code = conversion + body.text();
        var text = new StringBuilder();
        if (recursive) {
            text.append("def ").append(model).append(".fuel (_n : Nat) ").append(signature)
                    .append(" : ").append(type).append(" :=\n  match _n with\n  | 0 => .error .exhausted\n")
                    .append("  | _fuel + 1 => ").append(code).append("\n\n");
            code = model + ".fuel 100000 " + arguments;
        }
        text.append("def ").append(model).append(" ").append(signature).append(" : ").append(type)
                .append(" :=\n  ").append(code).append("\n\n");
        if (contract != null) {
            String head = names.isEmpty() ? "" : "∀ " + signature + ", ";
            if (contract.containsKey("requires")) head += "(_root_." + contract.get("requires") + " " + arguments + ") = true → ";
            String call = apply(model, names);
            if (contract.get("refines") instanceof String spec) {
                String rhs = apply("_root_." + spec, names);
                if (body.checked()) rhs = "(Except.ok " + rhs + ")";
                text.append("def ").append(model).append(".obligation.refines : Prop :=\n  ")
                        .append(head).append(call).append(" = ").append(rhs).append("\n\n");
            }
            if (contract.get("ensures") instanceof Map<?, ?> specs) {
                for (var entry : specs.entrySet()) {
                    String post = "(_root_." + entry.getValue() + " " + arguments + ")";
                    String goal = body.checked() ? "Java.Ensures " + call + " " + post : post + " " + call + " = true";
                    text.append("def ").append(model).append(".obligation.").append(entry.getKey())
                            .append(" : Prop :=\n  ").append(head).append(goal).append("\n\n");
                }
            }
        }
        return new Definition(text.toString(), body.checked(), !params.isEmpty());
    }
}
