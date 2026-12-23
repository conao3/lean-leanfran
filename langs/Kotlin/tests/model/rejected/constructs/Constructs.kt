package constructs

import io.github.conao3.leanfran.kotlin.Ensure
import io.github.conao3.leanfran.kotlin.Model

var counter: Int = 0
const val NAME = "x"

fun increase(x: Int, by: Int = 1): Int = x + by

fun total(vararg xs: Int): Int = 0

fun <T> same(x: T): T = x

suspend fun later(x: Int): Int = x

class Box(val value: Int) {
    fun get(): Int = value
}

// accepted
@Model(refines = "spec.fine")
@Ensure(label = "positive", pred = "spec.positive")
fun fine(x: Int): Int = increase(x, 2)

// rejected: Initializer type mismatch: expected 'String', actual 'Int'
@Model(refines = "spec.mismatch")
fun mismatch(x: Int): Int {
    val y: String = x
    return x
}

// rejected: calls constructs.mismatch, which is not translated
@Model(refines = "spec.callsMismatch") fun callsMismatch(x: Int): Int = mismatch(x)

// rejected: Unresolved reference 'unknown'
@Model(refines = "spec.unresolved") fun unresolved(x: Int): Int = unknown(x)

// rejected: omitted default argument of constructs/increase at line 40
@Model(refines = "spec.defaulted") fun defaulted(x: Int): Int = increase(x)

// rejected: unsupported Kotlin construct: vararg at line 43
@Model(refines = "spec.variable") fun variable(x: Int): Int = total(x, x)

// rejected: vararg parameter
@Model(refines = "spec.many") fun many(vararg xs: Int): Int = 0

// rejected: calls constructs.same, which is not translated
@Model(refines = "spec.generic") fun generic(x: Int): Int = same(x)

// rejected: suspend function
@Model(refines = "spec.suspending") suspend fun suspending(x: Int): Int = later(x)

// rejected: AnonymousFunctionExpression
@Model(refines = "spec.lambda") fun lambda(xs: List<Int>): Int = xs.map { it + 1 }.size

// rejected: AnonymousFunctionExpression
@Model(refines = "spec.lazyMessage")
fun lazyMessage(x: Int): Int {
    require(x > 0) { "x" }
    return x
}

// rejected: call of kotlin/assert
@Model(refines = "spec.asserts")
fun asserts(x: Int): Int {
    assert(x > 0)
    return x
}

// rejected: call of kotlin/error
@Model(refines = "spec.fails") fun fails(x: Int): Int = if (x > 0) x else error("x")

// rejected: is not translated
@Model(refines = "spec.even") fun even(x: Int): Boolean = if (x == 0) true else odd(x - 1)

// rejected: mutually recursive functions
@Model(refines = "spec.odd") fun odd(x: Int): Boolean = if (x == 0) false else even(x - 1)

// rejected: property constructs/counter
@Model(refines = "spec.state") fun state(x: Int): Int = x + counter

// rejected: assignment to a value other than a local variable
@Model(refines = "spec.stateful")
fun stateful(x: Int): Int {
    counter = x
    return x
}

// rejected: call of constructs/Box.Box
@Model(refines = "spec.boxed") fun boxed(x: Int): Int = Box(x).get()

// rejected: unsupported type kotlin/Double
@Model(refines = "spec.floating") fun floating(x: Double): Double = x

// rejected: unsupported type kotlin/Any?
@Model(refines = "spec.anything") fun anything(x: Any?): Int = 0

// rejected: comparison of identity
@Model(refines = "spec.identity") fun identity(x: String, y: String): Boolean = x === y

// rejected: call of kotlin/String.compareTo
@Model(refines = "spec.textOrder") fun textOrder(x: String, y: String): Int = x.compareTo(y)

// rejected: comparison of String
@Model(refines = "spec.textLess") fun textLess(x: String, y: String): Boolean = x < y

// rejected: unpaired surrogate
@Model(refines = "spec.surrogate") fun surrogate(x: String): String = x + "\uD83D"

// rejected: TryExpression
@Model(refines = "spec.caught")
fun caught(x: Int): Int =
    try {
        1 / x
    } catch (e: ArithmeticException) {
        0
    }

// rejected: jump out of an inner loop
@Model(refines = "spec.labeled")
fun labeled(x: Int): Int {
    outer@ for (i in 0..x) for (j in 0..i) if (j == 2) break@outer
    return x
}

// rejected: call of kotlin/ranges/contains
@Model(refines = "spec.wideRange") fun wideRange(x: Long): Boolean = x in 0..3

// rejected: assignment in an operand of kotlin/ranges/IntRange.contains
@Model(refines = "spec.operands")
fun operands(x: Int): Boolean {
    var y = x
    return y++ in y..3
}

// rejected: call of kotlin/collections/plus
@Model(refines = "spec.widened") fun widened(xs: List<Int>): List<Int?> = xs + null

// The test changes the row of the scan.
// rejected: the compiler resolved other annotations than the scan
@Model(refines = "spec.aliased") fun aliased(x: Int): Int = x

// rejected: NamedFunction
@Model(refines = "spec.local")
fun local(x: Int): Int {
    fun inner(y: Int): Int = y
    return inner(x)
}
