package io.github.conao3.leanfran.kotlin.cli.translate;

import java.io.File;
import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.regex.Pattern;
import java.util.zip.ZipFile;

/** Finds the JARs of an installed Kotlin compiler, without a build tool. */
final class CompilerLocator {
    /** The class path of a compiler and the standard library in it. */
    record Compiler(List<Path> jars, Path stdlib) {}

    private static final String EMBEDDABLE = "kotlin-compiler-embeddable";
    private static final Pattern SUPPORTED = Pattern.compile("2\\.[45]\\.\\d+(-.*)?");
    private static final Pattern STDLIB = Pattern.compile("kotlin-stdlib(-\\d.*)?\\.jar");
    private static final Pattern DEPENDENCY = Pattern.compile("<dependency>(.*?)</dependency>", Pattern.DOTALL);
    /** The JARs of the distribution that the compiler itself needs. */
    private static final List<String> DISTRIBUTION = List.of("kotlin-compiler.jar", "kotlin-stdlib.jar", "kotlin-reflect.jar",
            "kotlin-script-runtime.jar", "kotlinx-coroutines-core-jvm.jar", "annotations-13.0.jar");
    private static final String SETUP = "install Kotlin 2.5 with kotlinc on PATH, run 'mvn dependency:get -Dartifact="
            + "org.jetbrains.kotlin:" + EMBEDDABLE + ":2.5.0', or set LEANFRAN_KOTLIN_COMPILER or [embed.kotlin] compiler "
            + "to the lib directory or the JARs of a compiler";

    private CompilerLocator() {}

    /** The first compiler that is set or installed; a later one does not replace it when its version is not supported. */
    static Compiler locate(Path root, String configured, Map<String, String> env) throws IOException {
        String value = env.getOrDefault("LEANFRAN_KOTLIN_COMPILER", "");
        if (!value.isBlank()) return explicit(root, value, "LEANFRAN_KOTLIN_COMPILER");
        if (configured != null && !configured.isBlank()) return explicit(root, configured, "[embed.kotlin] compiler");
        String home = env.getOrDefault("KOTLIN_HOME", "");
        if (!home.isBlank()) return explicit(root, home, "KOTLIN_HOME");
        for (String directory : env.getOrDefault("PATH", "").split(File.pathSeparator)) {
            if (directory.isEmpty()) continue;
            Path command = Path.of(directory, "kotlinc");
            if (!Files.isRegularFile(command)) continue;
            Path lib = command.toRealPath().getParent().resolveSibling("lib");
            // A wrapper script outside the distribution does not tell where the compiler is.
            if (Files.isRegularFile(lib.resolve("kotlin-compiler.jar"))) return check(distribution(lib), command.toString());
        }
        String user = env.getOrDefault("HOME", "");
        return maven(Path.of(user.isBlank() ? System.getProperty("user.home") : user, ".m2", "repository"));
    }

    private static Compiler explicit(Path root, String value, String setting) throws IOException {
        var jars = new ArrayList<Path>();
        for (String item : value.split(File.pathSeparator)) {
            if (item.isEmpty()) continue;
            Path path = root.resolve(item).normalize();
            if (Files.isRegularFile(path)) {
                jars.add(path);
                continue;
            }
            Path lib = Files.isDirectory(path.resolve("lib")) ? path.resolve("lib") : path;
            if (!Files.isDirectory(lib)) throw new EnvironmentException(setting + " has no compiler: " + path + " does not exist; " + SETUP);
            jars.addAll(Files.isRegularFile(lib.resolve("kotlin-compiler.jar")) ? distribution(lib) : jars(lib));
        }
        return check(jars, setting);
    }

    private static List<Path> distribution(Path lib) {
        return DISTRIBUTION.stream().map(lib::resolve).filter(Files::isRegularFile).toList();
    }

    private static List<Path> jars(Path directory) throws IOException {
        try (var files = Files.list(directory)) {
            return files.filter(file -> file.toString().endsWith(".jar") && Files.isRegularFile(file)).sorted().toList();
        }
    }

    private static Compiler check(List<Path> jars, String origin) throws IOException {
        Path compiler = null;
        Path stdlib = null;
        for (Path jar : jars) {
            if (STDLIB.matcher(jar.getFileName().toString()).matches()) stdlib = jar;
            try (var zip = new ZipFile(jar.toFile())) {
                var entry = zip.getEntry("META-INF/compiler.version");
                if (entry == null || zip.getEntry("org/jetbrains/kotlin/cli/jvm/K2JVMCompiler.class") == null) continue;
                String version = new String(zip.getInputStream(entry).readAllBytes(), StandardCharsets.UTF_8).strip();
                if (!SUPPORTED.matcher(version).matches()) {
                    throw new EnvironmentException("the Kotlin compiler " + version + " of " + origin + " (" + jar
                            + ") is not supported, expected 2.5 or 2.4; " + SETUP);
                }
                compiler = jar;
            }
        }
        if (compiler == null || stdlib == null) {
            throw new EnvironmentException(origin + " has no " + (compiler == null ? "Kotlin compiler" : "kotlin-stdlib JAR") + "; " + SETUP);
        }
        return new Compiler(List.copyOf(jars), stdlib);
    }

    private static Compiler maven(Path repository) throws IOException {
        Path versions = repository.resolve(Path.of("org", "jetbrains", "kotlin", EMBEDDABLE));
        var found = new ArrayList<String>();
        if (Files.isDirectory(versions)) {
            try (var directories = Files.list(versions)) {
                directories.map(directory -> directory.getFileName().toString())
                        .filter(version -> Files.isRegularFile(versions.resolve(version).resolve(EMBEDDABLE + "-" + version + ".jar")))
                        .forEach(found::add);
            }
        }
        if (found.isEmpty()) throw new EnvironmentException("could not find a Kotlin compiler; " + SETUP);
        var version = found.stream().filter(v -> v.matches("2\\.[45]\\.\\d+")).max(Comparator.comparingInt(CompilerLocator::order));
        if (version.isEmpty()) {
            throw new EnvironmentException("the Kotlin compiler " + String.join(", ", found.stream().sorted().toList()) + " of "
                    + versions + " is not supported, expected 2.5 or 2.4; " + SETUP);
        }
        var jars = new LinkedHashMap<String, Path>();
        collect(repository, "org.jetbrains.kotlin", EMBEDDABLE, version.get(), jars);
        return check(List.copyOf(jars.values()), versions.toString());
    }

    private static int order(String version) {
        String[] parts = version.split("\\.");
        return Integer.parseInt(parts[1]) * 100_000 + Integer.parseInt(parts[2]);
    }

    /** The runtime dependencies. The first version of an artifact is the nearest one, as for Maven. */
    private static void collect(Path repository, String group, String artifact, String version, Map<String, Path> jars)
            throws IOException {
        record Coordinates(String group, String artifact, String version) {}
        var pending = new ArrayList<>(List.of(new Coordinates(group, artifact, version)));
        for (int i = 0; i < pending.size(); i++) {
            Coordinates next = pending.get(i);
            if (jars.containsKey(next.artifact())) continue;
            Path directory = repository.resolve(next.group().replace('.', '/')).resolve(next.artifact()).resolve(next.version());
            String name = next.artifact() + "-" + next.version();
            Path jar = directory.resolve(name + ".jar");
            Path pom = directory.resolve(name + ".pom");
            if (!Files.isRegularFile(jar) || !Files.isRegularFile(pom)) {
                throw new EnvironmentException("the Kotlin compiler in " + repository + " needs " + next.group() + ":"
                        + next.artifact() + ":" + next.version() + "; " + SETUP);
            }
            jars.put(next.artifact(), jar);
            String text = Files.readString(pom).replaceAll("(?s)<dependencyManagement>.*?</dependencyManagement>", "");
            var dependencies = DEPENDENCY.matcher(text);
            while (dependencies.find()) {
                String scope = tag(dependencies.group(1), "scope");
                if ("true".equals(tag(dependencies.group(1), "optional")) || "test".equals(scope) || "provided".equals(scope)) continue;
                var dependency = new Coordinates(tag(dependencies.group(1), "groupId"), tag(dependencies.group(1), "artifactId"),
                        tag(dependencies.group(1), "version"));
                if (dependency.version() != null && !dependency.version().contains("$")) pending.add(dependency);
            }
        }
    }

    private static String tag(String xml, String name) {
        var matcher = Pattern.compile("<" + name + ">\\s*([^<]*?)\\s*</" + name + ">").matcher(xml);
        return matcher.find() ? matcher.group(1) : null;
    }
}
