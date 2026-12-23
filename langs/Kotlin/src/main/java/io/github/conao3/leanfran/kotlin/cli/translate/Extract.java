package io.github.conao3.leanfran.kotlin.cli.translate;

import io.github.conao3.leanfran.rt.Json;
import java.io.FileDescriptor;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.PrintStream;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import org.jetbrains.kotlin.cli.common.messages.CompilerMessageSeverity;
import org.jetbrains.kotlin.cli.common.messages.CompilerMessageSourceLocation;
import org.jetbrains.kotlin.cli.common.messages.MessageCollector;
import org.jetbrains.kotlin.cli.jvm.K2JVMCompiler;
import org.jetbrains.kotlin.config.Services;

/**
 * Runs the compiler with the arguments of the standard input, and prints its errors.
 * It is the only class that refers to the compiler, and runs in a process of its own.
 */
public final class Extract {
    private Extract() {}

    private static final class Collector implements MessageCollector {
        final List<Map<String, Object>> errors = new ArrayList<>();

        @Override
        public void clear() {}

        @Override
        public boolean hasErrors() {
            return !errors.isEmpty();
        }

        @Override
        public void report(CompilerMessageSeverity severity, String message, CompilerMessageSourceLocation location) {
            if (!severity.isError()) return;
            var error = new LinkedHashMap<String, Object>();
            error.put("severity", severity.name());
            error.put("message", message);
            if (location != null) {
                error.put("path", location.getPath());
                error.put("at", location.getLine() + ":" + location.getColumn() + "-" + location.getLineEnd() + ":"
                        + location.getColumnEnd());
            }
            errors.add(error);
        }
    }

    public static void main(String[] argv) throws IOException {
        var out = new PrintStream(new FileOutputStream(FileDescriptor.out), true, StandardCharsets.UTF_8);
        // Nothing but the result is written to the standard output.
        System.setOut(System.err);
        var input = (List<?>) Json.parse(new String(System.in.readAllBytes(), StandardCharsets.UTF_8));
        var collector = new Collector();
        var compiler = new K2JVMCompiler();
        var arguments = compiler.createArguments();
        compiler.parseArguments(input.stream().map(String.class::cast).toArray(String[]::new), arguments);
        String exit = compiler.exec(collector, Services.EMPTY, arguments).name();
        out.println(Json.write(Map.of("exit", exit, "errors", collector.errors)));
        System.exit(0);
    }
}
