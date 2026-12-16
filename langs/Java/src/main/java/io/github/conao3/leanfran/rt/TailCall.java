package io.github.conao3.leanfran.rt;

/** An internal continuation returned by a generated core. */
public final class TailCall {
    final Fn fn;
    final Object closure;
    final Object[] args;

    TailCall(Fn fn, Object closure, Object[] args) {
        this.fn = fn;
        this.closure = closure;
        this.args = args;
    }
}
