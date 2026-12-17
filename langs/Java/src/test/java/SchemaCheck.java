import boundary.*;
import io.github.conao3.leanfran.*;
import io.github.conao3.leanfran.rt.Json;
import java.math.BigInteger;
import java.util.List;
import java.util.Optional;
import java.util.function.Function;

public final class SchemaCheck {
    private static void check(Function<String, String> export, String standard, Json.Value... values) {
        if (!standard.equals(export.apply("draft-2020-12"))) throw new AssertionError("default draft");
        for (String target : new String[]{null, "", "draft-06", "openapi-3.1"}) {
            try {
                export.apply(target);
                throw new AssertionError("accepted target " + target);
            } catch (IllegalArgumentException expected) {
                // Unsupported targets are API errors.
            }
        }
        for (String target : List.of("draft-2020-12", "draft-07", "openapi-3.0")) {
            String schema = export.apply(target);
            if (!schema.equals(export.apply(target))) throw new AssertionError("unstable schema");
            for (var value : values) {
                System.out.println(value.getClass().getSimpleName() + "\t" + target + "\t" + schema + "\t" + value.toJson());
            }
        }
    }

    public static void main(String[] args) {
        var max = BigInteger.ONE.shiftLeft(64).subtract(BigInteger.ONE);
        var bytes = LeanBytes.copyOf(new byte[]{-1});
        var empty = LeanBytes.copyOf(new byte[0]);
        var leaf = new Tree.Leaf(bytes);
        var branch = new Tree.Branch(List.of(leaf, new Tree.Branch(List.of())));
        check(Tree::jsonSchema, Tree.jsonSchema(), leaf, branch);
        check(Tree.Leaf::jsonSchema, Tree.Leaf.jsonSchema(), leaf);
        check(Tree.Branch::jsonSchema, Tree.Branch.jsonSchema(), branch);
        check(Color::jsonSchema, Color.jsonSchema(), Color.values());
        check(Names::jsonSchema, Names.jsonSchema(), Names.values());
        var grove = new Grove.ToJson(new Forest.Empty());
        var forest = new Forest.More(grove);
        check(Forest::jsonSchema, Forest.jsonSchema(), forest);
        check(Grove::jsonSchema, Grove.jsonSchema(), grove);
        if (!forest.equals(Forest.fromJson(forest.toJson()))) throw new AssertionError();
        var small = new Small(BigInteger.TWO);
        check(Packet::jsonSchema, Packet.jsonSchema(),
                new Packet(bytes, branch, Color.Green, List.of(Optional.empty(), Optional.of(Optional.empty()),
                        Optional.of(Optional.of(bytes))), Optional.of(LeanUnit.INSTANCE),
                        new Pair<>(empty, new Except.Err<>(bytes)), small),
                new Packet(empty, leaf, Color.Red, List.of(), Optional.empty(),
                        new Pair<>(bytes, new Except.Ok<>(empty)), small));
        check(Mixed::jsonSchema, Mixed.jsonSchema(),
                new Mixed(BigInteger.ZERO, max, Long.MIN_VALUE, Double.MAX_VALUE, Float.MAX_VALUE,
                        true, 0x10ffff, Short.MIN_VALUE),
                new Mixed(max, max, Long.MAX_VALUE, Double.NaN, Float.NEGATIVE_INFINITY, false, 0, Short.MAX_VALUE));
        check(Widths::jsonSchema, Widths.jsonSchema(), new Widths(255, 65535, 4294967295L, max,
                Byte.MIN_VALUE, Short.MIN_VALUE, Integer.MIN_VALUE, Long.MIN_VALUE, max.negate(), 4));
        var limits = new Limits(3, "é猫🌱", List.of(max), List.of(true), max.add(BigInteger.ONE),
                Optional.of(BigInteger.TWO));
        if (!limits.equals(Limits.fromJson(limits.toJson()))) throw new AssertionError();
        check(Limits::jsonSchema, Limits.jsonSchema(), limits);
    }
}
