package io.github.conao3.leanfran.kotlin.cli.translate;

/** A failure of the environment, for which the command ends with status 255. */
public final class EnvironmentException extends RuntimeException {
    private static final long serialVersionUID = 1L;

    EnvironmentException(String message) {
        super(message);
    }
}
