import example.external.Choice as ExternalChoice
import example.external.Deep
import example.external.Inner
import example.external.Settings
import example.generated.Area
import example.generated.Choice
import example.generated.Nested
import example.generated.Report
import example.generated.Same
import example.generated.Shapes
import io.github.conao3.leanfran.rt.Json
import java.math.BigInteger

private fun equal(expected: Any?, actual: Any?) {
    check(expected == actual) { "expected $expected, found $actual" }
}

private fun schema(json: String): Map<*, *> = Json.parse(json) as Map<*, *>

private fun property(schema: Any?, name: String): Any? =
    ((schema as Map<*, *>)["properties"] as Map<*, *>)[name]

fun main() {
    val one = BigInteger.ONE
    val two = BigInteger.TWO
    val point = Shapes.Point(one, two)
    val rect = Area.place(Shapes.AreaSeed(point))
    val line = Report.Line("sample", point, rect)
    equal(line, Report.Line.fromJson(line.toJson()))
    equal(BigInteger.valueOf(24), Report.total(listOf(line, line)))
    equal(BigInteger.valueOf(12), Area.area(rect))
    equal(Shapes.Status.Ready, Report.status(Area.packet(Shapes.Status.Ready)))
    check(Report.boolean(Report.ShapesPacketBool(true)))
    val flag = ExternalChoice.Flag(true)
    val local = Choice.Flag(false)
    equal(flag, Report.externalFlag(flag))
    equal(local, Area.mainFlag(local))
    equal(2uL, Report.setting(Settings.Level(2u)).value)
    equal(1uL, Report.grams(Area.weigh(1u)))
    equal(1uL, Area.shapeCount(Shapes.Shapes2(1u)))
    equal(Shapes.Counter(2u), Area.count(Shapes.Counter(1u)))
    equal(Inner.Point(two), Nested.into(Deep.Point(one)))
    equal(Deep.Point(two), Nested.out(Inner.Point(one)))
    equal(two, Same.twice(BigInteger.ZERO))

    for (target in listOf("draft-2020-12", "draft-07", "openapi-3.0")) {
        val outer = schema(Report.Line.jsonSchema(target))
        val inner = schema(Shapes.Point.jsonSchema(target)) - "\$schema"
        equal(inner, property(outer, "origin"))
        equal(schema(Area.Rect.jsonSchema(target)) - "\$schema", property(outer, "size"))
        equal(inner, property(property(outer, "size"), "origin"))
    }
}
