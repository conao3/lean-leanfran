package io.github.conao3.leanfran.rt;

public final class Closure extends RC {
    final Fn fn;
    final int arity;
    final Object[] fixed;

    Closure(Fn fn, int arity, Object[] fixed) {
        this.fn = fn;
        this.arity = arity;
        this.fixed = fixed;
    }

    @Override
    int childCount() {
        return fixed.length;
    }

    @Override
    Object child(int index) {
        return fixed[index];
    }
}
