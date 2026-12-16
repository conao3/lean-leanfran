package io.github.conao3.leanfran;

import java.util.Objects;

/** A value did not meet the requirements of a generated Lean API. */
public final class ValidationException extends IllegalArgumentException {
    private static final long serialVersionUID = 1L;
    /** The location of the rejected value. */
    private final String path;

    /**
     * Reports a failed boundary check.
     *
     * @param path location of the rejected value
     * @param message reason the value was rejected
     */
    public ValidationException(String path, String message) {
        super(Objects.requireNonNull(message));
        this.path = Objects.requireNonNull(path);
    }

    /** {@return the path to the argument, field, or proof that failed validation} */
    public String path() {
        return path;
    }
}
