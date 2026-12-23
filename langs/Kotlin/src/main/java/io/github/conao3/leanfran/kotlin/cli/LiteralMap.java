package io.github.conao3.leanfran.kotlin.cli;

import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.List;

/** The value of a string literal, with the source offset of each of its UTF-16 units. */
final class LiteralMap {
    private final SourceFile file;
    private final StringBuilder value = new StringBuilder();
    private int[] offsets;
    private final int end;

    private LiteralMap(SourceFile file, int capacity, int end) {
        this.file = file;
        offsets = new int[capacity];
        this.end = end;
    }

    private void append(char c, int offset) {
        offsets[value.length()] = offset;
        value.append(c);
    }

    /** Decodes a literal without templates. */
    static LiteralMap of(SourceFile file, Lexer.Token literal) {
        String text = file.text;
        var map = new LiteralMap(file, literal.close() - literal.open(), literal.close());
        for (int i = literal.open(); i < literal.close();) {
            char c = text.charAt(i);
            if (c == '\r') { // Only raw strings have line breaks, which the compiler reads as LF.
                map.append('\n', i);
                i += text.startsWith("\n", i + 1) ? 2 : 1;
            } else if (c != '\\' || literal.raw()) {
                map.append(c, i++);
            } else {
                char escape = text.charAt(i + 1);
                int known = "tbnr'\"\\$".indexOf(escape);
                if (known >= 0) {
                    map.append("\t\b\n\r'\"\\$".charAt(known), i);
                    i += 2;
                } else {
                    if (escape != 'u' || i + 6 > literal.close() || !text.substring(i + 2, i + 6).matches("[0-9a-fA-F]{4}")) {
                        throw file.error(i, "unsupported escape in a string literal");
                    }
                    map.append((char) Integer.parseInt(text, i + 2, i + 6, 16), i);
                    i += 6;
                }
            }
        }
        for (int i = 0; i < map.value.length(); i++) {
            char c = map.value.charAt(i);
            if (Character.isHighSurrogate(c) && i + 1 < map.value.length()
                    && Character.isLowSurrogate(map.value.charAt(i + 1))) {
                i++;
            } else if (Character.isSurrogate(c)) {
                throw file.error(map.offsets[i], "an unpaired surrogate in a string literal");
            }
        }
        return map;
    }

    /** The string that the compiler writes to the class file. */
    String value() {
        return value.toString();
    }

    /** The length in the modified UTF-8 of class files, with two bytes for NUL and six outside the BMP. */
    static long classFileLength(String value) {
        return value.chars().mapToLong(c -> c != 0 && c < 0x80 ? 1 : c < 0x800 ? 2 : 3).sum();
    }

    private LiteralMap line(int from, int to, LiteralMap into) {
        for (int i = from; i < to; i++) into.append(value.charAt(i), offsets[i]);
        return into;
    }

    /** The value with LF for CRLF and CR, which escapes can write. */
    LiteralMap normalize() {
        var result = new LiteralMap(file, value.length(), end);
        for (int i = 0; i < value.length(); i++) {
            char c = value.charAt(i);
            result.append(c == '\r' ? '\n' : c, offsets[i]);
            if (c == '\r' && i + 1 < value.length() && value.charAt(i + 1) == '\n') i++;
        }
        return result;
    }

    private static boolean blank(String line) {
        return line.chars().allMatch(c -> c == ' ' || c == '\t');
    }

    /** The value without a blank first and last line and without the indentation that the other lines share. */
    LiteralMap trimIndent() {
        String[] rows = value.toString().split("\n", -1);
        int indent = Integer.MAX_VALUE;
        for (String row : rows) {
            if (blank(row)) continue;
            int width = 0;
            while (row.charAt(width) == ' ' || row.charAt(width) == '\t') width++;
            indent = Math.min(indent, width);
        }
        int first = blank(rows[0]) ? 1 : 0;
        int last = rows.length - (rows.length > first && blank(rows[rows.length - 1]) ? 1 : 0);
        // The end of the last line, for the position of an error after the text.
        int start = 0;
        int stop = end;
        for (int i = 0; i < last; i++) start += rows[i].length() + 1;
        if (last > first && start <= value.length()) stop = offsets[start - 1];
        var result = new LiteralMap(file, value.length(), stop);
        start = 0;
        for (int i = 0; i < last; i++) {
            int length = rows[i].length();
            if (i >= first) {
                line(start + Math.min(indent, length), start + length, result);
                if (i + 1 < last) line(start + length, start + length + 1, result);
            }
            start += length + 1;
        }
        return result;
    }

    /** {@code [UTF-8 offset, line, column]} wherever the text does not continue on the same source line. */
    List<List<Integer>> entries() {
        var entries = new ArrayList<List<Integer>>();
        int bytes = 0;
        int previous = -2;
        for (int i = 0; i < value.length();) {
            int offset = offsets[i];
            if (offset != previous + 1 || value.charAt(i - 1) == '\n') entries.add(entry(bytes, offset));
            int width = Character.charCount(value.codePointAt(i));
            bytes += value.substring(i, i + width).getBytes(StandardCharsets.UTF_8).length;
            previous = offsets[i + width - 1];
            // The second escape of a surrogate pair does not continue the first.
            if (previous != offset + width - 1) previous = -2;
            i += width;
        }
        if (value.isEmpty() || end != previous + 1 || value.charAt(value.length() - 1) == '\n') {
            entries.add(entry(bytes, end));
        }
        return entries;
    }

    private List<Integer> entry(int bytes, int offset) {
        var at = file.position(offset);
        return List.of(bytes, at.line(), at.column());
    }
}
