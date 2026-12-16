package io.github.conao3.leanfran.rt;

public final class InternalPanic extends RuntimeException {
    private static final long serialVersionUID = 1L;

    public InternalPanic(String message) {
        super(message);
    }
}
