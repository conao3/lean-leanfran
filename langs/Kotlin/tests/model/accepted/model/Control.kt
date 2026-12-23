package model

import io.github.conao3.leanfran.kotlin.Model

const val LIMIT = 60 * 60

private const val PREFIX = "<" + LIMIT

private val answer = 42

@Model(refines = "spec.boolOps")
fun boolOps(x: Boolean, y: Boolean): String =
    "${x and y}${x or y}${x xor y}${!x}${x && y}${x || y}${x == y}$PREFIX$answer"

@Model(refines = "spec.shortCircuit")
fun shortCircuit(x: Int, y: Int): Boolean = (y != 0 && x / y > 1) || (y == 0 && x > 0)

@Model(refines = "spec.safeCall") fun safeCall(s: String?): Int? = s?.length?.inc()

@Model(refines = "spec.elvis") fun elvis(x: Int?, y: Int?): Int = x ?: y ?: -1

@Model(refines = "spec.elvisReturn")
fun elvisReturn(x: Int?, y: Int): Int {
    val z = x ?: return y / 2
    return z / y
}

@Model(refines = "spec.elvisThrow")
fun elvisThrow(x: Int?): Int = x ?: throw IllegalArgumentException("no value")

@Model(refines = "spec.notNull") fun notNull(x: Int?): Int = x!! + 1

@Model(refines = "spec.smartCast")
fun smartCast(s: String?, x: Int?): Int {
    if (s == null) return if (x != null && x > 0) x else -1
    return s.length + (x ?: 0)
}

@Model(refines = "spec.nullEquality")
fun nullEquality(x: Int?, y: Int?): String = "${x == y} ${x != y} ${x == 0} ${null == y} $x"

@Model(refines = "spec.whenValue")
fun whenValue(x: Int): Int =
    when (x) {
        0,
        1 -> 10
        in 2..5 -> 20
        !in -7..7 -> x % 5
        Int.MIN_VALUE -> 0
        else -> if (x < 0) -30 else 30
    }

@Model(refines = "spec.whenBoolean")
fun whenBoolean(x: Boolean): Int =
    when (x) {
        true -> 1
        false -> 0
    }

@Model(refines = "spec.whenNullable")
fun whenNullable(x: Boolean?): Int =
    when (x) {
        null -> -1
        true -> 1
        false -> 0
    }

@Model(refines = "spec.whenStatement")
fun whenStatement(x: Int, y: Int): Int {
    var r = 1
    var q = y
    when {
        x > 3 -> r = q / x
        x == 0 -> {
            q++
            r += q
        }
    }
    if (y > 0) q = -q
    if (x > 0) {
        if (y > 6) return q
        r *= 2
    } else r--
    return r + q
}

@Model(refines = "spec.assignments")
fun assignments(x: Int): Int {
    var a = x
    val b = a++ + a * ++a - a--
    a -= 3
    a = a xor b
    val c: Int
    if (x > 0) c = a else c = b
    return a + b + c
}

@Model(refines = "spec.assignedOperand")
fun assignedOperand(x: Int): Int {
    var a = x
    return a +
        (if (x > 0) {
            a = 5
            a
        } else a) +
        a
}

@Model(refines = "spec.closed")
fun closed(a: Int, n: Int): Long {
    var sum = 0L
    for (i in a..n) {
        if (i - a > 5) break
        sum += i
    }
    return sum
}

@Model(refines = "spec.lastElements")
fun lastElements(n: Int): Int {
    var count = 0
    for (i in Int.MAX_VALUE - 3..Int.MAX_VALUE) count += i
    for (i in Int.MIN_VALUE + 2 downTo Int.MIN_VALUE) count -= i
    for (i in Int.MAX_VALUE - 4..Int.MAX_VALUE step 3) count += i / 7
    for (i in n until Int.MIN_VALUE) count++
    for (i in Long.MAX_VALUE - 1..Long.MAX_VALUE) count += i.toInt()
    for (i in UInt.MAX_VALUE - 2u..UInt.MAX_VALUE) count += i.toInt()
    for (i in ULong.MAX_VALUE - 5uL..ULong.MAX_VALUE step 2L) count += i.toInt() * 3
    for (i in n.toUInt() until 0u) count++
    for (i in n.toByte()..<n.toShort()) {
        if (count > 90) break
        count += 2
    }
    return count
}

@Model(refines = "spec.progressions")
fun progressions(a: Int, step: Int): String {
    var text = ""
    for (i in a..a + 7 step step) text += "$i "
    for (i in a + 7 downTo a step step) text += "$i "
    for (i in (a until a + 5 step step).reversed()) text += "$i "
    val range = a until 3
    return text + range.first + " " + range.last + " " + range.isEmpty() + " " + (a in range)
}

@Model(refines = "spec.nested")
fun nested(n: Int, limit: Int): Int {
    var total = 0
    for (i in 0..n) {
        if (i % 2 == 1) continue
        for (j in i downTo 0) {
            if (total > limit) return -total
            if (j == 3) break
            total += i * j + 1
        }
        total--
    }
    return total
}

@Model(refines = "spec.whileLoop")
fun whileLoop(n: Int): Int {
    var k = n
    var steps = 0
    while (k != 1) {
        if (k <= 0) return -1
        k = if (k % 2 == 0) k / 2 else 3 * k + 1
        steps++
    }
    return steps
}

@Model(refines = "spec.doWhile")
fun doWhile(n: Int): Int {
    var k = 0
    var sum = 0
    do {
        val next = k + 2
        k++
        if (k == 3) continue
        sum += next * k
    } while (next < n)
    return sum
}

@Model(refines = "spec.search")
fun search(n: Int): Int {
    var k = 0
    while (true) {
        k++
        if (k * k > n) return k
    }
}

@Model(refines = "spec.sumList")
fun sumList(xs: List<Int>): Int {
    var sum = 0
    for (x in xs) {
        if (x < 0) continue
        sum += x
    }
    for (i in xs.indices) sum = sum * 3 + xs[i]
    return sum
}

@Model(refines = "spec.element") fun element(xs: List<Int>, i: Int): Int = xs[i]

@Model(refines = "spec.lists")
fun lists(xs: List<Int>, i: Int): String {
    val ys = xs + i + listOf(1, 2)
    return "${ys.size} ${xs.isEmpty()} ${xs.isNotEmpty()} ${i in xs} ${xs.getOrNull(i)} ${ys.last()} " +
        "${ys.lastIndex} ${xs == ys} ${ys == xs + listOf(i, 1, 2)}"
}

@Model(refines = "spec.firstElement") fun firstElement(xs: List<Int>): Int = xs.first()

@Model(refines = "spec.collect")
fun collect(n: Int): List<Int?> {
    var xs = emptyList<Int?>()
    for (i in 0..n) xs = xs + (if (i % 2 == 0) i else null)
    return xs
}

@Model(refines = "spec.length") fun length(s: String): Int = s.length

@Model(refines = "spec.slice") fun slice(s: String, i: Int, j: Int): String = s.substring(i, j)

@Model(refines = "spec.tail") fun tail(s: String, i: Int): String = s.substring(i) + "|"

@Model(refines = "spec.join")
fun join(s: String, t: String?): String {
    val u = s + t + "\"\\\n\u0001\$é😀"
    return "$u${s.isEmpty()}${s.isNotEmpty()}${s == t}" + 1u + 2L + null + 200.toUByte()
}

@Model(refines = "spec.pairs")
fun pairs(x: Int, y: Boolean): Pair<Boolean, Int> {
    val (a, b) = Pair(x, y)
    val p = b to a
    return if (p == Pair(true, 0)) p else Pair(!p.first, p.second + 1)
}

@Model(refines = "spec.guarded")
fun guarded(x: Int, y: Int?): Int {
    require(x > 0)
    check(x != 7)
    return x + requireNotNull(y)
}

@Model(refines = "spec.unit")
fun unit(x: Int) {
    if (x == 0) throw IllegalStateException()
}

fun half(x: Int): Int = x / 2

fun half(x: Long): Long = x / 2 + 1000

private fun UInt.halved(by: UInt): UInt = this / by

@Model(refines = "spec.calls")
fun calls(x: Int, y: Int): Long =
    half(x.toLong()) +
        half(x) +
        x.toUInt().halved(by = y.toUInt()).toLong() +
        Calculator.twice(y) +
        between(high = x, low = y)

fun between(low: Int, high: Int, scale: Int = 2): Int = low - high * scale

fun between(low: Int, high: Int): Int = low - high

@Model(refines = "spec.ordered")
fun ordered(x: Int): Int {
    var a = x
    return between(high = a++, low = a, scale = a * 10)
}

@Model(refines = "spec.recursion")
fun recursion(n: Int): Int = if (n <= 0) 0 else n + recursion(n - 1)

object Calculator {
    private const val FACTOR = 2

    fun twice(x: Int): Int = x * FACTOR

    @Model(refines = "spec.clamp", requires = "spec.ordered3")
    fun clamp(low: Int, high: Int, x: Int): Int =
        if (x < low) low else if (high < x) high else twice(x) / 2
}
