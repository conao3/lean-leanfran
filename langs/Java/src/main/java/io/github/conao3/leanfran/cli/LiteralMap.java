package io.github.conao3.leanfran.cli;

import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.List;

/** Map UTF-8 offsets in javac's literal value back to one-based code-point columns. */
final class LiteralMap {
    private final List<List<Integer>> entries = new ArrayList<>();
    private final StringBuilder decoded = new StringBuilder();
    private int bytes;

    private void mark(int line, int column) {
        if (!entries.isEmpty() && entries.getLast().getFirst() == bytes) entries.removeLast();
        entries.add(List.of(bytes, line, column));
    }

    private void append(String s) {
        bytes += s.getBytes(StandardCharsets.UTF_8).length;
        decoded.append(s);
    }

    private void row(String raw, int line, int column, boolean newline) {
        mark(line, column);
        int start = 0;
        for (int i = 0; i < raw.length();) {
            if (raw.charAt(i) != '\\') {
                if (raw.charAt(i) == '"' && raw.startsWith("\"\"\"", i)) {
                    throw new IllegalArgumentException("expected a single literal");
                }
                i++;
                continue;
            }
            append(raw.substring(start, i));
            column += raw.codePointCount(start, i);
            int escape = i++;
            if (i == raw.length() && newline) return; // text block line continuation
            char ch = raw.charAt(i++);
            if (ch == 'u') {
                while (i < raw.length() && raw.charAt(i) == 'u') i++;
                int code = Integer.parseInt(raw, i, i + 4, 16);
                i += 4;
                append(Character.toString(code));
            } else {
                if (ch >= '0' && ch <= '7') {
                    int end = Math.min(raw.length(), i + (ch <= '3' ? 2 : 1));
                    while (i < end && raw.charAt(i) >= '0' && raw.charAt(i) <= '7') i++;
                }
                append(raw.substring(escape, i).translateEscapes());
            }
            column += i - escape;
            mark(line, column);
            start = i;
        }
        append(raw.substring(start));
        if (newline) append("\n");
    }

    static List<List<Integer>> of(String literal, String value, int line, int column) {
        var result = new LiteralMap();
        if (literal.startsWith("\"\"\"")) {
            String raw = literal.replace("\r\n", "\n").replace('\r', '\n');
            String body = raw.substring(raw.indexOf('\n') + 1, raw.length() - 3);
            String[] rows = body.split("\n", -1);
            String[] stripped = body.stripIndent().split("\n", -1);
            for (int i = 0; i < rows.length; i++) {
                int indent = rows[i].indexOf(stripped[i]);
                result.row(stripped[i], line + i + 1, indent + 1, i + 1 < rows.length);
            }
        } else {
            String body = literal.substring(1, literal.length() - 1);
            if (body.indexOf('\n') >= 0) throw new IllegalArgumentException("expected a single literal");
            result.row(body, line, column + 1, false);
        }
        if (!value.contentEquals(result.decoded)) throw new IllegalArgumentException("expected a single literal");
        return result.entries;
    }
}
