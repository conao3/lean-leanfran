package io.github.conao3.leanfran;

/** Lean's product type. */
public record Pair<A, B>(A fst, B snd) {
    public Pair {
        fst = Lean.require(fst, "Pair.fst");
        snd = Lean.require(snd, "Pair.snd");
    }
}
