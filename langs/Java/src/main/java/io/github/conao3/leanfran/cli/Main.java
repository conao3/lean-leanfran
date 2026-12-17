package io.github.conao3.leanfran.cli;

import io.github.conao3.leanfran.Lean;
import io.github.conao3.leanfran.rt.Json;
import java.io.IOException;
import java.nio.ByteBuffer;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.InvalidPathException;
import java.nio.file.Path;
import java.util.List;
import java.util.Map;

/** JDK-only entry point for the compiler's scan/translate protocol. */
public final class Main {
    private Main() {}

    public static void main(String[] args) {
        System.exit(run(args));
    }

    private static int error(int code, String message) {
        System.err.println("leanfran: " + message);
        return code;
    }

    private static boolean help(String arg) {
        return arg.equals("-h") || arg.equals("--help");
    }

    private static boolean version(String env, String kind, String expected) {
        String actual = System.getenv(env);
        if (expected.equals(actual)) return true;
        if (actual == null) {
            error(255, "run leanfran --lang java sync, check or status in the Java project");
        } else {
            error(255, "compiler " + kind + " version \"" + actual + "\", expected " + expected
                    + "; use a matching leanfran-java JAR");
        }
        return false;
    }

    private static int run(String[] args) {
        String usage = "usage: leanfran-java <command>";
        if (args.length == 0) {
            System.err.println(usage);
            return 252;
        }
        String command = args[0];
        if (args.length == 1 && command.equals("--version")) {
            System.out.println(Lean.VERSION);
            return 0;
        }
        if (args.length == 1 && help(command)) {
            System.out.println(usage);
            return 0;
        }
        if (List.of("sync", "check", "status").contains(command)) {
            return error(255, "the leanfran compiler that ran this module tool is older than leanfran-java "
                    + Lean.VERSION + "; update the compiler");
        }
        if (!command.equals("scan") && !command.equals("translate")) {
            return error(252, "unknown command '" + command + "'");
        }
        if (args.length == 2 && help(args[1])) {
            System.out.println("usage: leanfran-java " + command);
            return 0;
        }
        if (!version("LEANFRAN_VERSION", "release", Lean.VERSION)
                || !version("LEANFRAN_GENERATOR_VERSION", "generator", Lean.GENERATOR_VERSION)
                || !version("LEANFRAN_LEAN_VERSION", "Lean", Lean.LEAN_VERSION)) return 255;
        if (args.length > 1) return error(252, "unknown option '" + args[1] + "' for " + command);

        Object value;
        try {
            var input = ByteBuffer.wrap(System.in.readAllBytes());
            value = Json.parse(StandardCharsets.UTF_8.newDecoder().decode(input).toString());
        } catch (IOException | IllegalArgumentException e) {
            return error(252, "the input of " + command + " is not JSON: " + e.getMessage());
        }
        if (!(value instanceof Map<?, ?> input) || !(input.get("root") instanceof String dir) || dir.isEmpty()) {
            return error(252, "the input of " + command + " must be an object with the string \"root\"");
        }
        try {
            Path root = Path.of(dir).toAbsolutePath().normalize();
            if (!Files.isDirectory(root)) return error(254, "not a directory: " + root);
            if (command.equals("scan")) {
                System.out.println(Json.write(Scanner.scan(root, input.get("config"))));
            } else {
                if (!(input.get("scan") instanceof Map) || !(input.get("blocks") instanceof Map)) {
                    return error(252, "the input of translate must contain scan and blocks objects");
                }
                System.out.println(Json.write(Translation.translate(root, (Map<?, ?>) input.get("scan"),
                        (Map<?, ?>) input.get("blocks"))));
            }
            return 0;
        } catch (InvalidPathException | IOException e) {
            return error(254, e.getMessage());
        } catch (Scanner.SourceError e) {
            System.err.println(e.getMessage());
            return 254;
        } catch (IllegalStateException | NoClassDefFoundError e) {
            return error(255, "use a JDK with jdk.compiler: " + e.getMessage());
        }
    }
}
