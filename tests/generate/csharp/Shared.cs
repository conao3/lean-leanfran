using System;
using Generated;
using Inner = External.Inner;

static void Check(bool condition, string message)
{
    if (!condition) throw new InvalidOperationException(message);
}

Shapes.Point point = new(1, 2);
Area.Rect rect = Area.Place(new Shapes.AreaSeed(point));
Report.Line line = new("sample", point, rect);
Check(Report.Line.FromJson(line.ToJson()) == line, "JSON");
Check(Report.Total([line, line]) == 24 && Area.AreaFn(rect) == 12, "area");
Check(Report.Status(Area.Packet(new Shapes.Status.Ready())) is Shapes.Status.Ready, "status");
Check(Report.Boolean(new Report.ShapesPacketBool(true)), "packet");
External.Choice.Flag flag = new(true);
Choice.Flag local = new(false);
Check(Report.ExternalFlag(flag) == flag && Area.MainFlag(local) == local, "flags");
Check(Report.Setting(new External.Settings.Level(2)).Value == 2, "settings");
Check(Report.Grams(Area.Weigh(1)) == 1, "weights");
Check(Area.ShapeCount(new Shapes.Shapes2(1)) == 1 && Area.Count(new Shapes.Counter(1)).Value == 2, "counters");
Check(Nested.Into(new External.Deep.Point(1)) == new Inner.Point(2), "into");
Check(Nested.Out(new Inner.Point(1)) == new External.Deep.Point(2), "out");
Check(Same.Twice(0) == 2, "same");
