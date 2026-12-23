package io.github.conao3.leanfran.kotlin

/** A Lean `Except`. */
public sealed interface LeanExcept<out E, out A> {
    /**
     * A failed computation.
     *
     * @property error the reason
     */
    public class Error<out E>(public val error: E) : LeanExcept<E, Nothing> {
        override fun equals(other: Any?): Boolean = other is Error<*> && error == other.error

        override fun hashCode(): Int = 31 * error.hashCode()

        override fun toString(): String = "Error($error)"
    }

    /**
     * A successful computation.
     *
     * @property value the result
     */
    public class Ok<out A>(public val value: A) : LeanExcept<Nothing, A> {
        override fun equals(other: Any?): Boolean = other is Ok<*> && value == other.value

        override fun hashCode(): Int = 1 + 31 * value.hashCode()

        override fun toString(): String = "Ok($value)"
    }
}
