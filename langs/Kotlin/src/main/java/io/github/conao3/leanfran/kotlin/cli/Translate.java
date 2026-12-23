package io.github.conao3.leanfran.kotlin.cli;

import io.github.conao3.leanfran.kotlin.cli.translate.Translator;
import java.io.IOException;
import java.nio.file.Path;
import java.util.List;
import java.util.Map;

/** The {@code translate} command. */
final class Translate {
    private Translate() {}

    /** Starts a compiler only for a project with marked functions. {@code config} is the table {@code [embed.kotlin]}. */
    static Map<String, Object> translate(Path root, Map<?, ?> scan, Map<?, ?> blocks, Map<?, ?> config) throws IOException {
        if (!(scan.get("functions") instanceof List<?> functions) || functions.isEmpty()) {
            return Map.of("format", 1, "modules", List.of(), "aggregates", List.of(), "functions", List.of());
        }
        for (Object item : functions) {
            if (!(item instanceof Map<?, ?> function) || !(function.get("id") instanceof String)
                    || !(function.get("origin") instanceof Map) || !(function.get("data") instanceof Map)) {
                throw new IllegalArgumentException("expected functions with an id, an origin and data");
            }
        }
        if (!(scan.get("data") instanceof Map<?, ?> data) || !(data.get("sources") instanceof List)) {
            throw new IllegalArgumentException("expected the sources in the data of scan");
        }
        return Translator.translate(root, scan, blocks, config);
    }
}
