package io.github.conao3.leanfran.kotlin.cli.translate;

import io.github.conao3.leanfran.kotlin.cli.translate.NeutralTree.Node;
import io.github.conao3.leanfran.kotlin.cli.translate.NeutralTree.Problem;
import io.github.conao3.leanfran.rt.Json;
import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.HashSet;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.TreeMap;
import java.util.TreeSet;

/** Translates the marked functions and those that they call, from the neutral tree alone. */
public final class Translator {
    /** Raise it when the translation of an unchanged function changes. */
    public static final String VERSION = "1";

    private static final String API = "io/github/conao3/leanfran/kotlin/";

    record Definition(String text, boolean checked) {}

    /** A function with a body in the sources. {@code owner} is its object, or null. */
    record Source(Node file, Node owner, Node node, String id, String key, String model) {
        List<Type> types() {
            var types = new ArrayList<Type>();
            if (node.child("receiver") != null) types.add(Type.parse(node.child("receiver").child("t")));
            for (Node param : node.children("params")) types.add(Type.parse(param.child("t")));
            return types;
        }
    }

    private final NeutralTree tree;
    private final boolean strict;
    private final Map<String, Map<?, ?>> marked = new TreeMap<>();
    private final Map<String, Source> functions = new TreeMap<>();
    private final Map<String, Source> targets = new HashMap<>();
    private final Map<String, String> unusable = new HashMap<>();
    private final Map<String, Node> constants = new HashMap<>();
    /** The names of the functions with an unresolved type, which the compiler leaves out of the overloads. */
    private final Set<String> unresolved = new HashSet<>();
    private final Set<String> overloaded = new HashSet<>();
    private final Set<String> active = new HashSet<>();
    private final Map<String, Definition> definitions = new LinkedHashMap<>();
    private final Map<String, Set<String>> calls = new HashMap<>();
    private final Map<String, String> errors = new HashMap<>();

    private Translator(NeutralTree tree, List<?> functions, boolean strict) {
        this.tree = tree;
        this.strict = strict;
        for (Object item : functions) {
            var function = (Map<?, ?>) item;
            marked.put((String) function.get("id"), function);
        }
        var found = new TreeMap<String, List<Node[]>>();
        for (Node file : tree.files.values()) {
            for (Node decl : file.children("decls")) {
                if (decl.kind().equals("property")) constant(file, decl, effect(file.children("decls")) == null);
                collect(file, null, decl, found);
            }
        }
        found.forEach(this::declare);
    }

    private static String dotted(String id) {
        return id.replace('/', '.');
    }

    private void collect(Node file, Node owner, Node decl, Map<String, List<Node[]>> found) {
        if (decl.kind().equals("function")) {
            var types = new ArrayList<>(decl.children("params").stream().map(p -> p.child("t")).toList());
            if (decl.child("receiver") != null) types.add(decl.child("receiver").child("t"));
            String id = decl.text("id");
            if (types.stream().anyMatch(Translator::broken)) {
                unresolved.add(id.substring(Math.max(id.lastIndexOf('/'), id.lastIndexOf('.')) + 1));
            }
            // Only top-level functions and those of top-level objects can be called without an instance.
            if (owner == null || owner.text("kind").equals("OBJECT") && !owner.text("id").contains(".")) {
                found.computeIfAbsent(dotted(id), key -> new ArrayList<>()).add(new Node[] {file, owner, decl});
            }
        }
        if (decl.kind().equals("class")) {
            for (Node member : decl.children("decls")) {
                if (member.kind().equals("property") && decl.text("kind").equals("OBJECT") && !decl.text("id").contains(".")) {
                    constant(file, member, effect(decl.children("decls")) == null && !derived(decl));
                }
                collect(file, decl, member, found);
            }
        }
    }

    private static boolean broken(Node type) {
        return "error".equals(type.text("k")) || type.children("args").stream().anyMatch(Translator::broken);
    }

    private static String key(String id, Node receiver, List<Node> params) {
        return dotted(id) + "|" + (receiver == null ? "" : Type.describe(receiver)) + "|"
                + String.join(",", params.stream().map(Type::describe).toList());
    }

    private static List<Node> annotations(Node function, String name) {
        return function.children("annotations").stream()
                .filter(a -> (API + name).equals(a.child("type").text("id"))).toList();
    }

    private void declare(String id, List<Node[]> overloads) {
        if (overloads.size() > 1) overloaded.add(id);
        int i = 0;
        for (Node[] item : overloads) {
            Node node = item[2];
            Node receiver = node.child("receiver") == null ? null : node.child("receiver").child("t");
            String key = key(node.text("id"), receiver, node.children("params").stream().map(p -> p.child("t")).toList());
            boolean model = !annotations(node, "Model").isEmpty() || !annotations(node, "Ensure").isEmpty();
            String name = "LeanKotlinModel." + id + (overloads.size() == 1 || model ? "" : ".overload" + i);
            i++;
            var source = new Source(item[0], item[1], node, id, key, name);
            // Functions with the same signature are an error of the compiler, or private to their files.
            if (functions.put(key, source) != null) unusable.put(key, "several functions are " + id);
            if (model && marked.containsKey(id) && targets.put(id, source) != null) unusable.put(key, "several functions with annotations are " + id);
        }
    }

    /** Only a literal, or a constant of the compiler, is known to need no initialization. */
    private static boolean inert(Node property) {
        return property.flag("const") || property.text("init") == null && !property.flag("delegate")
                || property.text("init") != null && !property.flag("delegate") && Node.parse(property.text("init")).kind().equals("literal");
    }

    /** The member whose initialization may throw or have an effect, or null. The class of a file has its functions and properties. */
    private static Node effect(List<Node> members) {
        for (Node member : members) {
            if (member.kind().equals("init") || member.kind().equals("other") || member.kind().equals("property") && !inert(member)) {
                return member;
            }
        }
        return null;
    }

    private static boolean derived(Node object) {
        return object.children("supertypes").stream().anyMatch(t -> !"kotlin/Any".equals(t.text("id")));
    }

    private void constant(Node file, Node property, boolean inertOwner) {
        String id = property.text("id");
        boolean known = property.text("init") != null && inert(property) && !property.flag("var") && !property.flag("getter")
                // The compiler copies a constant to its uses. Another property initializes the class that has it.
                && (property.flag("const") || inertOwner);
        // Private properties of two files may have one name.
        constants.put(id, known && problem(file, property) == null && !constants.containsKey(id) ? property : null);
    }

    /** A read-only property with a known value, or null. */
    Node constant(String id) {
        return constants.get(id);
    }

    boolean ambiguous(String name) {
        return unresolved.contains(name);
    }

    Source resolve(Node callee) {
        return functions.get(key(callee.text("id"), callee.child("receiver"), callee.children("params")));
    }

    Definition call(Source caller, Source target) {
        calls.computeIfAbsent(caller.key(), key -> new TreeSet<>()).add(target.key());
        Definition definition = translate(target);
        if (definition == null) throw new IllegalArgumentException("calls " + target.id() + ", which is not translated: " + errors.get(target.key()));
        return definition;
    }

    /** Rejects a function for the errors of its file, and for the effects of the class that has it. */
    private void check(Source source) {
        if (unusable.containsKey(source.key())) throw new IllegalArgumentException(unusable.get(source.key()));
        String problem = problem(source.file(), source.node());
        if (problem != null) throw new IllegalArgumentException(problem);
        var members = source.owner() == null ? source.file().children("decls") : source.owner().children("decls");
        Node effect = effect(members);
        if (effect != null) {
            throw new IllegalArgumentException("the initialization of its " + (source.owner() == null ? "file" : "object")
                    + " may have effects" + (effect.at() == null ? "" : " at line " + (effect.at().line() + 1)));
        }
        if (source.owner() != null && derived(source.owner())) {
            throw new IllegalArgumentException("its object has a supertype");
        }
    }

    /** An error that may change the meaning of the declaration of the file. Those in the bodies of other functions do not. */
    private String problem(Node file, Node declaration) {
        for (Problem problem : tree.problems) {
            // An error without a place may concern every file.
            if (problem.path() == null || problem.at() == null) return problem.message();
            if (problem.path().equals(file.text("path")) && (strict || !inOther(file.children("decls"), declaration, problem))) {
                return "line " + (problem.at().line() + 1) + ": " + problem.message();
            }
        }
        return null;
    }

    private static boolean inOther(List<Node> decls, Node declaration, Problem problem) {
        for (Node decl : decls) {
            if (decl.kind().equals("class") && inOther(decl.children("decls"), declaration, problem)) return true;
            if (!decl.kind().equals("function") || decl.text("bodyAt") == null || decl.fields() == declaration.fields()) continue;
            var body = NeutralTree.Range.parse(decl.text("bodyAt"), 0);
            if (body != null && body.contains(problem.at())) return true;
        }
        return false;
    }

    /** The annotations that the compiler resolved are those that the scan read. */
    private static void contract(Source source, Map<?, ?> data) {
        var ensures = new ArrayList<Map<String, String>>();
        for (Node annotation : annotations(source.node(), "Ensure")) {
            ensures.add(Map.of("label", argument(annotation, "label"), "pred", argument(annotation, "pred")));
        }
        var models = annotations(source.node(), "Model");
        String refines = models.isEmpty() ? "" : argument(models.getFirst(), "refines");
        String requires = models.isEmpty() ? "" : argument(models.getFirst(), "requires");
        if (models.size() > 1 || !refines.equals(data.get("refines")) || !requires.equals(data.get("requires"))
                || !ensures.equals(data.get("ensures"))) {
            throw new IllegalArgumentException("the compiler resolved other annotations than the scan");
        }
    }

    private static String argument(Node annotation, String name) {
        Node value = annotation.child("args").child(name);
        if (value == null) return "";
        if (!value.kind().equals("literal")) throw new IllegalArgumentException("expected a string literal for " + name);
        return value.text("value");
    }

    private Definition translate(Source source) {
        String key = source.key();
        if (definitions.containsKey(key)) return definitions.get(key);
        if (errors.containsKey(key)) return null;
        if (!active.add(key)) throw new IllegalArgumentException("mutually recursive functions");
        try {
            check(source);
            if (!source.id().matches("[A-Za-z_]\\w*(\\.[A-Za-z_]\\w*)*")) throw new IllegalArgumentException("a name with other characters than ASCII letters, digits and underscores");
            Map<?, ?> data = targets.get(source.id()) == source ? (Map<?, ?>) marked.get(source.id()).get("data") : null;
            if (data != null) contract(source, data);
            var definition = new FunctionModel(this, source).translate(data);
            definitions.put(key, definition);
            return definition;
        } catch (RuntimeException | StackOverflowError e) {
            errors.put(key, e instanceof StackOverflowError ? "expression too deep"
                    : e.getMessage() == null ? "unsupported function" : e.getMessage());
            return null;
        } finally {
            active.remove(key);
        }
    }

    private void reach(String key, Set<String> seen) {
        if (seen.add(key)) for (String callee : calls.getOrDefault(key, Set.of())) reach(callee, seen);
    }

    /** The reason for which the function of the scan is not in the tree. */
    private String missing(Map<?, ?> function) {
        String file = (String) ((Map<?, ?>) function.get("origin")).get("file");
        for (Problem problem : tree.problems) {
            if (problem.path() != null && problem.path().replace('\\', '/').endsWith("/" + file)) return problem.message();
        }
        for (Problem problem : tree.problems) return (problem.path() == null ? "" : problem.path() + ": ") + problem.message();
        return "the compiler found no such function with annotations";
    }

    private Map<String, Object> result(Set<String> imports) {
        var users = new HashMap<String, List<String>>();
        var rows = new ArrayList<Object>();
        for (var entry : marked.entrySet()) {
            String id = entry.getKey();
            var function = entry.getValue();
            var data = (Map<?, ?>) function.get("data");
            Source source = targets.get(id);
            String error = data.get("error") instanceof String s ? s : source == null ? missing(function) : null;
            if (error == null && translate(source) == null) error = errors.get(source.key());
            var row = new LinkedHashMap<String, Object>();
            row.put("id", id);
            row.put("model", "LeanKotlinModel." + id);
            var reached = new HashSet<String>();
            if (source != null) reach(source.key(), reached);
            if (error != null) {
                var origin = (Map<?, ?>) function.get("origin");
                row.put("error", Map.of("file", origin.get("file"), "line", origin.get("line"), "column", origin.get("column"), "message", error));
            } else {
                for (String key : reached) users.computeIfAbsent(key, unused -> new ArrayList<>()).add(id);
                Node node = source.node();
                boolean callable = !overloaded.contains(id) && node.child("receiver") == null && !node.children("params").isEmpty()
                        && List.of("public", "internal").contains(node.text("visibility"));
                if (callable && !"".equals(data.get("refines")) && "".equals(data.get("requires"))) {
                    row.put("csimp", List.of(Map.of("label", "refines", "spec", data.get("refines"), "extern", "kotlin:" + id)));
                }
            }
            var dependencies = new TreeSet<String>();
            for (String key : reached) {
                Source callee = functions.get(key);
                if (callee != source && targets.get(callee.id()) == callee) dependencies.add(callee.id());
            }
            row.put("dependencies", List.copyOf(dependencies));
            rows.add(row);
        }
        var parts = new ArrayList<Object>();
        definitions.forEach((key, definition) -> {
            if (users.containsKey(key)) parts.add(Map.of("text", definition.text(), "functions", users.get(key)));
        });
        var module = Map.of("module", "LeanKotlinModel.Project", "path", "LeanKotlinModel/Project.lean", "text",
                "import LeanKotlinLib.Kotlin\n" + String.join("", imports)
                        + "\nset_option linter.unusedVariables false\n\n", "parts", parts, "functions", List.copyOf(marked.keySet()));
        var aggregate = Map.of("module", "LeanKotlinModels", "path", "LeanKotlinModels.lean", "text", "import LeanKotlinModel.Project\n");
        return Map.of("format", 1, "modules", List.of(module), "aggregates", List.of(aggregate), "functions", rows);
    }

    private static Path file(Path root, Object item) throws IOException {
        Path file = root.resolve((String) item).normalize();
        if (!file.startsWith(root) || !file.toRealPath().startsWith(root.toRealPath())) {
            throw new IOException("expected a source inside the project: " + item);
        }
        return file;
    }

    /**
     * The result of the translate command for the values of its input. {@code config} is the table {@code [embed.kotlin]}.
     *
     * @throws EnvironmentException if there is no usable compiler
     */
    public static Map<String, Object> translate(Path root, Map<?, ?> scan, Map<?, ?> blocks, Map<?, ?> config)
            throws IOException {
        if (!(scan.get("functions") instanceof List<?> functions) || functions.isEmpty()) {
            return Map.of("format", 1, "modules", List.of(), "aggregates", List.of(), "functions", List.of());
        }
        var data = (Map<?, ?>) scan.get("data");
        var sources = new LinkedHashSet<Path>();
        for (Object item : (List<?>) data.get("sources")) sources.add(file(root, item));
        var imports = new TreeSet<String>();
        for (Object item : blocks.values()) {
            var block = (Map<?, ?>) item;
            imports.add("import " + block.get("module") + "\n");
            if (!(block.get("files") instanceof List<?> files)) continue;
            for (Object file : files) if (file.toString().endsWith(".kt")) sources.add(file(root, file));
        }
        var libraries = new ArrayList<Path>();
        if (config.get("libraries") instanceof List<?> items) {
            for (Object item : items) libraries.add(root.resolve((String) item).normalize());
        }
        var options = new Extraction.Options(config.get("compiler") instanceof String s ? s : null, libraries,
                config.get("language-version") instanceof String s ? s : "2.5");
        var tree = Extraction.run(root, List.copyOf(sources), options);
        // An error may come from a library that is not in the list, so that no file of a model may have one.
        return new Translator(tree, functions, !libraries.isEmpty()).result(imports);
    }

    /** Runs the command on the JSON of the standard input, with the statuses of the commands of the package. */
    public static void main(String[] args) throws IOException {
        try {
            var input = (Map<?, ?>) Json.parse(new String(System.in.readAllBytes(), StandardCharsets.UTF_8));
            Path root = Path.of((String) input.get("root")).toAbsolutePath().normalize();
            var result = translate(root, (Map<?, ?>) input.get("scan"), (Map<?, ?>) input.get("blocks"),
                    input.get("config") instanceof Map<?, ?> config ? config : Map.of());
            System.out.write((Json.write(result) + "\n").getBytes(StandardCharsets.UTF_8));
            System.out.flush();
        } catch (EnvironmentException e) {
            System.err.println("leanfran: " + e.getMessage());
            System.exit(255);
        } catch (IOException e) {
            System.err.println("leanfran: " + e.getMessage());
            System.exit(254);
        }
    }
}
