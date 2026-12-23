package io.github.conao3.leanfran.kotlin.cli;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

/** Splits Kotlin source into tokens, without comments. The templates of a string are part of its token. */
final class Lexer {
    enum Kind { NAME, QUOTED_NAME, STRING, OTHER }

    /**
     * A token of the offsets {@code start} to {@code end}. A string has {@code dollars} before its quotes, its content
     * from {@code open} to {@code close}, and the offset of its first template or -1.
     */
    record Token(Kind kind, String text, int start, int end, int dollars, boolean raw, int open, int close,
            int template) {
        boolean is(String other) {
            return kind != Kind.STRING && kind != Kind.QUOTED_NAME && text.equals(other);
        }

        boolean name() {
            return kind == Kind.NAME || kind == Kind.QUOTED_NAME;
        }
    }

    private final SourceFile file;
    private final String text;
    private int at;

    private Lexer(SourceFile file) {
        this.file = file;
        text = file.text;
    }

    static List<Token> tokens(SourceFile file) {
        var lexer = new Lexer(file);
        if (lexer.text.startsWith("#!")) lexer.skipLine();
        var tokens = new ArrayList<Token>();
        for (Token token = lexer.next(); token != null; token = lexer.next()) tokens.add(token);
        return tokens;
    }

    /** The index of the token that closes each bracket, and -1 for the other tokens. */
    static int[] brackets(SourceFile file, List<Token> tokens) {
        var match = new int[tokens.size()];
        Arrays.fill(match, -1);
        var open = new int[tokens.size()];
        int depth = 0;
        for (int i = 0; i < match.length; i++) {
            Token token = tokens.get(i);
            if (token.is("(") || token.is("[") || token.is("{")) {
                open[depth++] = i;
            } else if (token.is(")") || token.is("]") || token.is("}")) {
                String opening = token.is(")") ? "(" : token.is("]") ? "[" : "{";
                if (depth == 0 || !tokens.get(open[depth - 1]).is(opening)) {
                    throw file.error(token.start(), "unexpected '" + token.text() + "'");
                }
                match[open[--depth]] = i;
            }
        }
        if (depth > 0) {
            Token token = tokens.get(open[depth - 1]);
            throw file.error(token.start(), "'" + token.text() + "' is not closed");
        }
        return match;
    }

    static boolean nameStart(char c) {
        return Character.isLetter(c) || c == '_';
    }

    static boolean namePart(char c) {
        return Character.isLetterOrDigit(c) || c == '_';
    }

    private boolean at(String s) {
        return text.startsWith(s, at);
    }

    private boolean lineEnd() {
        return at == text.length() || text.charAt(at) == '\n' || text.charAt(at) == '\r';
    }

    private void skipLine() {
        while (!lineEnd()) at++;
    }

    private void skipComment() {
        int start = at;
        int depth = 0;
        do {
            if (at == text.length()) throw file.error(start, "the comment is not closed");
            if (at("/*")) {
                depth++;
                at += 2;
            } else if (at("*/")) {
                depth--;
                at += 2;
            } else {
                at++;
            }
        } while (depth > 0);
    }

    private Token token(Kind kind, int start) {
        return new Token(kind, text.substring(start, at), start, at, 0, false, start, at, -1);
    }

    private Token next() {
        while (at < text.length()) {
            int start = at;
            char c = text.charAt(at);
            if (Character.isWhitespace(c)) {
                at++;
            } else if (at("//")) {
                skipLine();
            } else if (at("/*")) {
                skipComment();
            } else if (c == '"') {
                return string(0);
            } else if (c == '$') {
                while (at("$")) at++;
                if (at("\"")) return string(at - start);
                return token(Kind.OTHER, start);
            } else if (c == '\'') {
                character();
                return token(Kind.OTHER, start);
            } else if (c == '`') {
                quotedName();
                return new Token(Kind.QUOTED_NAME, text.substring(start + 1, at - 1), start, at, 0, false, start, at, -1);
            } else if (nameStart(c)) {
                while (at < text.length() && namePart(text.charAt(at))) at++;
                return token(Kind.NAME, start);
            } else if (Character.isDigit(c)) {
                while (at < text.length() && namePart(text.charAt(at))) at++;
                return token(Kind.OTHER, start);
            } else {
                at += at("::") ? 2 : 1;
                return token(Kind.OTHER, start);
            }
        }
        return null;
    }

    private void quotedName() {
        int start = at++;
        while (!lineEnd() && !at("`")) at++;
        if (lineEnd() || at == start + 1) throw file.error(start, "the name in backquotes is not closed");
        at++;
    }

    private void character() {
        int start = at++;
        while (!lineEnd() && !at("'")) at += at("\\") ? 2 : 1;
        at = Math.min(at, text.length());
        if (lineEnd()) throw file.error(start, "the character literal is not closed");
        at++;
    }

    private Token string(int dollars) {
        int start = at - dollars;
        boolean raw = at("\"\"\"");
        at += raw ? 3 : 1;
        int open = at;
        int template = -1;
        while (true) {
            if (raw ? at == text.length() : lineEnd()) throw file.error(start, "the string is not closed");
            char c = text.charAt(at);
            if (c == '"') {
                if (!raw) break;
                int quotes = at;
                while (at("\"")) at++;
                // Further quotes before the last three are content.
                if (at - quotes >= 3) {
                    at -= 3;
                    break;
                }
            } else if (c == '\\' && !raw) {
                at++;
                if (lineEnd()) throw file.error(start, "the string is not closed");
                at++;
            } else if (c == '$') {
                int first = at;
                while (at("$")) at++;
                if (at - first < Math.max(dollars, 1) || at == text.length()) continue;
                char after = text.charAt(at);
                boolean quoted = after == '`' && quotedNameFollows();
                if (after != '{' && !nameStart(after) && !quoted) continue;
                if (template < 0) template = at - Math.max(dollars, 1);
                if (after == '{') skipTemplate();
                else if (quoted) quotedName();
            } else {
                at++;
            }
        }
        int close = at;
        at += raw ? 3 : 1;
        return new Token(Kind.STRING, text.substring(start, at), start, at, dollars, raw, open, close, template);
    }

    private boolean quotedNameFollows() {
        int end = at + 1;
        while (end < text.length() && "`\r\n".indexOf(text.charAt(end)) < 0) end++;
        return end > at + 1 && text.startsWith("`", end);
    }

    private void skipTemplate() {
        int start = at;
        int depth = 0;
        do {
            Token token = next();
            if (token == null) throw file.error(start, "the template is not closed");
            if (token.is("{")) depth++;
            else if (token.is("}")) depth--;
        } while (depth > 0);
    }
}
