package io.github.conao3.leanfran;

import java.util.Objects;
import java.util.concurrent.ExecutionException;
import java.util.concurrent.FutureTask;
import java.util.function.Supplier;

/** Utilities for invoking generated Lean code. */
public final class Leanfran {
    private Leanfran() {}

    /**
     * Runs an operation in a new platform thread with the requested stack-size hint.
     * The JVM may round or ignore the hint.
     *
     * @param <T> result type
     * @param bytes positive stack size in bytes
     * @param operation operation to run on the new thread
     * @return the result of the operation
     * @throws IllegalArgumentException if the size is not positive
     * @throws IllegalStateException if interrupted while waiting for the result
     */
    public static <T> T withStack(long bytes, Supplier<T> operation) {
        if (bytes <= 0) {
            throw new IllegalArgumentException("stack size must be positive");
        }
        Objects.requireNonNull(operation);
        FutureTask<T> task = new FutureTask<>(operation::get);
        new Thread(null, task, "leanfran", bytes).start();
        try {
            return task.get();
        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
            throw new IllegalStateException("interrupted while waiting for Lean", e);
        } catch (ExecutionException e) {
            Throwable cause = e.getCause();
            if (cause instanceof RuntimeException failure) {
                throw failure;
            }
            if (cause instanceof Error failure) {
                throw failure;
            }
            throw new IllegalStateException("Lean operation failed", cause);
        }
    }
}
