package io.github.conao3.leanfran.kotlin.cli;

import java.io.IOException;
import java.nio.ByteBuffer;
import java.nio.CharBuffer;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.Arrays;

/** The text of a Kotlin file without its byte order mark, with the line breaks as written. */
final class SourceFile {
    record Position(int line, int column) {}

    final String path;
    final String text;
    private final int[] lines;

    private SourceFile(String path, String text) {
        this.path = path;
        this.text = text;
        var starts = new int[text.length() + 1];
        int count = 1;
        for (int i = 0; i < text.length(); i++) {
            char c = text.charAt(i);
            if (c == '\n' || c == '\r' && !text.startsWith("\n", i + 1)) starts[count++] = i + 1;
        }
        lines = Arrays.copyOf(starts, count);
    }

    static SourceFile read(Path root, String path) throws IOException {
        var bytes = ByteBuffer.wrap(Files.readAllBytes(root.resolve(path)));
        var chars = CharBuffer.allocate(bytes.remaining() + 1);
        var result = StandardCharsets.UTF_8.newDecoder().decode(bytes, chars, true);
        String text = chars.flip().toString();
        var file = new SourceFile(path, text.startsWith("\uFEFF") ? text.substring(1) : text);
        if (result.isError()) throw file.error(file.text.length(), "invalid UTF-8");
        return file;
    }

    /** The text that the compiler reads: LF for CRLF and CR. */
    String normalized() {
        return Hashes.normalize(text);
    }

    Position position(int offset) {
        int row = Arrays.binarySearch(lines, offset);
        if (row < 0) row = -row - 2;
        return new Position(row + 1, text.codePointCount(lines[row], offset) + 1);
    }

    SourceError error(int offset, String message) {
        var at = position(offset);
        return new SourceError(path, at.line(), at.column(), message);
    }
}
