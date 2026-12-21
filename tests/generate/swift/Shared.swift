import External
import Leanfran

@main enum Shared {
  static func main() throws {
    let point = Shapes.Point(x: 1, y: 2)
    let rect = try Area.place(Shapes.AreaSeed(point: point))
    let line = try Report.Line(label: "sample", origin: point, size: rect)
    try check(Report.Line.fromJson(line.toJson()) == line)
    try check(Report.total([line, line]) == 24 && Area.area(rect) == 12)
    try check(Report.status(Area.packet(.ready)) == .ready)
    try check(Report.boolean(Report.ShapesPacketBool(payload: true)))
    let flag = External.Choice.Flag(enabled: true)
    let local = Choice.Flag(enabled: false)
    try check(Report.externalFlag(flag) == flag && Area.mainFlag(local) == local)
    try check(Report.setting(Settings.Level(value: 2)).value == 2)
    try check(Report.grams(Area.weigh(1)) == 1)
    try check(Area.shapeCount(Shapes.Shapes2(count: 1)) == 1)
    try check(Area.count(Shapes.Counter(value: 1)).value == 2)
    try check(Nested.into(Deep.Point(x: 1)) == Inner.Point(y: 2))
    try check(Nested.out(Inner.Point(y: 1)) == Deep.Point(x: 2))
    check(Same.twice(0) == 2)
  }
  static func check(_ value: Bool) { precondition(value) }
}
