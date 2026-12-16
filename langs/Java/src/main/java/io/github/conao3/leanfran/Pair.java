package io.github.conao3.leanfran;

/**
 * Lean's product type.
 *
 * @param <A> first component type
 * @param <B> second component type
 * @param fst first component
 * @param snd second component
 */
public record Pair<A, B>(A fst, B snd) {
    /**
     * Constructs a pair of non-null values.
     *
     * @param fst first component
     * @param snd second component
     * @throws ValidationException if either component is null
     */
    public Pair {
        fst = Lean.require(fst, "Pair.fst");
        snd = Lean.require(snd, "Pair.snd");
    }
}
