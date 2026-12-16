import io.github.conao3.leanfran.test.complexity.Api;
import java.math.BigInteger;
import java.util.Arrays;
import java.util.Locale;
import java.util.function.Function;
import java.util.function.IntUnaryOperator;

public final class ComplexityCheck {
    private static final int N = 8_192;
    private static final int SAMPLES = 7;
    private static final int REPEATS = 4;

    public static void main(String[] args) {
        var name = args[0];
        switch (name) {
            case "arrayPush" -> check(name, Api::arrayPush, n -> 2 * n + 1);
            case "arraySet" -> check(name, Api::arraySet, n -> 2 * n + 1);
            case "stringPush" -> check(name, Api::stringPush, n -> 3 * n);
            case "stringAppend" -> check(name, Api::stringAppend, n -> 6 * n);
            case "bytePush" -> check(name, Api::bytePush, n -> n + 510);
            case "byteSet" -> check(name, Api::byteSet, n -> n + 510);
            case "structArrayPush" -> check(name, Api::structArrayPush, n -> 2 * n + 1);
            default -> throw new IllegalArgumentException(name);
        }
    }

    private static void check(String name, Function<BigInteger, BigInteger> f, IntUnaryOperator answer) {
        for (int i = 0; i < 16; i++) {
            timed(f, answer, (i % 2 == 0) ? N : 2 * N);
        }
        var small = new long[SAMPLES];
        var large = new long[SAMPLES];
        for (int i = 0; i < SAMPLES; i++) {
            if (i % 2 == 0) {
                small[i] = timed(f, answer, N);
                large[i] = timed(f, answer, 4 * N);
            } else {
                large[i] = timed(f, answer, 4 * N);
                small[i] = timed(f, answer, N);
            }
        }
        Arrays.sort(small);
        Arrays.sort(large);
        double smallMs = small[SAMPLES / 2] * 1e-6 / REPEATS;
        double largeMs = large[SAMPLES / 2] * 1e-6 / REPEATS;
        double ratio = largeMs / smallMs;
        System.out.printf(Locale.ROOT, "%s n=%d: %.3f ms; n=%d: %.3f ms; ratio %.2f%n",
                name, N, smallMs, 4 * N, largeMs, ratio);
        if (!(ratio < 8)) {
            throw new AssertionError(name + ": expected T(4n)/T(n) < 8, got " + ratio);
        }
    }

    private static long timed(Function<BigInteger, BigInteger> f, IntUnaryOperator answer, int n) {
        var input = BigInteger.valueOf(n);
        var expected = BigInteger.valueOf(answer.applyAsInt(n));
        long start = System.nanoTime();
        for (int i = 0; i < REPEATS; i++) {
            var actual = f.apply(input);
            if (!expected.equals(actual)) {
                throw new AssertionError("n=" + n + ": expected " + expected + ", got " + actual);
            }
        }
        return System.nanoTime() - start;
    }
}
