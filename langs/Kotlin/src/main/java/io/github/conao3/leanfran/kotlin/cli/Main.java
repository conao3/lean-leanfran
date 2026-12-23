package io.github.conao3.leanfran.kotlin.cli;

import io.github.conao3.leanfran.kotlin.Lean;
import io.github.conao3.leanfran.kotlin.cli.translate.EnvironmentException;
import io.github.conao3.leanfran.rt.Json;
import java.io.FileDescriptor;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.PrintStream;
import java.nio.ByteBuffer;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.InvalidPathException;
import java.nio.file.Path;
import java.util.Map;

/** Entry point of the scan and translate commands, which need the JDK and the two leanfran JARs only. */
public final class Main {
    private Main() {}

    public static void main(String[] args) {
        // The compiler reads UTF-8 in every locale.
        System.setOut(new PrintStream(new FileOutputStream(FileDescriptor.out), true, StandardCharsets.UTF_8));
        System.setErr(new PrintStream(new FileOutputStream(FileDescriptor.err), true, StandardCharsets.UTF_8));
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
            error(255, "run leanfran --lang kotlin sync, check or status in the Kotlin project");
        } else {
            error(255, "compiler " + kind + " version \"" + actual + "\", expected " + expected
                    + "; use a matching leanfran-kotlin JAR");
        }
        return false;
    }

    private static int run(String[] args) {
        String usage = "usage: leanfran-kotlin <command>";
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
        if (!command.equals("scan") && !command.equals("translate")) {
            return error(252, "unknown command '" + command + "'");
        }
        if (args.length == 2 && help(args[1])) {
            System.out.println("usage: leanfran-kotlin " + command);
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
                if (!(input.get("scan") instanceof Map<?, ?> scan) || !(input.get("blocks") instanceof Map<?, ?> blocks)) {
                    return error(252, "the input of translate must contain scan and blocks objects");
                }
                Map<?, ?> config = input.get("config") instanceof Map<?, ?> table ? table : Map.of();
                System.out.println(Json.write(Translate.translate(root, scan, blocks, config)));
            }
            return 0;
        } catch (EnvironmentException e) {
            return error(255, e.getMessage());
        } catch (InvalidPathException | IOException e) {
            return error(254, e.getMessage());
        } catch (SourceError e) {
            System.err.println(e.getMessage());
            return 254;
        } catch (IllegalArgumentException e) {
            return error(252, e.getMessage());
        }
    }
}
