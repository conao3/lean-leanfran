import contract.Api;
import io.github.conao3.leanfran.LeanBytes;
import contract.Choice;
import contract.Patch;
import contract.Row;
import contract.Ticket;
import io.github.conao3.leanfran.Except;
import io.github.conao3.leanfran.Fin;
import io.github.conao3.leanfran.LeanUnit;
import io.github.conao3.leanfran.Pair;
import io.github.conao3.leanfran.ValidationException;
import java.math.BigInteger;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Objects;
import java.util.Optional;

public final class Check {
    private static final BigInteger TWO_64 = BigInteger.ONE.shiftLeft(64);
    private static final String THREE_SCALARS = "é猫🌱";

    private static BigInteger n(long value) {
        return BigInteger.valueOf(value);
    }

    private static void equal(Object expected, Object actual) {
        if (!Objects.equals(expected, actual)) {
            throw new AssertionError("expected " + expected + ", got " + actual);
        }
    }

    private static void invalid(String path, Runnable action) {
        try {
            action.run();
        } catch (ValidationException error) {
            if (path == null) {
                if (error.path() == null || error.path().isBlank()) {
                    throw new AssertionError("missing validation path", error);
                }
            } else {
                equal(path, error.path());
            }
            if (error.getMessage() == null || error.getMessage().isBlank()) {
                throw new AssertionError("missing validation message", error);
            }
            return;
        }
        throw new AssertionError("expected ValidationException at " + path);
    }

    private static void readOnly(Runnable action) {
        try {
            action.run();
        } catch (UnsupportedOperationException expected) {
            return;
        }
        throw new AssertionError("expected an immutable list");
    }

    private static final class MisleadingInteger extends BigInteger {
        private static final long serialVersionUID = 1L;

        MisleadingInteger(String value) {
            super(value);
        }

        @Override
        public int signum() {
            return -super.signum();
        }
    }

    public static void main(String[] args) throws ReflectiveOperationException, java.io.IOException {
        var bytes = LeanBytes.copyOf(new byte[]{0, -1});
        equal(bytes, Api.binary(bytes));
        equal(n(2), Api.basic(n(2)));
        var ticket = new Ticket(n(2), THREE_SCALARS);
        equal(ticket, Ticket.fromJson(ticket.toJson()));
        System.out.println(Ticket.jsonSchema());
        invalid("$.allowed", () -> Ticket.fromJson("{\"count\":4,\"label\":\"ab\"}"));
        invalid("$.label", () -> Ticket.fromJson("{\"count\":1,\"label\":\"\\ud800\"}"));
        invalid("x", () -> Api.finite(-1));
        equal(0, Api.finite(0));
        equal(255, Api.finite(255));
        invalid("x", () -> Api.finite(256));
        var finArg = Api.class.getMethod("finite", int.class)
                .getAnnotatedParameterTypes()[0].getAnnotation(Fin.class);
        if (finArg == null) {
            throw new AssertionError("missing runtime @Fin annotation");
        }
        equal("256", finArg.value());

        equal(n(4), Api.refined(n(4)));
        invalid("x", () -> Api.refined(n(5)));
        invalid("x", () -> Api.refined(null));

        invalid("Ticket.positive", () -> new Ticket(n(0), THREE_SCALARS));
        equal(new Ticket(n(1), THREE_SCALARS), Api.checked(new Ticket(n(1), THREE_SCALARS)));
        invalid("Ticket.allowed", () -> new Ticket(n(4), THREE_SCALARS));
        equal(new Ticket(n(7), THREE_SCALARS), Api.checked(new Ticket(n(7), THREE_SCALARS)));
        invalid("Ticket.limited", () -> new Ticket(n(8), THREE_SCALARS));
        invalid("Ticket.short", () -> new Ticket(n(1), THREE_SCALARS + "𐐷"));
        invalid("Ticket.label", () -> new Ticket(n(1), "\ud800"));
        invalid("Ticket.label", () -> new Ticket(n(1), "a\udc00"));

        invalid("z", () -> Api.widths(0, (byte) 0, n(-1), 0));
        equal(new Pair<>(0, new Pair<>((byte) -128, new Pair<>(n(0), Long.MIN_VALUE))),
                Api.widths(0, Byte.MIN_VALUE, n(0), Long.MIN_VALUE));
        var max = TWO_64.subtract(BigInteger.ONE);
        equal(new Pair<>(255, new Pair<>((byte) 127, new Pair<>(max, Long.MAX_VALUE))),
                Api.widths(255, Byte.MAX_VALUE, max, Long.MAX_VALUE));
        invalid("z", () -> Api.widths(0, (byte) 0, TWO_64, 0));

        Optional<Optional<BigInteger>> absent = Optional.empty();
        Optional<Optional<BigInteger>> presentAbsent = Optional.of(Optional.empty());
        Optional<Optional<BigInteger>> present = Optional.of(Optional.of(n(42)));
        for (var value : List.of(absent, presentAbsent, present)) {
            equal(value, Api.nested(value));
            equal(new Patch(value), Patch.fromJson(new Patch(value).toJson()));
            equal(new Patch(value), Api.patchValue(new Patch(value)));
        }
        equal(present, Api.aliasResult(n(42)));
        equal(Optional.empty(), Api.optionalUnit(Optional.empty()));
        equal(Optional.of(LeanUnit.INSTANCE), Api.optionalUnit(Optional.of(LeanUnit.INSTANCE)));

        var row = new Row(THREE_SCALARS, true, new MisleadingInteger("42"), new MisleadingInteger("-7"));
        equal(BigInteger.class, row.count().getClass());
        equal(BigInteger.class, row.delta().getClass());
        equal(n(42), row.count());
        equal(n(-7), row.delta());
        equal(row, Api.record2(row));
        equal(new Choice.Empty(), Api.variant(new Choice.Empty()));
        equal(new Choice.Row(row), Api.variant(new Choice.Row(row)));
        invalid("Row.count", () -> new Row("bad", false, new MisleadingInteger("-1"), n(0)));

        var inner = new ArrayList<>(List.of(Optional.of(255), Optional.<Integer>empty()));
        var outer = new ArrayList<List<Optional<Integer>>>(List.of(inner));
        var copy = Api.containers(outer);
        inner.clear();
        outer.clear();
        equal(List.of(List.of(Optional.of(255), Optional.empty())), copy);
        readOnly(() -> copy.add(List.of()));
        readOnly(() -> copy.getFirst().add(Optional.of(0)));

        invalid("x", () -> Api.nested(null));
        invalid("x", () -> Api.optionalUnit(null));
        invalid("x", () -> Api.record2(null));
        invalid("Row.label", () -> new Row(null, false, n(0), n(0)));
        invalid("Ticket.count", () -> new Ticket(null, THREE_SCALARS));
        invalid("Patch.value", () -> new Patch(null));
        invalid(null, () -> Api.containers(Arrays.asList((List<Optional<Integer>>) null)));
        invalid(null, () -> Api.containers(List.of(Arrays.asList((Optional<Integer>) null))));
        invalid(null, () -> Api.containers(List.of(List.of(Optional.of(256)))));
        invalid(null, () -> new Pair<>(null, n(0)));
        invalid(null, () -> new Except.Ok<String, String>(null));
        invalid(null, () -> new Except.Err<String, String>(null));
        System.out.println("Java public contract passed");
    }
}
