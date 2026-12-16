package io.github.conao3.leanfran;

/** A Lean computation represented as an error or a value. */
public sealed interface Except<E, A> permits Except.Err, Except.Ok {
    record Err<E, A>(E error) implements Except<E, A> {
        public Err {
            error = Lean.require(error, "Except.Err.error");
        }
    }

    record Ok<E, A>(A value) implements Except<E, A> {
        public Ok {
            value = Lean.require(value, "Except.Ok.value");
        }
    }
}
