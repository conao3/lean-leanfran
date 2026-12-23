import io.github.conao3.leanfran.rt.InternalPanic
import java.io.ByteArrayOutputStream
import java.util.concurrent.Callable
import java.util.concurrent.CyclicBarrier
import java.util.concurrent.Executors
import java.util.concurrent.TimeUnit
import leantest.panics.Panics
import leantest.replaced.Host
import leantest.replaced.Replaced
import leantest.vectors.Vectors
import leantest.wide.Wide

private const val THREADS: Int = 8
private const val ROUNDS: Int = 256

private inline fun text(size: UInt, byte: (UInt) -> UInt): ByteArray =
    ByteArray(size.toInt()) { byte(it.toUInt()).toByte() }

/** Races the first use of the constants as well as the updates of their copies. */
private fun race() {
    val barrier = CyclicBarrier(THREADS)
    val pool = Executors.newFixedThreadPool(THREADS)
    try {
        val results =
            List(THREADS) { thread ->
                pool.submit(
                    Callable {
                        barrier.await(30, TimeUnit.SECONDS)
                        val out = ByteArrayOutputStream()
                        val id = thread.toUInt()
                        for (round in 0u until ROUNDS.toUInt()) {
                            out.write(
                                text(Vectors.renderSize(id, round)) {
                                    Vectors.renderByte(id, round, it)
                                }
                            )
                            out.write('\n'.code)
                        }
                        out.toByteArray()
                    }
                )
            }
        for (result in results) System.out.write(result.get(60, TimeUnit.SECONDS))
    } finally {
        pool.shutdownNow()
    }
}

/** Each use of a constant that fails reports the failure itself, not an error of the class. */
private fun failures() {
    check(Panics.panics(0u) == 2u)
    repeat(2) {
        try {
            Panics.panics(1u)
        } catch (_: InternalPanic) {
            return@repeat
        }
        error("a failing constant has a value")
    }
}

/** The source of a call with 250 arguments would tell nothing, so the test builds the array. */
private fun words() {
    val method = Wide::class.java.methods.single { it.name.startsWith("words") }
    val args = Array<Any>(250) { it * 0x01234567 }
    val expected = args.foldIndexed(1u) { i, sum, x -> sum * 3u + (x as Int).toUInt() + i.toUInt() }
    val actual = (method.invoke(Wide, *args) as Int).toUInt()
    check(actual == expected) { "words: expected $expected, got $actual" }
}

private fun replacements() {
    check(Replaced.run(3) == 8 && Host.calls == 1) { "the replacement did not run" }
    check(Replaced.original(3) == 8 && Host.calls == 1) { "the Lean definition did not run" }
    check(Replaced.other(3) == 4)
}

/** Prints the lines of `kotlin-oracle vectors`. */
public fun main() {
    race()
    for (case in 0u until Vectors.count()) {
        System.out.write(text(Vectors.size(case)) { Vectors.byte(case, it) })
        println()
    }
    for (n in listOf(0u, 1u, 2u, 131u)) {
        println(
            "wide ${Wide.wideCall(n, 9u)} ${Wide.wideClosure(n, UInt.MAX_VALUE)} ${Wide.chain(n)} " +
                "${Wide.deep(n)} ${Wide.deep(n * 3u)}"
        )
    }
    println(
        "literal ${Wide.literalSize()} ${Wide.literalHash()} ${Wide.literalByte(0u)} ${Wide.literalByte(80006u)}"
    )
    val literal = text(Wide.literalSize()) { Wide.literalByte(it) }.toString(Charsets.UTF_8)
    check(literal == "🌱".repeat(20000) + "\\u0041\$x")
    failures()
    words()
    replacements()
}
