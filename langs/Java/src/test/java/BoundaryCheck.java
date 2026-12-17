import boundary.Color;
import boundary.Extra;
import boundary.Mixed;
import boundary.Packet;
import boundary.Small;
import boundary.Tree;
import boundary.Widths;
import io.github.conao3.leanfran.Except;
import io.github.conao3.leanfran.LeanBytes;
import io.github.conao3.leanfran.LeanUnit;
import io.github.conao3.leanfran.Pair;
import io.github.conao3.leanfran.ValidationException;
import java.io.IOException;
import java.math.BigInteger;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;
import java.util.Objects;
import java.util.Optional;

public class BoundaryCheck {
    private static void equal(Object expected, Object actual) {
        if (!Objects.equals(expected, actual)) {
            throw new AssertionError("expected " + expected + ", got " + actual);
        }
    }
    private interface Action { void run() throws IOException; }
    private static void invalid(String path, Action run) throws IOException {
        try {
            run.run();
            throw new AssertionError("unexpected acceptance");
        } catch (ValidationException e) {
            equal(path, e.path());
        }
    }
    public static void main(String[] args) throws IOException {
        equal(BigInteger.ONE, Extra.effect(BigInteger.ONE));
        equal(BigInteger.ONE, Extra.base(BigInteger.ONE));
        equal(BigInteger.TWO, Extra.bump(BigInteger.ONE));
        equal(Optional.ofNullable(System.getenv("PATH")), Extra.env("PATH"));
        equal(Optional.empty(), Extra.env("LEANFRAN_TEST_MISSING_VAR_8330"));
        if (Extra.clock().compareTo(Extra.clock()) > 0) throw new AssertionError();
        equal(LeanUnit.INSTANCE, Extra.say("hello 🌱"));
        try {
            Extra.failWith("failed 🌱");
            throw new AssertionError();
        } catch (IOException e) {
            equal("failed 🌱", e.getMessage());
        }
        var file = Path.of(args[0], "data");
        try {
            Extra.readText(file.toString());
            throw new AssertionError();
        } catch (IOException e) {
            if (!e.getMessage().contains(file.toString())) throw e;
        }
        var text = "hello\0🌱".repeat(150000);
        equal(LeanUnit.INSTANCE, Extra.writeText(file.toString(), text));
        equal(text, Files.readString(file));
        equal(text, Extra.readText(file.toString()));
        Files.write(file, new byte[]{(byte) 255});
        try {
            Extra.readText(file.toString());
            throw new AssertionError();
        } catch (IOException e) {
            if (!e.getMessage().contains("UTF-8")) throw e;
        }
        byte[] raw = new byte[256];
        for (int i = 0; i < raw.length; i++) raw[i] = (byte) i;
        var bytes = LeanBytes.copyOf(raw);
        equal(LeanUnit.INSTANCE, Extra.writeBytes(file.toString(), bytes));
        equal(bytes, Extra.readBytes(file.toString()));
        var copy = Extra.bytes(bytes);
        raw[0] = 1;
        copy.toByteArray()[1] = 0;
        equal((byte) 0, bytes.toByteArray()[0]);
        equal((byte) 1, copy.toByteArray()[1]);
        equal(bytes, copy);
        equal(bytes.hashCode(), copy.hashCode());
        equal("", Extra.bytes(LeanBytes.copyOf(new byte[0])).toString());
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
        equal(BigInteger.ONE, Extra.infallible(BigInteger.ONE));
        var empty = LeanBytes.copyOf(new byte[0]);
        equal("/w==", Extra.append(empty).toString());
        equal(257, Extra.append(bytes).size());
        equal(256, bytes.size());
        equal(empty, Extra.refined(empty));
        invalid("x", () -> Extra.refined(bytes));

        var tree = new Tree.Branch(List.of(new Tree.Leaf(bytes), new Tree.Branch(List.of())));
        equal(tree, Tree.fromJson(tree.toJson()));
        Tree deep = tree;
        for (int i = 0; i < 100; i++) deep = new Tree.Branch(List.of(deep));
        equal(deep, Tree.fromJson(deep.toJson()));
        equal(Color.Green, Color.fromJson(Color.Green.toJson()));
        invalid("$", () -> Color.fromJson("\"blue\""));
        invalid("$.ctor", () -> Tree.fromJson(tree.toJson().replaceFirst("Branch", "Bad")));
        invalid("$.fields.children[0].fields.data", () ->
                Tree.fromJson(tree.toJson().replace(bytes.toString(), "/x==")));
        for (Except<LeanBytes, LeanBytes> result : List.<Except<LeanBytes, LeanBytes>>of(
                new Except.Err<>(bytes), new Except.Ok<>(empty))) {
            var packet = new Packet(bytes, tree, Color.Red, List.of(
                    Optional.empty(), Optional.of(Optional.empty()), Optional.of(Optional.of(bytes))),
                    Optional.of(LeanUnit.INSTANCE), new Pair<>(empty, result), new Small(BigInteger.ONE));
            var json = packet.toJson();
            equal(packet, Packet.fromJson(json));
            var absent = new Packet(empty, tree, Color.Green, List.of(), Optional.empty(),
                    packet.pair(), packet.small());
            equal(absent, Packet.fromJson(absent.toJson()));
            equal(List.of(packet), Extra.packet(packet));
            invalid("$.small.value", () -> Packet.fromJson(json.replace("\"value\":1", "\"value\":3")));
            invalid("$.short", () -> Packet.fromJson(json.replace(bytes.toString(), Extra.append(bytes).toString())));
            for (var bad : List.of("/w", "/x==", "_w==", " /w==", "/w==="))
                invalid("$.data", () -> Packet.fromJson(json.replace(bytes.toString(), bad)));
        }
        equal(mixed, Mixed.fromJson(mixed.toJson()));
        for (double f : new double[]{-0.0, Double.MIN_VALUE, Double.MAX_VALUE,
                Double.NaN, Double.NEGATIVE_INFINITY, Double.POSITIVE_INFINITY}) {
            var floats = new Mixed(BigInteger.ZERO, max, Long.MAX_VALUE, f, (float) f,
                    false, 0, Short.MIN_VALUE);
            equal(floats, Mixed.fromJson(floats.toJson()));
        }
        invalid("$.cp", () -> Mixed.fromJson(mixed.toJson().replace("127777", "55296")));
        invalid("$.f", () -> Mixed.fromJson(mixed.toJson().replace("1.25", "1e500")));
        invalid("$.flag", () -> Mixed.fromJson(mixed.toJson().replace("true", "1")));
        var widths = new Widths(255, 65535, 4294967295L, max, Byte.MIN_VALUE, Short.MIN_VALUE,
                Integer.MIN_VALUE, Long.MIN_VALUE, BigInteger.ONE.shiftLeft(300).negate(), 4);
        String json = widths.toJson();
        equal(widths, Widths.fromJson(json));
        invalid("$.bound", () -> Widths.fromJson(json.replace("\"bound\":4", "\"bound\":5")));
        invalid("$.i8", () -> Widths.fromJson(json.replace("-128", "-129")));
        invalid("$.u8", () -> Widths.fromJson(json.replace("255", "256")));
        invalid("$.u64", () -> Widths.fromJson(json.replace(max.toString(), max.add(BigInteger.ONE).toString())));
        for (String bad : List.of("false", "null", "1.0", "1e0", "\"1\"", "-1", "3", "[]", "?"))
            invalid("$.value", () -> Small.fromJson("{\"value\":" + bad + "}"));
        invalid("$", () -> Small.fromJson(null));
        invalid("$", () -> Small.fromJson("[]"));
        invalid("$", () -> Small.fromJson("{\"value\":1} false"));
        invalid("$.value", () -> Small.fromJson("{}"));
        invalid("$.value", () -> Small.fromJson("{\"value\":null,\"value\":1}"));
        invalid("$.extra", () -> Small.fromJson("{\"value\":1,\"extra\":0}"));
        System.out.println("Java extended boundary checks passed");
    }
}
