package app;

import io.github.conao3.leanfran.Model;

public final class Calc {
    private static int floor(int x) {
        return x < 0 ? 0 : x;
    }

    @Model(refines = "facts.clamp")
    public static int clamp(int x) {
        if (x < 0) return floor(x);
        return x > 100 ? 100 : x;
    }
}
