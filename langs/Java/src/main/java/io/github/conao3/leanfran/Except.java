package io.github.conao3.leanfran;

/**
 * A Lean computation represented as an error or a value.
 *
 * @param <E> error type
 * @param <A> result type
 */
public sealed interface Except<E, A> permits Except.Err, Except.Ok {
    /**
     * A failure result.
     *
     * @param <E> error type
     * @param <A> result type
     * @param error the returned error
     */
    record Err<E, A>(E error) implements Except<E, A> {
        /**
         * Constructs a failure result.
         *
         * @param error the returned error
         * @throws ValidationException if the error is null
         */
        public Err {
            error = Lean.require(error, "Except.Err.error");
        }
    }

    /**
     * A success result.
     *
     * @param <E> error type
     * @param <A> result type
     * @param value the returned value
     */
    record Ok<E, A>(A value) implements Except<E, A> {
        /**
         * Constructs a success result.
         *
         * @param value the returned value
         * @throws ValidationException if the value is null
         */
        public Ok {
            value = Lean.require(value, "Except.Ok.value");
        }
    }
}
