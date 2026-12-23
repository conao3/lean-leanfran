import java.lang.management.ManagementFactory
import java.util.Locale
import leantest.complexity.Complexity

private const val N: UInt = 32_768u
private const val SAMPLES: Int = 9
private const val REPEATS: Int = 4

private val threads = ManagementFactory.getThreadMXBean()

/** The CPU time of the thread, without the time of other processes. */
private fun timed(f: (UInt) -> UInt, answer: (UInt) -> UInt, n: UInt): Long {
    val expected = answer(n)
    val start = threads.currentThreadCpuTime
    repeat(REPEATS) {
        val actual = f(n)
        check(actual == expected) { "n=$n: expected $expected, got $actual" }
    }
    return threads.currentThreadCpuTime - start
}

/** A copy for each update would make the time quadratic, with a ratio of 16. */
private fun check(name: String, f: (UInt) -> UInt, answer: (UInt) -> UInt) {
    repeat(16) { timed(f, answer, if (it % 2 == 0) N else 2u * N) }
    // The least time has the least noise.
    var small = Long.MAX_VALUE
    var large = Long.MAX_VALUE
    repeat(SAMPLES) {
        small = minOf(small, timed(f, answer, N))
        large = minOf(large, timed(f, answer, 4u * N))
    }
    val ratio = large.toDouble() / small
    println(
        "%s n=%d: %.3f ms; n=%d: ratio %.2f"
            .format(
                Locale.ROOT,
                name,
                N.toInt(),
                small * 1e-6 / REPEATS,
                4 * N.toInt(),
                ratio,
            )
    )
    check(ratio < 8) { "$name: expected T(4n)/T(n) < 8, got $ratio" }
}

/**
 * Each function runs in a JVM of its own, so that the profile of another one does not change its
 * code.
 */
public fun main(args: Array<String>) {
    val name = args[0]
    when (name) {
        "arrayPush" -> check(name, Complexity::arrayPush) { 2u * it + 1u }
        "arraySet" -> check(name, Complexity::arraySet) { 2u * it + 1u }
        "stringPush" -> check(name, Complexity::stringPush) { 3u * it }
        "stringAppend" -> check(name, Complexity::stringAppend) { 6u * it }
        "bytePush" -> check(name, Complexity::bytePush) { it + 510u }
        "byteSet" -> check(name, Complexity::byteSet) { it + 510u }
        "structArrayPush" -> check(name, Complexity::structArrayPush) { 2u * it + 1u }
        else -> throw IllegalArgumentException(name)
    }
}
