package app

import app.deep.Object
import app.deep.Report
import io.github.conao3.leanfran.kotlin.StaleException

/** Declarations of the package with the names of generated types and of the runtime. */
class Size

class Facade

class Lean

private fun fresh() {
    val size = Shapes.Size(2u, 3u)
    val box = Shapes.Shape.Box(size)
    check(Areas.grow(size) == size.copy(height = 6u))
    check(Shapes.Size.fromJson(size.toJson()) == size)
    check(Areas.total(box, Shapes.Shape.Circle(1u)) == 9u)
    check(Report.sum(listOf(box, Shapes.Shape.Shapes(), box)) == 12u)
    check(Shapes.mark(Shapes.Marker()) == Shapes.Marker())
    check(Shapes.paint(Shapes.Color.Red) == Shapes.Color.Green)
    check(Shapes.log(1u) == Object.next(1u))
    println("fresh")
}

private fun stale() {
    // Classes load and the schemas do not depend on the block of the running program.
    check(Shapes.Color.entries.size == 2)
    check("width" in Shapes.Size.jsonSchema())
    check(Areas.twice(2u) == 4u) { "another block of the same class is stale" }
    val calls =
        mapOf<String, () -> Any?>(
            "function" to { Shapes.area(Shapes.Shape.Circle(1u)) },
            "function of an enum" to { Shapes.paint(Shapes.Color.Red) },
            "IO" to { Shapes.log(1u) },
            "structure" to { Shapes.Size(1u, 1u) },
            "invalid structure" to { Shapes.Size(0u, 1u) },
            "structure without fields" to { Shapes.Marker() },
            "constructor" to { Shapes.Shape.Circle(1u) },
            "constructor without fields" to { Shapes.Shape.Shapes() },
            "JSON" to { Shapes.Size.fromJson("""{"width":1,"height":1}""") },
            "invalid JSON" to { Shapes.Shape.fromJson("{") },
            "JSON of an enum" to { Shapes.Color.fromJson("\"Red\"") },
        )
    // An exception while a class is initialized would give another error the second time.
    repeat(2) {
        for ((name, call) in calls) {
            val e = runCatching(call).exceptionOrNull()
            check(e is StaleException && e.message == MESSAGE) { "$name: $e" }
        }
    }
    println("stale")
}

private const val MESSAGE =
    "leanfran: the Lean block app.shapes is out of date; run 'leanfran --lang kotlin sync'"

fun main(args: Array<String>) = if (args[0] == "fresh") fresh() else stale()
