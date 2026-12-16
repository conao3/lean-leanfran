package app;

public final class Main {
    public static void main(String[] args) {
        for (long n : new long[] {0, 1, 100, 101}) {
            System.out.println(n + ": " + app.facts.Facts.inRange(n));
        }
    }
}
