package io.github.conao3.leanfran.kotlin.cli;

import java.util.ArrayList;
import java.util.List;
import java.util.Map;

/** The {@code translate} command. */
final class Translate {
    private Translate() {}

    static Map<String, Object> translate(Map<?, ?> scan) {
        var functions = new ArrayList<Map<String, Object>>();
        for (Object item : scan.get("functions") instanceof List<?> list ? list : List.of()) {
            // The translation of a function starts here; until then, each has the error of an unsupported one.
            if (!(item instanceof Map<?, ?> function) || !(function.get("id") instanceof String id)
                    || !(function.get("origin") instanceof Map<?, ?> origin)) {
                throw new IllegalArgumentException("expected functions with an id and an origin");
            }
            String message = function.get("data") instanceof Map<?, ?> data && data.get("error") instanceof String error
                    ? error : "the translation of Kotlin functions is not supported yet";
            functions.add(Map.of("id", id, "model", "LeanKotlinModel." + id, "error", Map.of("file", origin.get("file"),
                    "line", origin.get("line"), "column", origin.get("column"), "message", message)));
        }
        return Map.of("format", 1, "modules", List.of(), "aggregates", List.of(), "functions", functions);
    }
}
