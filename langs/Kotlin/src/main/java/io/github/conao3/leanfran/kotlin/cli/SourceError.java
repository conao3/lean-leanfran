package io.github.conao3.leanfran.kotlin.cli;

/** An error at a one-based line and code-point column of a project file. */
final class SourceError extends RuntimeException {
    private static final long serialVersionUID = 1L;

    final String reason;

    SourceError(String file, int line, int column, String message) {
        super(file + ":" + line + ":" + column + ": error: " + message);
        reason = message;
    }
}
