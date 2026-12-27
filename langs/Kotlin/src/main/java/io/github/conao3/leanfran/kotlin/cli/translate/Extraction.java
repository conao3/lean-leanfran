package io.github.conao3.leanfran.kotlin.cli.translate;

import io.github.conao3.leanfran.kotlin.cli.translate.NeutralTree.Node;
import io.github.conao3.leanfran.rt.Json;
import java.io.File;
import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.StandardCopyOption;
import java.security.MessageDigest;
import java.security.NoSuchAlgorithmException;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.HexFormat;
import java.util.List;
import java.util.Map;

/** Runs {@link Extract} in a process with the compiler on its class path. */
final class Extraction {
    private static final String EXTRACTOR = "/META-INF/leanfran-kotlin/extractor.jar";

    private Extraction() {}

    /** The options of {@code [embed.kotlin]} that the compiler needs. */
    record Options(String compiler, List<Path> libraries, String languageVersion) {}

    static NeutralTree run(Path root, List<Path> sources, Options options) throws IOException {
        var compiler = CompilerLocator.locate(root, options.compiler(), System.getenv());
        Path state = root.resolve(".leanfran").resolve("kotlin");
        Path parent = Files.createDirectories(state.resolve("tmp"));
        Path work = Files.createTempDirectory(parent, "translate-");
        try {
            Path plugin = plugin(state, work);
            Path tree = work.resolve("tree.jsonl");
            Files.createFile(tree);
            String own = System.getProperty("java.class.path");
            var classpath = new ArrayList<String>(List.of(compiler.stdlib().toString()));
            for (String entry : own.split(File.pathSeparator)) if (!entry.isEmpty()) classpath.add(Path.of(entry).toAbsolutePath().toString());
            options.libraries().forEach(library -> classpath.add(library.toString()));
            var arguments = new ArrayList<String>(List.of("-no-stdlib", "-no-reflect", "-cp", String.join(File.pathSeparator, classpath),
                    "-Xplugin=" + plugin, "-language-version", options.languageVersion(), "-jvm-target", "21", "-d",
                    work.resolve("classes").toString()));
            sources.forEach(source -> arguments.add(source.toString()));

            var command = new ArrayList<String>(List.of(Path.of(System.getProperty("java.home"), "bin", "java").toString(),
                    // JVMs that start at the same time can print warnings about their performance data.
                    "-Xmx1024m", "-XX:TieredStopAtLevel=1", "-XX:-UsePerfData",
                    // One function with a deep expression would end the compiler for the others.
                    "-Xss64m"));
            // The compiler uses methods for which these versions print a warning.
            if (Runtime.version().feature() >= 24) command.add("--sun-misc-unsafe-memory-access=allow");
            var jars = new ArrayList<String>();
            compiler.jars().forEach(jar -> jars.add(jar.toString()));
            for (String entry : own.split(File.pathSeparator)) if (!entry.isEmpty()) jars.add(Path.of(entry).toAbsolutePath().toString());
            command.addAll(List.of("-Dleanfran.extract.out=" + tree, "-cp", String.join(File.pathSeparator, jars),
                    Extraction.class.getPackageName() + ".Extract"));
            Path log = work.resolve("stderr");
            var process = new ProcessBuilder(command).directory(root.toFile()).redirectError(log.toFile()).start();
            try (var input = process.getOutputStream()) {
                input.write(Json.write(arguments).getBytes(StandardCharsets.UTF_8));
            } catch (IOException e) {
                // The process ended early; its status and standard error tell why.
            }
            String output = new String(process.getInputStream().readAllBytes(), StandardCharsets.UTF_8);
            int status;
            try {
                status = process.waitFor();
            } catch (InterruptedException e) {
                process.destroyForcibly();
                Thread.currentThread().interrupt();
                throw new IOException("interrupted", e);
            }
            String errors = new String(Files.readAllBytes(log), StandardCharsets.UTF_8).strip();
            if (status != 0 || output.isBlank()) throw new EnvironmentException("the Kotlin compiler failed with status " + status + "\n" + errors);
            Node result = Node.parse(output);
            var problems = (List<?>) result.fields().get("errors");
            if (!List.of("OK", "COMPILATION_ERROR").contains(result.text("exit"))) {
                throw new EnvironmentException("the Kotlin compiler ended with " + result.text("exit") + "\n"
                        + problems.stream().map(p -> String.valueOf(((Map<?, ?>) p).get("message"))).findFirst().orElse(errors));
            }
            if (!errors.isEmpty()) System.err.println(errors);
            // The compiler reports options that it does not run with in the same way as errors of the sources.
            return new NeutralTree(Files.readAllLines(tree), problems);
        } finally {
            try (var files = Files.walk(work)) {
                for (Path file : files.sorted(Comparator.reverseOrder()).toList()) Files.deleteIfExists(file);
            }
        }
    }

    /**
     * The extractor as a file of {@code state}, with the hash of its bytes in the name. A process writes it in its own
     * directory {@code work} and renames it, so that another process never reads a part of it.
     */
    static Path plugin(Path state, Path work) throws IOException {
        byte[] bytes;
        try (var stream = Extraction.class.getResourceAsStream(EXTRACTOR)) {
            if (stream == null) throw new EnvironmentException("the leanfran-kotlin JAR has no extractor");
            bytes = stream.readAllBytes();
        }
        Path plugin = state.resolve("extractor-" + sha256(bytes) + ".jar");
        if (Files.isRegularFile(plugin) && Arrays.equals(Files.readAllBytes(plugin), bytes)) return plugin;
        return Files.move(Files.write(work.resolve("extractor.jar"), bytes), plugin, StandardCopyOption.ATOMIC_MOVE);
    }

    private static String sha256(byte[] bytes) {
        try {
            return HexFormat.of().formatHex(MessageDigest.getInstance("SHA-256").digest(bytes));
        } catch (NoSuchAlgorithmException e) {
            throw new AssertionError(e);
        }
    }
}
