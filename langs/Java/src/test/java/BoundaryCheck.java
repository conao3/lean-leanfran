import boundary.Extra;
import boundary.Mixed;
import boundary.Small;
import io.github.conao3.leanfran.Except;
import io.github.conao3.leanfran.ValidationException;
import java.math.BigInteger;
import java.util.Objects;

public class BoundaryCheck {
    private static void equal(Object expected, Object actual) {
        if (!Objects.equals(expected, actual)) {
            throw new AssertionError("expected " + expected + ", got " + actual);
        }
    }
    private static void invalid(String path, Runnable run) {
        try {
            run.run();
            throw new AssertionError("unexpected acceptance");
        } catch (ValidationException e) {
            equal(path, e.path());
        }
    }
    public static void main(String[] args) {
        var max = BigInteger.ONE.shiftLeft(64).subtract(BigInteger.ONE);
        var mixed = new Mixed(BigInteger.valueOf(42), max, Long.MIN_VALUE, 1.25, -1.5F,
                true, 0x1f321, (short) -21);
        equal(mixed, Extra.echo(mixed));
        Except<BigInteger, BigInteger> error = new Except.Err<>(BigInteger.valueOf(2));
        Except<BigInteger, BigInteger> ok = new Except.Ok<>(max);
        equal(error, Extra.errors(error));
        equal(ok, Extra.errors(ok));
        invalid("x.value", () -> Extra.errors(new Except.Ok<>(BigInteger.valueOf(-1))));
        invalid("Mixed.cp", () -> new Mixed(BigInteger.ONE, max, 0, 1.25, 1.5F,
                true, 0xD800, (short) 21));
        equal(new Small(BigInteger.ONE), Extra.alias(new Small(BigInteger.ONE)));
        invalid("Small.value", () -> new Small(BigInteger.valueOf(3)));
        equal(Long.MAX_VALUE, Extra.fitLong(Long.MAX_VALUE));
        equal(BigInteger.ONE.shiftLeft(63), Extra.huge(BigInteger.ONE.shiftLeft(63)));
        invalid("x", () -> Extra.zeroBound(0));
        System.out.println("Java extended boundary checks passed");
    }
}
