package io.github.conao3.leanfran.cli;

import com.sun.source.tree.ClassTree;
import com.sun.source.tree.MethodTree;
import com.sun.source.tree.Tree;
import com.sun.source.util.JavacTask;
import com.sun.source.util.TreePath;
import com.sun.source.util.Trees;
import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Locale;
import java.util.Map;
import java.util.Set;
import java.util.TreeMap;
import java.util.TreeSet;
import javax.lang.model.element.ExecutableElement;
import javax.lang.model.element.TypeElement;
import javax.lang.model.type.DeclaredType;
import javax.lang.model.type.TypeMirror;
import javax.tools.Diagnostic;
import javax.tools.DiagnosticCollector;
import javax.tools.JavaFileObject;
import javax.tools.ToolProvider;

/** Attributed declarations and the dependency graph shared by all models in one project. */
final class Translation {
    record Source(ExecutableElement element, MethodTree tree, TreePath path, String diagnostic) {}
    record Definition(String text, boolean checked, boolean callable) {}
    record Variant(String ctor, boolean proofs, List<?> fields, Map<?, ?> names) {}
    final Map<String, String> specs = new HashMap<>();
    final Map<String, String> types = new HashMap<>();
    final Map<String, Variant> variants = new HashMap<>();
    final Map<String, Source> methods = new TreeMap<>();
    final Map<String, Map<?, ?>> marked = new TreeMap<>();
    final Trees trees;
    private final Set<String> overloaded = new TreeSet<>();
    private final Set<String> active = new TreeSet<>();
    private final Map<String, Definition> definitions = new LinkedHashMap<>();
    private final Map<String, Set<String>> calls = new TreeMap<>();
    private final Map<String, String> errors = new TreeMap<>();
    private final Set<String> imports = new TreeSet<>();

    static String id(ExecutableElement element) {
        return element.getEnclosingElement() + "#" + element.getSimpleName();
    }

    static String model(String id) {
        return "LeanJavaModel." + id.replace('#', '.');
    }

    static String raw(TypeMirror type) {
        if (type instanceof DeclaredType d) return ((TypeElement) d.asElement()).getQualifiedName().toString();
        return type.getKind().name().toLowerCase(Locale.ROOT);
    }

    String type(TypeMirror t) {
        String name = raw(t);
        String base = switch (name) {
            case "byte", "java.lang.Byte" -> "Int8";
            case "short", "java.lang.Short" -> "Int16";
            case "int", "java.lang.Integer" -> "Int32";
            case "long", "java.lang.Long" -> "Int64";
            case "float", "java.lang.Float" -> "Float32";
            case "double", "java.lang.Double" -> "Float";
            case "boolean", "java.lang.Boolean" -> "Bool";
            case "java.lang.String" -> "String";
            case "java.math.BigInteger" -> "Int";
            case "java.util.Optional" -> "Option";
            case "java.util.List" -> "List";
            case Contracts.API + "LeanUnit" -> "Unit";
            case Contracts.API + "Pair" -> "Prod";
            case Contracts.API + "Except", Contracts.API + "Except.Ok", Contracts.API + "Except.Err" -> "Except";
            default -> types.get(name);
        };
        if (base == null) throw new IllegalArgumentException("unsupported type " + t);
        if (t instanceof DeclaredType d && !d.getTypeArguments().isEmpty()) {
            var args = d.getTypeArguments().stream().map(this::type).toList();
            return "(" + base + " " + String.join(" ", args) + ")";
        }
        return base;
    }

    private Translation(Trees trees, Map<?, ?> blocks, List<?> functions) {
        this.trees = trees;
        for (var item : functions) {
            var f = (Map<?, ?>) item;
            marked.put((String) f.get("id"), f);
        }
        for (var item : blocks.values()) {
            var block = (Map<?, ?>) item;
            imports.add("import " + block.get("module") + "\n");
            var summary = (Map<?, ?>) block.get("summary");
            String facade = summary.get("package") + "." + summary.get("facade");
            for (var obj : (List<?>) summary.get("public")) {
                var f = (Map<?, ?>) obj;
                specs.put(facade + "#" + f.get("name"), (String) f.get("lean"));
            }
            if (!(summary.get("types") instanceof List<?> ts)) continue;
            for (var obj : ts) {
                var t = (Map<?, ?>) obj;
                String owner = (String) t.get("name");
                String lean = (String) t.get("lean");
                types.put(owner, lean);
                for (var variant : (List<?>) t.get("variants")) {
                    var v = (Map<?, ?>) variant;
                    String key = t.get("kind").equals("record") ? owner : owner + "." + v.get("name");
                    variants.put(key, new Variant((String) v.get("ctor"), (boolean) v.get("proofs"),
                            (List<?>) v.get("order"), (Map<?, ?>) v.get("fields")));
                    if (t.get("kind").equals("sum")) types.put(key, lean);
                }
            }
        }
    }

    private static Path file(Path root, Object item) throws IOException {
        Path f = root.resolve((String) item).normalize();
        if (!f.startsWith(root) || !f.toRealPath().startsWith(root.toRealPath())) {
            throw new IOException("expected a source inside the project");
        }
        return f;
    }

    static Object translate(Path root, Map<?, ?> scan, Map<?, ?> blocks) throws IOException {
        if (!(scan.get("functions") instanceof List<?> functions) || functions.isEmpty()) {
            return Map.of("format", 1, "modules", List.of(), "aggregates", List.of(), "functions", List.of());
        }
        var files = new LinkedHashSet<Path>();
        var data = (Map<?, ?>) scan.get("data");
        for (var item : (List<?>) data.get("sources")) files.add(file(root, item));
        var host = Set.copyOf(files);
        for (var block : blocks.values()) {
            for (var item : (List<?>) ((Map<?, ?>) block).get("files")) {
                if (item.toString().endsWith(".java")) files.add(file(root, item));
            }
        }
        var compiler = ToolProvider.getSystemJavaCompiler();
        if (compiler == null) throw new IllegalStateException("javac is unavailable");
        var ds = new DiagnosticCollector<JavaFileObject>();
        try (var manager = compiler.getStandardFileManager(ds, Locale.ROOT, StandardCharsets.UTF_8)) {
            var task = (JavacTask) compiler.getTask(null, manager, ds,
                    List.of("--release", "21", "-proc:none", "-implicit:none", "-sourcepath", ""),
                    null, manager.getJavaFileObjectsFromPaths(files));
            var units = task.parse();
            task.analyze();
            var context = new Translation(Trees.instance(task), blocks, functions);
            var positions = context.trees.getSourcePositions();
            for (var unit : units) {
                if (!host.contains(Path.of(unit.getSourceFile().toUri()))) continue;
                for (Tree decl : unit.getTypeDecls()) {
                    if (!(decl instanceof ClassTree owner)) continue;
                    for (var member : owner.getMembers()) {
                        if (!(member instanceof MethodTree m) || m.getReturnType() == null) continue;
                        var path = TreePath.getPath(unit, m);
                        if (!(context.trees.getElement(path) instanceof ExecutableElement element)) continue;
                        String error = null;
                        for (var d : ds.getDiagnostics()) {
                            if (d.getKind() == Diagnostic.Kind.ERROR && d.getSource() != null
                                    && unit.getSourceFile().toUri().equals(d.getSource().toUri())
                                    && d.getPosition() >= positions.getStartPosition(unit, m)
                                    && d.getPosition() <= positions.getEndPosition(unit, m)) {
                                error = d.getMessage(Locale.ROOT);
                                break;
                            }
                        }
                        var source = new Source(element, m, path, error);
                        if (context.methods.put(id(element), source) != null) context.overloaded.add(id(element));
                    }
                }
            }
            return context.result();
        }
    }

    Definition call(String caller, String target) {
        calls.computeIfAbsent(caller, key -> new TreeSet<>()).add(target);
        Definition value = translate(target);
        if (value == null) throw new IllegalArgumentException("calls " + target + ", which is unextracted");
        return value;
    }

    private Definition translate(String id) {
        if (definitions.containsKey(id)) return definitions.get(id);
        if (errors.containsKey(id)) return null;
        if (!active.add(id)) throw new IllegalArgumentException("mutually recursive methods");
        try {
            var source = methods.get(id);
            if (source == null || overloaded.contains(id)) throw new IllegalArgumentException("unresolved or overloaded method");
            if (source.diagnostic() != null) throw new IllegalArgumentException(source.diagnostic());
            Map<?, ?> contract = marked.containsKey(id) ? (Map<?, ?>) marked.get(id).get("data") : null;
            if (contract != null && contract.get("error") instanceof String problem) throw new IllegalArgumentException(problem);
            var definition = new MethodModel(this, source).translate(contract);
            definitions.put(id, definition);
            return definition;
        } catch (RuntimeException | StackOverflowError e) {
            errors.put(id, e instanceof StackOverflowError ? "RangeError: expression too deep"
                    : e.getMessage() == null ? "unsupported method" : e.getMessage());
            return null;
        } finally {
            active.remove(id);
        }
    }

    private void reachable(String id, Set<String> seen) {
        if (seen.add(id)) for (var callee : calls.getOrDefault(id, Set.of())) reachable(callee, seen);
    }

    private Object result() {
        marked.keySet().forEach(this::translate);
        var users = new TreeMap<String, List<String>>();
        var functions = new ArrayList<Object>();
        for (var entry : marked.entrySet()) {
            String id = entry.getKey();
            var f = entry.getValue();
            var output = new LinkedHashMap<String, Object>();
            output.put("id", id);
            output.put("model", model(id));
            var reached = new TreeSet<String>();
            reachable(id, reached);
            if (errors.containsKey(id)) {
                var where = (Map<?, ?>) f.get("origin");
                output.put("error", Map.of("file", where.get("file"), "line", where.get("line"),
                        "column", where.get("column"), "message", errors.get(id)));
            } else {
                for (String dep : reached) users.computeIfAbsent(dep, key -> new ArrayList<>()).add(id);
                var spec = (Map<?, ?>) f.get("data");
                if (definitions.get(id).callable() && spec.containsKey("refines") && !spec.containsKey("requires")) {
                    output.put("csimp", List.of(Map.of("label", "refines", "spec", spec.get("refines"), "extern", "java:" + id)));
                }
            }
            reached.remove(id);
            reached.retainAll(marked.keySet());
            output.put("dependencies", List.copyOf(reached));
            functions.add(output);
        }
        var parts = new ArrayList<Object>();
        definitions.forEach((id, def) -> {
            if (users.containsKey(id)) parts.add(Map.of("text", def.text(), "functions", users.get(id)));
        });
        var mod = Map.of("module", "LeanJavaModel.Project", "path", "LeanJavaModel/Project.lean",
                "text", "import LeanJavaLib.Java\n" + String.join("", imports) + "\n",
                "parts", parts, "functions", List.copyOf(marked.keySet()));
        var aggregate = Map.of("module", "LeanJavaModels", "path", "LeanJavaModels.lean",
                "text", "import LeanJavaModel.Project\n");
        return Map.of("format", 1, "modules", List.of(mod), "aggregates", List.of(aggregate), "functions", functions);
    }
}
