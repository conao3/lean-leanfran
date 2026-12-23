package io.github.conao3.leanfran.kotlin.cli.translate;

import io.github.conao3.leanfran.ValidationException;
import io.github.conao3.leanfran.rt.Json;
import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.TreeMap;
import java.util.TreeSet;
import java.util.regex.Pattern;

/** The output of the extractor and the errors of the compiler, which name no class of the compiler. */
final class NeutralTree {
    /** Zero-based lines and UTF-16 columns. */
    record Range(int line, int column, int endLine, int endColumn) {
        private static final Pattern FORM = Pattern.compile("(-?\\d+):(-?\\d+)-(-?\\d+):(-?\\d+)");

        static Range parse(String text, int base) {
            var m = FORM.matcher(text == null ? "" : text);
            if (!m.matches()) return null;
            int line = Integer.parseInt(m.group(1)) - base;
            int column = Integer.parseInt(m.group(2)) - base;
            int endLine = Integer.parseInt(m.group(3)) - base;
            if (line < 0 || column < 0) return null;
            // The compiler leaves out the end of some errors.
            if (endLine < line) return new Range(line, column, line, column);
            return new Range(line, column, endLine, Integer.parseInt(m.group(4)) - base);
        }

        boolean contains(Range other) {
            return (line < other.line || line == other.line && column <= other.column)
                    && (other.endLine < endLine || other.endLine == endLine && other.endColumn <= endColumn);
        }
    }

    /** An error of the compiler. The range is null when it has no usable position. */
    record Problem(String path, Range at, String message) {}

    /** An object of the tree. */
    record Node(Map<?, ?> fields) {
        static Node parse(String text) {
            try {
                return new Node((Map<?, ?>) Json.parse(text));
            } catch (ValidationException e) {
                boolean deep = String.valueOf(e.getMessage()).contains("too many nested values");
                throw deep ? new IllegalArgumentException("expression too deep") : e;
            }
        }

        String text(String name) {
            return fields.get(name) instanceof String s ? s : null;
        }

        /** An absent flag is an error of the format, not the harmless value. */
        boolean flag(String name) {
            if (fields.get(name) instanceof Boolean b) return b;
            throw new IllegalArgumentException("the extracted tree has no " + name);
        }

        Node child(String name) {
            return fields.get(name) instanceof Map<?, ?> map ? new Node(map) : null;
        }

        List<Node> children(String name) {
            var result = new ArrayList<Node>();
            if (fields.get(name) instanceof List<?> items) {
                for (Object item : items) result.add(new Node((Map<?, ?>) item));
            }
            return result;
        }

        String kind() {
            return String.valueOf(text("n"));
        }

        Range at() {
            return Range.parse(text("at"), 0);
        }

        /** The nodes directly below this one. */
        List<Node> below() {
            var result = new ArrayList<Node>();
            for (var value : fields.values()) {
                if (value instanceof Map<?, ?> map) result.add(new Node(map));
                if (value instanceof List<?> items) {
                    for (Object item : items) if (item instanceof Map<?, ?> map) result.add(new Node(map));
                }
            }
            return result;
        }
    }

    /** What a statement may do beyond its value: assign variables, or leave it by a jump. */
    static final class Effects {
        final TreeSet<String> writes = new TreeSet<>();
        boolean returns;
        boolean jumps;

        static Effects of(Node node) {
            var effects = new Effects();
            effects.visit(node, 0);
            return effects;
        }

        private void visit(Node node, int loops) {
            switch (node.kind()) {
                case "return" -> returns = jumps = true;
                case "break", "continue" -> jumps |= Integer.parseInt(node.text("depth")) >= loops;
                case "assign" -> {
                    Node callee = node.child("target").child("callee");
                    if (callee != null && callee.text("sym") != null) writes.add(callee.text("sym"));
                }
                default -> {}
            }
            boolean loop = node.kind().equals("while") || node.kind().equals("dowhile");
            for (Node child : node.below()) visit(child, loop ? loops + 1 : loops);
        }
    }

    /** By path, so that the order does not depend on the directory of the project. */
    final Map<String, Node> files = new TreeMap<>();
    final List<Problem> problems = new ArrayList<>();

    NeutralTree(List<String> lines, List<?> errors) {
        for (String line : lines) {
            Node file = Node.parse(line);
            if (!Json.write(file.fields().get("format")).equals("1")) {
                throw new IllegalArgumentException("the extracted tree has another format");
            }
            files.put(file.text("path"), file);
        }
        for (Object item : errors) {
            Node error = new Node((Map<?, ?>) item);
            String message = error.text("message").lines().findFirst().orElse("error");
            problems.add(new Problem(error.text("path"), Range.parse(error.text("at"), 1), message));
        }
    }
}
