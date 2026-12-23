package io.github.conao3.leanfran.kotlin.cli;

import io.github.conao3.leanfran.kotlin.cli.Declarations.Annotation;
import io.github.conao3.leanfran.kotlin.cli.Declarations.Function;
import io.github.conao3.leanfran.kotlin.cli.translate.Translator;
import io.github.conao3.leanfran.rt.Json;
import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.TreeMap;
import java.util.regex.Pattern;

/** The functions with {@code @Model} or {@code @Ensure}. */
final class Functions {
    private static final Pattern REFERENCE =
            Pattern.compile("[a-zA-Z_][a-zA-Z_0-9']*(\\.[a-zA-Z_][a-zA-Z_0-9']*)*");
    private final Map<String, Map<String, Object>> functions = new TreeMap<>();

    void collect(Declarations source, Signatures signatures) {
        for (Function function : source.functions) {
            SourceFile file = source.file;
            String owner = function.owner() == null ? "" : function.owner() + ".";
            String id = source.packageName + "." + owner + function.name();
            if (!Declarations.path(id)) {
                throw file.error(function.start(), "expected a function with a simple ASCII name in a named package");
            }
            var labels = new LinkedHashSet<String>();
            var data = new LinkedHashMap<String, Object>();
            try {
                contract(source, function, labels, data);
            } catch (SourceError e) {
                // One function with an invalid annotation leaves the others as they are.
                labels.clear();
                labels.add("model");
                data.clear();
                data.put("error", e.reason);
            }
            data.put("host", signatures.host(source, function));
            var at = file.position(function.start());
            var row = new LinkedHashMap<String, Object>();
            row.put("id", id);
            row.put("labels", List.copyOf(labels));
            row.put("origin", Map.of("file", file.path, "line", at.line(), "column", at.column()));
            row.put("data", data);
            if (functions.put(id, row) != null) {
                throw file.error(function.start(), "another function with annotations is " + id);
            }
        }
    }

    private static String reference(Declarations source, Map<String, Declarations.Argument> arguments, String name) {
        var argument = arguments.get(name);
        if (argument == null) return "";
        String value = source.literal(argument, name).value();
        if (!value.isEmpty() && !REFERENCE.matcher(value).matches()) {
            throw source.file.error(source.tokens.get(argument.from()).start(), "expected a Lean name for " + name);
        }
        return value;
    }

    private static void contract(Declarations source, Function function, LinkedHashSet<String> labels,
            Map<String, Object> data) {
        var ensures = new ArrayList<Map<String, String>>();
        String refines = "";
        String requires = "";
        int models = 0;
        for (Annotation annotation : function.annotations()) {
            if (annotation.type().equals("Model")) {
                if (models++ > 0) throw source.file.error(annotation.start(), "duplicate @Model");
                var arguments = source.named(annotation, List.of("refines", "requires"));
                refines = reference(source, arguments, "refines");
                requires = reference(source, arguments, "requires");
                continue;
            }
            var arguments = source.named(annotation, List.of("label", "pred"));
            if (arguments.size() != 2) throw source.file.error(annotation.start(), "@Ensure needs a label and a pred");
            String label = source.literal(arguments.get("label"), "label").value();
            String pred = reference(source, arguments, "pred");
            if (!label.matches("[a-z][a-z0-9_]*") || List.of("refines", "requires", "model").contains(label)
                    || ensures.stream().anyMatch(e -> e.get("label").equals(label))) {
                throw source.file.error(annotation.start(), "invalid or duplicate label '" + label + "' of @Ensure");
            }
            if (pred.isEmpty()) throw source.file.error(annotation.start(), "expected a Lean name for pred");
            ensures.add(Map.of("label", label, "pred", pred));
        }
        if (refines.isEmpty() && ensures.isEmpty()) {
            throw source.file.error(function.start(), "expected refines in @Model or an @Ensure");
        }
        if (!refines.isEmpty()) labels.add("refines");
        ensures.forEach(e -> labels.add(e.get("label")));
        data.put("refines", refines);
        data.put("requires", requires);
        data.put("ensures", ensures);
    }

    /**
     * The parameters that hold fewer numbers than a Lean {@code Nat}, as {@code <id>:<index>:<type>}. The generated code
     * calls the Lean definition for the others.
     */
    List<String> narrow() {
        var found = new ArrayList<String>();
        functions.forEach((id, row) -> {
            var host = (Map<?, ?>) ((Map<?, ?>) row.get("data")).get("host");
            if (!(host.get("params") instanceof List<?> params)) return;
            for (int i = 0; i < params.size(); i++) {
                var type = (Map<?, ?>) ((Map<?, ?>) params.get(i)).get("type");
                String name = (String) type.get("type");
                if (type.containsKey("nat") && !type.containsKey("nullable") && Signatures.NARROW.contains(name)) {
                    found.add(id + ":" + i + ":" + name.substring(name.lastIndexOf('.') + 1));
                }
            }
        });
        return found;
    }

    /** The directory of the random tests of each package with functions: that of the first file with one. */
    Map<String, String> directories() {
        var found = new TreeMap<String, String>();
        for (var row : functions.values()) {
            String pkg = (String) ((Map<?, ?>) ((Map<?, ?>) row.get("data")).get("host")).get("package");
            String file = (String) ((Map<?, ?>) row.get("origin")).get("file");
            found.merge(pkg, file.substring(0, file.lastIndexOf('/') + 1) + "_lean", (a, b) -> a.compareTo(b) <= 0 ? a : b);
        }
        return found;
    }

    /**
     * The rows of the scan. The state of a function depends on every source, since the name of a call is not resolved.
     */
    List<Map<String, Object>> rows(Path root, List<SourceFile> files, String languageVersion, List<String> libraries)
            throws IOException {
        if (functions.isEmpty()) return List.of();
        var sources = new ArrayList<List<String>>();
        for (SourceFile file : files) sources.add(List.of(file.path, Hashes.text(file.text)));
        var jars = new ArrayList<String>();
        for (String library : libraries) {
            Path jar = root.resolve(library);
            if (!Files.isRegularFile(jar)) throw new IOException("not a file: " + library + " in [embed.kotlin] libraries");
            jars.add(Hashes.bytes(Files.readAllBytes(jar)));
        }
        String inputs = Hashes.text(Json.write(List.of(Translator.VERSION, languageVersion, sources, jars)));
        for (var row : functions.values()) {
            row.put("hash", Hashes.text(Json.write(List.of(inputs, row.get("id"), row.get("labels"), row.get("data")))));
        }
        return List.copyOf(functions.values());
    }
}
