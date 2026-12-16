package app;

public final class Main {
    public static void main(String[] args) {
        for (int x : new int[]{Integer.MIN_VALUE, -1, 0, 1, 99, 100, 101, Integer.MAX_VALUE}) {
            System.out.println(app.facts.Facts.factsTwice(x));
        }
    }
}
