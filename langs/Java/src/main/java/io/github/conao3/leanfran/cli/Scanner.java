package io.github.conao3.leanfran.cli;

import com.sun.source.tree.AnnotationTree;
import com.sun.source.tree.AssignmentTree;
import com.sun.source.tree.ClassTree;
import com.sun.source.tree.CompilationUnitTree;
import com.sun.source.tree.LiteralTree;
import com.sun.source.tree.MethodTree;
import com.sun.source.tree.Tree;
import com.sun.source.util.JavacTask;
import com.sun.source.util.SourcePositions;
import com.sun.source.util.TreeScanner;
import com.sun.source.util.Trees;
import io.github.conao3.leanfran.Lean;
import io.github.conao3.leanfran.rt.Json;
import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.FileVisitResult;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.SimpleFileVisitor;
import java.nio.file.attribute.BasicFileAttributes;
import java.util.ArrayList;
import java.util.HashSet;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Locale;
import java.util.Map;
import java.util.Set;
import java.util.TreeSet;
import java.util.regex.Pattern;
import javax.lang.model.element.Modifier;
import javax.tools.Diagnostic;
import javax.tools.DiagnosticCollector;
import javax.tools.JavaFileObject;
import javax.tools.ToolProvider;

/** Parse sources without attribution, compilation, class loading or annotation processing. */
final class Scanner {
    private static final String ANNOTATION = "io.github.conao3.leanfran.LeanBlock";
    private static final Set<String> SKIP = Set.of(".leanfran", ".git", "target", "build");
    private static final Pattern IMPORT = Pattern.compile(
            "(?m)^\\h*(?:public\\h+)?import\\h+LeanJavaEmbed\\.([a-zA-Z0-9_.]+)");

    static final class SourceError extends RuntimeException {
        private static final long serialVersionUID = 1L;

        SourceError(String file, long line, long column, String message) {
            super(file + ":" + line + ":" + column + ": error: " + message);
        }
    }

    private final Contracts contracts = new Contracts();
    private final List<String> files = new ArrayList<>();
    private final Path root;
    private final List<Map<String, Object>> blocks = new ArrayList<>();
    private final Set<String> outputs = new HashSet<>();
    private final List<String> stray = new ArrayList<>();
    private final Set<Path> sources = new TreeSet<>();

    private Scanner(Path root) {
        this.root = root;
    }

    static Object scan(Path root, Object config) throws IOException {
        var scan = new Scanner(root);
        Object paths = config instanceof Map<?, ?> map ? map.get("paths") : null;
        if (paths == null) paths = List.of(Files.isDirectory(root.resolve("src")) ? "src" : ".");
        if (!(paths instanceof List<?> dirs) || dirs.isEmpty()) {
            throw new SourceError("leanfran.toml", 1, 1, "expected directories in [embed.java] paths");
        }
        var scope = new TreeSet<String>();
        for (Object item : dirs) {
            if (!(item instanceof String path) || path.isBlank()) {
                throw new SourceError("leanfran.toml", 1, 1, "expected a path string in [embed.java]");
            }
            Path dir = root.resolve(path).normalize();
            if (!dir.startsWith(root) || !Files.isDirectory(dir) || !dir.toRealPath().startsWith(root.toRealPath())) {
                throw new SourceError("leanfran.toml", 1, 1, "expected a project directory: " + path);
            }
            scope.add(dir.equals(root) ? "." : root.relativize(dir).toString());
            scan.collect(dir);
        }
        scan.parse();
        var result = new LinkedHashMap<String, Object>();
        result.put("format", 1);
        result.put("scope", List.copyOf(scope));
        result.put("inputs", "");
        result.put("proof_inputs", Lean.blockHash(Json.write(scan.blocks.stream()
                .filter(b -> !b.containsKey("needs_models")).map(b -> List.of(b.get("module"), b.get("hash"))).toList())));
        result.put("blocks", scan.blocks);
        result.put("functions", scan.contracts.functions());
        result.put("workspace", List.of());
        result.put("files", List.of());
        result.put("stray", scan.stray);
        result.put("data", Map.of("sources", scan.files));
        return result;
    }

    private void collect(Path dir) throws IOException {
        Files.walkFileTree(dir, new SimpleFileVisitor<>() {
            @Override
            public FileVisitResult preVisitDirectory(Path path, BasicFileAttributes attrs) {
                return (!path.equals(dir)
                                && path.getFileName() != null
                                && SKIP.contains(path.getFileName().toString()))
                        ? FileVisitResult.SKIP_SUBTREE : FileVisitResult.CONTINUE;
            }

            @Override
            public FileVisitResult visitFile(Path path, BasicFileAttributes attrs) {
                if (attrs.isRegularFile() && path.toString().endsWith(".java")) sources.add(path);
                return FileVisitResult.CONTINUE;
            }
        });
    }

    private void parse() throws IOException {
        var files = new ArrayList<Path>();
        for (Path path : sources) {
            try (var in = Files.newBufferedReader(path)) {
                String first = in.readLine();
                if (first != null && first.startsWith("// Code generated by leanfran --lang ")
                        && first.endsWith(". DO NOT EDIT.")) {
                    if (first.startsWith("// Code generated by leanfran --lang java ")) {
                        stray.add(root.relativize(path).toString());
                    }
                } else {
                    files.add(path);
                    this.files.add(root.relativize(path).toString());
                }
            }
        }
        if (files.isEmpty()) return;
        var compiler = ToolProvider.getSystemJavaCompiler();
        if (compiler == null) throw new IllegalStateException("javac is unavailable");
        var diagnostics = new DiagnosticCollector<JavaFileObject>();
        try (var manager = compiler.getStandardFileManager(diagnostics, Locale.ROOT, StandardCharsets.UTF_8)) {
            var task = (JavacTask) compiler.getTask(null, manager, diagnostics,
                    List.of("--release", "21", "-proc:none"), null, manager.getJavaFileObjectsFromPaths(files));
            var units = task.parse();
            for (var d : diagnostics.getDiagnostics()) {
                if (d.getKind() != Diagnostic.Kind.ERROR) continue;
                if (d.getSource() == null) throw new IllegalStateException(d.getMessage(Locale.ROOT));
                String file = root.relativize(Path.of(d.getSource().toUri())).toString();
                throw new SourceError(file, d.getLineNumber(), d.getColumnNumber(), d.getMessage(Locale.ROOT));
            }
            var positions = Trees.instance(task).getSourcePositions();
            for (var unit : units) new Visitor(unit, positions).scan(unit, null);
        }
    }

    private final class Visitor extends TreeScanner<Void, Void> {
        private final CompilationUnitTree unit;
        private final SourcePositions positions;
        private final String file;
        private final String source;
        private final boolean otherImport;

        Visitor(CompilationUnitTree unit, SourcePositions positions) throws IOException {
            this.unit = unit;
            this.positions = positions;
            file = root.relativize(Path.of(unit.getSourceFile().toUri())).toString();
            source = unit.getSourceFile().getCharContent(false).toString();
            otherImport = unit.getImports().stream().map(i -> i.getQualifiedIdentifier().toString())
                    .anyMatch(name -> name.endsWith(".LeanBlock") && !name.equals(ANNOTATION));
        }

        private int start(Tree tree) {
            return Math.toIntExact(positions.getStartPosition(unit, tree));
        }

        private int line(Tree tree) {
            return Math.toIntExact(unit.getLineMap().getLineNumber(start(tree)));
        }

        private int column(Tree tree) {
            int row = Math.toIntExact(unit.getLineMap().getStartPosition(line(tree)));
            return 1 + source.codePointCount(row, start(tree));
        }

        private SourceError error(Tree tree, String message) {
            return new SourceError(file, line(tree), column(tree), message);
        }

        @Override
        public Void visitClass(ClassTree type, Void unused) {
            for (var annotation : type.getModifiers().getAnnotations()) {
                String name = annotation.getAnnotationType().toString();
                if (name.equals(ANNOTATION) || (name.equals("LeanBlock") && !otherImport)) {
                    block(type, annotation);
                }
            }
            if (unit.getTypeDecls().contains(type)) {
                for (var member : type.getMembers()) {
                    if (member instanceof MethodTree method) {
                        contracts.collect(unit, type, method, file, line(method), column(method));
                    }
                }
            }
            return super.visitClass(type, unused);
        }

        private void block(ClassTree type, AnnotationTree annotation) {
            if (unit.getPackageName() == null || !unit.getTypeDecls().contains(type)
                    || !type.getModifiers().getFlags().contains(Modifier.PUBLIC)) {
                throw error(annotation, "@LeanBlock requires a public top-level type in a named package");
            }
            var args = annotation.getArguments();
            if (args.size() != 1) throw error(annotation, "expected one @LeanBlock value");
            var arg = args.getFirst();
            if (arg instanceof AssignmentTree pair && pair.getVariable().toString().equals("value")) {
                arg = pair.getExpression();
            }
            if (!(arg instanceof LiteralTree literal) || !(literal.getValue() instanceof String text)) {
                throw error(arg, "expected a string literal or text block");
            }
            String raw = source.substring(start(arg), Math.toIntExact(positions.getEndPosition(unit, arg)));
            List<List<Integer>> map;
            try {
                map = LiteralMap.of(raw, text, line(arg), column(arg));
            } catch (IllegalArgumentException | IndexOutOfBoundsException e) {
                throw error(arg, "expected a single string literal or text block with standard Java escapes");
            }
            String facade = type.getSimpleName().toString();
            String suffix = facade.toLowerCase(Locale.ROOT);
            String pkg = unit.getPackageName().toString();
            String owner = pkg + "." + facade;
            if (!owner.matches("[a-zA-Z_][a-zA-Z0-9_.]*")) {
                throw error(annotation, "expected a simple ASCII package and type name");
            }
            String target = pkg + "." + suffix;
            if (owner.equals(target) || !outputs.add(target)) {
                throw error(annotation, "Java class or package collision: " + target);
            }
            String module = "LeanJavaEmbed." + owner;
            String hash = Lean.blockHash(text);
            var origin = map.getFirst();
            var block = new LinkedHashMap<String, Object>();
            block.put("name", owner);
            block.put("module", module);
            block.put("path", module.replace('.', '/') + ".lean");
            block.put("prelude", "");
            block.put("text", text);
            block.put("postlude", "");
            block.put("map", map);
            block.put("origin", Map.of("file", file, "line", origin.get(1), "column", origin.get(2)));
            block.put("uses", IMPORT.matcher(text).results().map(m -> m.group(1)).distinct().toList());
            if (Pattern.compile("(?m)^\\h*(?:public\\h+)?import\\h+LeanJavaModels?\\b").matcher(text).find()) {
                block.put("needs_models", true);
            }
            block.put("hash", hash);
            block.put("job", Map.of("path", target, "facade", facade, "owner_class", owner, "block_hash", hash, "narrow", contracts.narrow, "type_group", "LeanJavaEmbed"));
            block.put("output", Map.of("dir", Path.of(file).resolveSibling(suffix).toString()));
            blocks.add(block);
        }
    }
}
