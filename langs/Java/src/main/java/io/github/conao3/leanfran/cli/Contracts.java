package io.github.conao3.leanfran.cli;

import com.sun.source.tree.AnnotationTree;
import com.sun.source.tree.AssignmentTree;
import com.sun.source.tree.ClassTree;
import com.sun.source.tree.CompilationUnitTree;
import com.sun.source.tree.ExpressionTree;
import com.sun.source.tree.LiteralTree;
import com.sun.source.tree.MethodInvocationTree;
import com.sun.source.tree.MethodTree;
import com.sun.source.tree.NewArrayTree;
import com.sun.source.tree.Tree;
import com.sun.source.util.TreeScanner;
import io.github.conao3.leanfran.Lean;
import io.github.conao3.leanfran.rt.Json;
import java.util.ArrayList;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.TreeMap;
import java.util.TreeSet;
import java.util.regex.Pattern;

/** Properties that can be collected before the generated Java types exist. */
final class Contracts {
    static final String API = "io.github.conao3.leanfran.";
    private static final Pattern NAME = Pattern.compile("[a-zA-Z_][a-zA-Z_0-9']*(\\.[a-zA-Z_][a-zA-Z_0-9']*)*");
    private final Map<String, List<Source>> methods = new TreeMap<>();
    private final Map<String, Map<String, Object>> marked = new TreeMap<>();
    final List<String> narrow = new ArrayList<>();

    private record Source(String text, Set<String> calls) {}

    private static Map<String, Object> arguments(AnnotationTree annotation) {
        var args = new LinkedHashMap<String, Object>();
        for (ExpressionTree arg : annotation.getArguments()) {
            if (!(arg instanceof AssignmentTree a)) throw new IllegalArgumentException("expected a named property");
            String key = a.getVariable().toString();
            ExpressionTree value = a.getExpression();
            Object result;
            if (key.equals("ensures")) {
                var specs = new LinkedHashMap<String, String>();
                for (var item : value instanceof NewArrayTree array ? array.getInitializers() : List.of(value)) {
                    if (!(item instanceof AnnotationTree ensure)) throw new IllegalArgumentException("expected @Ensure");
                    var fields = arguments(ensure);
                    var label = (String) fields.get("name");
                    var name = (String) fields.get("value");
                    if (label == null || !label.matches("[a-z][a-z0-9_]*") || name == null || label.equals("refines")
                            || label.equals("requires") || specs.put(label, name) != null) {
                        throw new IllegalArgumentException("invalid or duplicate postcondition label");
                    }
                }
                result = specs;
            } else {
                if (!(value instanceof LiteralTree literal) || !(literal.getValue() instanceof String name)
                        || !NAME.matcher(name).matches()) {
                    throw new IllegalArgumentException("expected a literal Lean name for " + key);
                }
                result = name;
            }
            if (args.put(key, result) != null) throw new IllegalArgumentException("duplicate " + key);
        }
        return args;
    }

    void collect(CompilationUnitTree unit, ClassTree owner, MethodTree method, String file, int line, int column) {
        var calls = new TreeSet<String>();
        new TreeScanner<Void, Void>() {
            @Override
            public Void visitMethodInvocation(MethodInvocationTree call, Void unused) {
                String target = call.getMethodSelect().toString();
                calls.add(target.substring(target.lastIndexOf('.') + 1));
                return super.visitMethodInvocation(call, unused);
            }
        }.scan(method.getBody(), null);
        String fqcn = unit.getPackageName() + "." + owner.getSimpleName();
        String id = fqcn + "#" + method.getName();
        var context = unit.getImports() + "\n" + owner.getModifiers() + "\n"
                + owner.getMembers().stream().filter(m -> !(m instanceof MethodTree)).toList();
        methods.computeIfAbsent(method.getName().toString(), _k -> new ArrayList<>())
                .add(new Source(context + "\n" + id + "\n" + method, calls));
        boolean conflicts = unit.getImports().stream().map(i -> i.getQualifiedIdentifier().toString())
                .anyMatch(n -> n.endsWith(".Model") && !n.equals(API + "Model"));
        for (var annotation : method.getModifiers().getAnnotations()) {
            String type = annotation.getAnnotationType().toString();
            if (!type.equals(API + "Model") && (!type.equals("Model") || conflicts)) continue;
            var labels = new ArrayList<String>();
            var data = new LinkedHashMap<String, Object>();
            try {
                if (unit.getPackageName() == null || !id.matches("[a-zA-Z_][a-zA-Z_0-9.]*#[a-zA-Z_][a-zA-Z_0-9]*")) {
                    throw new IllegalArgumentException("expected an ASCII method name in a named package");
                }
                data.putAll(arguments(annotation));
                if (data.containsKey("refines")) labels.add("refines");
                if (data.get("ensures") instanceof Map<?, ?> ensures) {
                    for (Object key : ensures.keySet()) labels.add((String) key);
                }
                if (labels.isEmpty()) throw new IllegalArgumentException("expected refines or ensures");
                int i = 0;
                for (var p : method.getParameters()) {
                    for (var a : p.getModifiers().getAnnotations()) {
                        var annotationName = a.getAnnotationType().toString();
                        if (annotationName.equals("Nat") || annotationName.equals(API + "Nat")) {
                            String t = p.getType().toString();
                            if (t.equals("int") || t.equals("long")) narrow.add(id + ":" + i + ":" + t);
                        }
                    }
                    i++;
                }
            } catch (IllegalArgumentException e) {
                data.put("error", e.getMessage());
                labels.clear();
                labels.add("model");
            }
            var position = Map.of("file", file, "line", line, "column", column);
            var info = new LinkedHashMap<String, Object>();
            info.put("id", id);
            info.put("labels", labels);
            info.put("origin", position);
            info.put("data", data);
            if (marked.put(id, info) != null) {
                throw new Scanner.SourceError(file, line, column, "overloaded model " + id);
            }
        }
    }

    // Include all matching overloads, even across units: attribution may need a not-yet-generated block.
    private void hash(String name, Map<String, String> reached) {
        if (reached.containsKey(name)) return;
        var group = methods.getOrDefault(name, List.of());
        reached.put(name, group.stream().map(Source::text).toList().toString());
        for (var s : group) for (var callee : s.calls()) hash(callee, reached);
    }

    Object functions() {
        for (var entry : marked.entrySet()) {
            var reached = new TreeMap<String, String>();
            hash(entry.getKey().split("#")[1], reached);
            entry.getValue().put("hash", Lean.blockHash(Json.write(reached)));
        }
        return List.copyOf(marked.values());
    }
}
