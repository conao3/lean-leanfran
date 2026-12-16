package app;

import io.github.conao3.leanfran.*;
import java.math.BigInteger;
import java.util.List;
import java.util.Optional;

@LeanBlock("""
    def two (x y : Int32) : Int32 := x + y
    def wide (x y : Int64) : Int64 := x + y
    def big (x y : Int) : Int := x + y
    def size (s : String) : Int32 := Int32.ofNat s.length
    def slice (s : String) (_i _j : Int32) : String := s
    def lookup (_xs : List Int32) (i : Int32) : Int32 := i
    def opt (x : Option Int32) : Int32 := x.getD 0
    def same (x : Int32) : Int32 := x
    def pair (p : Int32 × Bool) : Int32 := p.fst
    def single (x : Float32) : Float32 := x
    def real (x : Float) : Float := x
    def unit (x : Unit) : Unit := x
    def smaller (x : Int8) (y : Int16) : Int32 := x.toInt32 + y.toInt32
    inductive Color where | red | blue
    def color (_c : Color) : Int32 := 0
    structure Point where
      x : Int32
      y : Int32
    def point (x : Int32) : Point := ⟨x,x⟩
    inductive Shape where | zero | line (width : Int32)
    def shape (_s : Shape) : Int32 := 0
    def checked (_s : Except String Int32) : Int32 := 0
    """)
public final class ModelCheck {
    @Model(refines = "two")
    public static int mix(int x, int y) {
        int z = -(x + y) * ~y;
        z ^= x & y;
        return (z | (z << y)) ^ (x >>> y) ^ (y >> x);
    }

    @Model(refines = "wide")
    public static long mix64(long x, long y) {
        return (x - y) * (x + y) ^ (x >>> y) ^ (y << x) ^ (~x >> y);
    }

    @Model(refines = "two")
    public static int divide(int x, int y) { return x / y; }

    @Model(refines = "wide")
    public static long remain(long x, long y) { return x % y; }

    @Model(refines = "big")
    public static BigInteger compute(BigInteger x, BigInteger y) {
        return x.multiply(BigInteger.TWO).negate().add(BigInteger.TEN).divide(y).subtract(x.remainder(y));
    }

    @Model(refines = "size")
    public static int length(String s) { return s.length(); }

    @Model(refines = "slice")
    public static String slice(String s, int i, int j) { return s.substring(i, j); }

    @Model(refines = "lookup")
    public static int lookup(List<Integer> xs, int i) { return xs.get(i); }

    @Model(refines = "opt")
    public static int opt(Optional<Integer> x) { return x.get(); }

    @Model(refines = "same")
    public static int sum(int x) {
        int result = 0;
        for (int i = 1; i <= x; i++) result += i;
        return result;
    }

    @Model(refines = "same")
    public static int rec(int x) { return x <= 0 ? 0 : x + rec(x - 1); }

    @Model(refines = "pair")
    public static int fst(Pair<Integer, Boolean> p) { return p.fst(); }

    @Model(refines = "single")
    public static float single(float x) { return x + 1.0f; }

    @Model(refines = "real")
    public static double real(double x) { return x * 3.0; }

    @Model(refines = "unit")
    public static LeanUnit identity(LeanUnit x) { return x; }

    @Model(refines = "smaller")
    public static int smaller(byte x, short y) { return x + y; }

    @Model(refines = "color")
    public static int color(app.modelcheck.Color c) {
        return switch (c) {
            case Red -> 1;
            case Blue -> 2;
        };
    }

    @Model(refines = "point")
    public static app.modelcheck.Point point(int x) { return new app.modelcheck.Point(x, x); }

    @Model(refines = "shape")
    public static int shape(app.modelcheck.Shape s) {
        if (s instanceof app.modelcheck.Shape.Line line) return line.width();
        return 0;
    }

    @Model(refines = "checked")
    public static int checked(Except<String, Integer> s) {
        return switch (s) {
            case Except.Ok<String, Integer> ok -> ok.value();
            case Except.Err<String, Integer> error -> -1;
        };
    }

    private static void show(java.util.function.Supplier<?> f) {
        try {
            System.out.println(f.get());
        } catch (ArithmeticException e) {
            System.out.println("divisionByZero");
        } catch (IndexOutOfBoundsException e) {
            System.out.println("indexOutOfBounds");
        } catch (java.util.NoSuchElementException e) {
            System.out.println("empty");
        }
    }

    public static void main(String[] args) {
        for (int x : new int[]{0, -3, 7, Integer.MIN_VALUE, Integer.MAX_VALUE}) {
            for (int y : new int[]{0, 1, -1, -2, 3, 33, 65}) {
                show(() -> mix(x, y));
                show(() -> divide(x, y));
                show(() -> compute(BigInteger.valueOf(x), BigInteger.valueOf(y)));
            }
        }
        for (long x : new long[]{0, -3, 7, Long.MIN_VALUE, Long.MAX_VALUE}) {
            for (long y : new long[]{0, 1, -1, -2, 3, 33, 65}) {
                show(() -> mix64(x, y));
                show(() -> remain(x, y));
            }
        }
        String s = "a😀b";
        show(() -> length(s));
        show(() -> slice(s, 1, 3));
        show(() -> slice(s, -1, 3));
        show(() -> lookup(List.of(12, 42), 1));
        show(() -> lookup(List.of(), -1));
        show(() -> opt(Optional.of(19)));
        show(() -> opt(Optional.empty()));
        show(() -> sum(10));
        show(() -> rec(10));
        show(() -> fst(new Pair<>(42, false)));
        show(() -> smaller((byte) -127, (short) 321));
        show(() -> color(app.modelcheck.Color.Red));
        show(() -> point(18).x());
        show(() -> shape(new app.modelcheck.Shape.Line(11)));
        show(() -> checked(new Except.Ok<>(22)));
        show(() -> checked(new Except.Err<>("failed")));
    }
}
