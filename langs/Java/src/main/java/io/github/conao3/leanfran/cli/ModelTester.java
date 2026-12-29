package io.github.conao3.leanfran.cli;

import io.github.conao3.leanfran.Ensure;
import io.github.conao3.leanfran.LeanSpec;
import io.github.conao3.leanfran.Model;
import io.github.conao3.leanfran.Nat;
import io.github.conao3.leanfran.rt.InternalPanic;
import io.github.conao3.leanfran.rt.Json;
import java.io.IOException;
import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Method;
import java.lang.reflect.Modifier;
import java.math.BigInteger;
import java.net.URL;
import java.net.URLClassLoader;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.List;
import java.util.Map;
import java.util.Random;
import java.util.TreeMap;
import javax.tools.ToolProvider;

/** Compile the current project, then test its marked methods against unreplaced Lean bodies. */
public final class ModelTester {
    private final Map<String, Method> specs = new TreeMap<>();
    private final Map<String, Method> hosts = new TreeMap<>();
    private final long seed = Long.parseLong(System.getenv().getOrDefault("LEANFRAN_SEED", "1"));
    private final int runs = Integer.parseInt(System.getenv().getOrDefault("LEANFRAN_RUNS", "200"));

    private record Failure(String label, String reason, String details) {
        boolean same(Failure other) {
            return other != null && label.equals(other.label) && reason.equals(other.reason);
        }
    }

    private static final Failure DISCARD = new Failure("requires", "discard", "");

    private static boolean fresh(Path root, List<?> blocks) throws IOException, InterruptedException {
        Path manifest = root.resolve("leanfran.manifest.json");
        if (!Files.isRegularFile(manifest) || blocks.isEmpty()) return false;
        var json = (Map<?, ?>) Json.parse(Files.readString(manifest));
        if (!(json.get("languages") instanceof Map<?, ?> langs) || !(langs.get("java") instanceof Map<?, ?> section)
                || !(section.get("blocks") instanceof List<?> saved)) return false;
        boolean usesModels = blocks.stream().anyMatch(o -> ((Map<?, ?>) o).containsKey("needs_models"));
        if (usesModels) {
            // Late blocks include model dependencies in the manifest hash. Ask the compiler to compare them.
            String cli = System.getenv().getOrDefault("LEANFRAN_CLI", "leanfran");
            var status = new ProcessBuilder(cli, "--lang", "java", "status", "--output", "json")
                    .redirectError(ProcessBuilder.Redirect.INHERIT).start();
            String text;
            try (var stream = status.getInputStream()) {
                text = new String(stream.readAllBytes(), java.nio.charset.StandardCharsets.UTF_8);
            }
            if (status.waitFor() > 1 || text.isBlank()) return false;
            var changes = (List<?>) ((Map<?, ?>) Json.parse(text)).get("blocks");
            return changes.stream().map(o -> (Map<?, ?>) o).noneMatch(b ->
                    Boolean.TRUE.equals(b.get("changed")) || "missing".equals(b.get("status")));
        }
        for (var item : blocks) {
            var b = (Map<?, ?>) item;
            boolean found = false;
            for (var entry : saved) {
                var old = (Map<?, ?>) entry;
                if (!b.get("name").equals(old.get("name")) || !b.get("hash").equals(old.get("hash"))) continue;
                var files = (List<?>) old.get("files");
                found = !files.isEmpty() && files.stream().allMatch(f -> Files.isRegularFile(root.resolve((String) f)));
            }
            if (!found) return false;
        }
        return true;
    }

    private static Map<?, ?> scan(Path root, String[] paths) throws IOException, InterruptedException {
        var config = paths.length == 0 ? Map.of() : Map.of("paths", List.of(paths));
        for (int attempt = 0; attempt <= 1; attempt++) {
            var scan = (Map<?, ?>) Scanner.scan(root, config);
            if (fresh(root, (List<?>) scan.get("blocks"))) return scan;
            if (attempt != 0 || !"1".equals(System.getenv("LEANFRAN_AUTO_SYNC"))) break;
            String cli = System.getenv().getOrDefault("LEANFRAN_CLI", "leanfran");
            var process = new ProcessBuilder(cli, "--lang", "java", "sync").inheritIO();
            process.environment().put("LEANFRAN_AUTO_SYNC", "0");
            if (process.start().waitFor() != 0) break;
        }
        throw new IOException("missing or stale Lean block; run 'leanfran --lang java sync'");
    }

    private boolean run(Path root, Path output, String[] paths) throws Exception {
        var scan = scan(root, paths);
        var args = new ArrayList<>(List.of("--release", "21", "-encoding", "UTF-8", "-proc:none",
                "-parameters", "-d", output.toString()));
        args.addAll(((List<?>) ((Map<?, ?>) scan.get("data")).get("sources")).stream().map(Object::toString).toList());
        args.addAll(((List<?>) scan.get("stray")).stream().map(Object::toString).toList());
        if (ToolProvider.getSystemJavaCompiler().run(null, null, null, args.toArray(String[]::new)) != 0) return false;
        try (var loader = new URLClassLoader(new URL[]{output.toUri().toURL()}, ModelTester.class.getClassLoader())) {
            for (var item : (List<?>) scan.get("blocks")) {
                var job = (Map<?, ?>) ((Map<?, ?>) item).get("job");
                Class<?> facade = loader.loadClass(job.get("path") + "." + job.get("facade"));
                for (Method m : facade.getDeclaredMethods()) {
                    LeanSpec spec = m.getAnnotation(LeanSpec.class);
                    if (spec != null && specs.put(spec.value(), m) != null) {
                        throw new IOException("ambiguous Lean spec: " + spec.value());
                    }
                }
            }
            for (var item : (List<?>) scan.get("functions")) {
                String id = (String) ((Map<?, ?>) item).get("id");
                String[] parts = id.split("#");
                for (Method m : loader.loadClass(parts[0]).getDeclaredMethods()) {
                    if (m.getName().equals(parts[1]) && m.isAnnotationPresent(Model.class)) hosts.put(id, m);
                }
                if (!hosts.containsKey(id)) throw new IOException("missing @Model method " + id);
            }
            if (hosts.isEmpty()) throw new IOException("no @Model methods found");
            boolean passed = true;
            for (var entry : hosts.entrySet()) {
                try {
                    passed &= test(entry.getKey(), entry.getValue());
                } catch (ReflectiveOperationException | RuntimeException e) {
                    System.err.println(entry.getKey() + " [model]: failed: " + e.getMessage());
                    passed = false;
                }
            }
            return passed;
        }
    }

    public static void main(String[] paths) throws Exception {
        Path root = Path.of("").toRealPath();
        Path tmp = Files.createTempDirectory(Files.createDirectories(root.resolve(".leanfran/java")), "models-");
        boolean ok;
        try {
            ok = new ModelTester().run(root, tmp, paths);
        } catch (IOException e) {
            System.err.println("leanfran: " + e.getMessage());
            ok = false;
        } finally {
            try (var files = Files.walk(tmp)) {
                for (Path path : files.sorted(Comparator.reverseOrder()).toList()) Files.delete(path);
            }
        }
        if (!ok) System.exit(1);
    }

    private static String reason(Throwable e) {
        Throwable cause = e instanceof InvocationTargetException ? e.getCause() : e;
        if (cause instanceof InternalPanic) {
            String message = cause.getMessage().replaceFirst("^PANIC at .*?:[0-9]+:[0-9]+: ", "");
            return "panic: " + message.substring(message.lastIndexOf('\n') + 1);
        }
        return cause.toString();
    }

    private Object spec(String name, Method host, Object[] values) throws ReflectiveOperationException {
        var spec = specs.get(name);
        if (spec == null) throw new NoSuchMethodException(name);
        if (spec.getParameterCount() != values.length) throw new IllegalArgumentException("wrong number of arguments");
        Object[] args = values.clone();
        for (int i = 0; i < values.length; i++) {
            if (i < host.getParameterCount() && host.getAnnotatedParameterTypes()[i].isAnnotationPresent(Nat.class)
                    && spec.getParameterTypes()[i] == BigInteger.class && values[i] instanceof Number n
                    && !(n instanceof BigInteger)) args[i] = BigInteger.valueOf(n.longValue());
            if (!Inputs.compatible(spec.getGenericParameterTypes()[i], args[i])) {
                throw new IllegalArgumentException("argument " + i + " has a different type");
            }
        }
        return spec.invoke(null, args);
    }

    private Failure check(Method host, Object[] input) {
        Model model = host.getAnnotation(Model.class);
        String label = "requires";
        try {
            if (!model.requires().isEmpty() && !(boolean) spec(model.requires(), host, input)) return DISCARD;
            Object got;
            boolean failed = false;
            try {
                got = host.invoke(null, input);
            } catch (ReflectiveOperationException | RuntimeException e) {
                failed = true;
                got = "failed: " + reason(e);
            }
            if (!model.refines().isEmpty()) {
                label = "refines";
                Object expected = spec(model.refines(), host, input);
                if (failed || !expected.equals(got)) {
                    return new Failure(label, "mismatch", "expected: " + expected + ", got: " + got);
                }
            }
            for (Ensure ensure : model.ensures()) {
                label = ensure.name();
                Object[] args = Arrays.copyOf(input, input.length + 1);
                args[input.length] = got;
                if (failed || !(boolean) spec(ensure.value(), host, args)) {
                    return new Failure(label, ensure.value() + " does not hold", "got: " + got);
                }
            }
            return null;
        } catch (ReflectiveOperationException | RuntimeException e) {
            return new Failure(label, "the spec failed", "error: " + reason(e));
        }
    }

    private boolean test(String id, Method host) throws ReflectiveOperationException {
        if (!Modifier.isStatic(host.getModifiers()) || runs < 1) throw new IllegalArgumentException("invalid method or run count");
        Model contract = host.getAnnotation(Model.class);
        if (contract.refines().isEmpty() && contract.ensures().length == 0) {
            throw new IllegalArgumentException("expected refines or ensures");
        }
        var random = new Random(seed);
        var types = host.getGenericParameterTypes();
        int accepted = 0;
        long discarded = 0;
        while (accepted < runs) {
            Object[] values = new Object[types.length];
            for (int i = 0; i < types.length; i++) {
                boolean nat = host.getAnnotatedParameterTypes()[i].isAnnotationPresent(Nat.class);
                values[i] = Inputs.sample(types[i], random, accepted + discarded + i, nat, 0);
            }
            Failure failure = check(host, values);
            if (failure == DISCARD) {
                if (++discarded > 100L * runs) {
                    System.err.println(id + " [requires]: too many discarded inputs (seed " + seed + ", run " + accepted + ")");
                    return false;
                }
                continue;
            }
            if (failure == null) {
                accepted++;
                continue;
            }
            var input = new ArrayList<String>();
            for (int i = 0; i < types.length; i++) {
                boolean reduced;
                do {
                    reduced = false;
                    Object old = values[i];
                    for (Object smaller : Inputs.shrink(old)) {
                        values[i] = smaller;
                        Failure candidate = check(host, values);
                        if (failure.same(candidate)) {
                            failure = candidate;
                            reduced = true;
                            break;
                        }
                        values[i] = old;
                    }
                } while (reduced);
                input.add(host.getParameters()[i].getName() + "=" + values[i]);
            }
            System.err.printf("%s [%s]: %s (seed %d, run %d)%n  input: %s%n  %s%n",
                    id, failure.label(), failure.reason(), seed, accepted, String.join(", ", input), failure.details());
            return false;
        }
        return true;
    }
}
