package io.github.conao3.leanfran.kotlin

import io.github.conao3.leanfran.Leanfran as JavaLeanfran

/** Utilities for calls of generated Lean code. */
public object Leanfran {
    /**
     * Runs [operation] in a new thread with a stack of about [bytes] bytes, for deep recursion.
     *
     * @return the result of [operation], whose exceptions reach the caller unchanged
     * @throws IllegalArgumentException if [bytes] is not positive
     * @throws IllegalStateException if the caller is interrupted while it waits
     */
    public fun <T> withStack(bytes: Long, operation: () -> T): T =
        // The Java function wraps checked exceptions such as LeanIOException.
        JavaLeanfran.withStack(bytes) { runCatching(operation) }.getOrThrow()
}
