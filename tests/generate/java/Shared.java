import example.external.settings.Level;
import example.generated.area.Area;
import example.generated.nested.Nested;
import example.generated.report.Line;
import example.generated.report.Report;
import example.generated.report.ShapesPacketBool;
import example.generated.same.Same;
import example.generated.shapes.AreaSeed;
import example.generated.shapes.Counter;
import example.generated.shapes.Point;
import example.generated.shapes.Shapes;
import example.generated.shapes.Status;
import java.math.BigInteger;
import java.util.List;

public final class Shared {
    public static void main(String[] args) {
        var one = BigInteger.ONE;
        var two = BigInteger.TWO;
        var point = new Point(one, two);
        var rect = Area.place(new AreaSeed(point));
        var line = new Line("sample", point, rect);
        var flag = new example.external.choice.Flag(true);
        var local = new example.generated.choice.Flag(false);
        var level = new Level(two);
        if (!Line.fromJson(line.toJson()).equals(line)
                || !Level.fromJson(level.toJson()).equals(level)
                || !Report.total(List.of(line, line)).equals(BigInteger.valueOf(24))
                || !Area.area(rect).equals(BigInteger.valueOf(12))
                || Report.status(Area.packet(Status.Ready)) != Status.Ready
                || !Report.boolean2(new ShapesPacketBool(true))
                || !Report.externalFlag(flag).equals(flag)
                || !Area.mainFlag(local).equals(local)
                || !Report.setting(level).equals(level)
                || !Report.grams(Area.weigh(one)).equals(one)
                || !Area.shapeCount(new Shapes(one)).equals(one)
                || !Area.count(new Counter(one)).equals(new Counter(two))
                || !Nested.into(new example.external.deep.Point(one)).equals(new example.external.inner.Point(two))
                || !Nested.out(new example.external.inner.Point(one)).equals(new example.external.deep.Point(two))
                || !Same.twice(BigInteger.ZERO).equals(two)) {
            throw new AssertionError("generated packages disagree");
        }
    }
}
