package io.github.conao3.leanfran.kotlin.testing

import io.github.conao3.leanfran.kotlin.LeanBytes
import io.github.conao3.leanfran.kotlin.LeanChar
import io.github.conao3.leanfran.kotlin.LeanExcept
import io.github.conao3.leanfran.kotlin.ValidationException
import java.math.BigInteger

/** A generator whose sequence depends only on the seed. */
internal class ModelRandom(private var state: Long) {
    /** The nesting of the value of an inductive type that is being generated. */
    var depth = 0

    /** SplitMix64. */
    fun next(): Long {
        state += -0x61c8864680b583ebL
        var z = state
        z = (z xor (z ushr 30)) * -0x40a7b892e31b1a47L
        z = (z xor (z ushr 27)) * -0x6b2fb644ecceee15L
        return z xor (z ushr 31)
    }

    fun below(bound: Int): Int = java.lang.Long.remainderUnsigned(next(), bound.toLong()).toInt()
}

/**
 * The inputs of one type: the boundary values for the first runs, then random ones.
 *
 * @param sample the value for a run
 * @param shrink the simpler values to try in place of a failing one, in a fixed order
 */
internal class Sampler<T>(
    val sample: (run: Long, random: ModelRandom) -> T,
    val shrink: (T) -> Sequence<T>,
) {
    /** The values that [allowed] keeps. */
    fun filter(allowed: (T) -> Boolean): Sampler<T> =
        Sampler({ run, random -> retry(run) { sample(it, random).takeIf(allowed) } }) {
            shrink(it).filter(allowed)
        }
}

private const val ATTEMPTS = 1000

/** The first value of [create], which returns null for a value that an invariant rejects. */
internal fun <T> retry(run: Long, create: (Long) -> T?): T {
    for (attempt in 0 until ATTEMPTS) create(run + attempt)?.let {
        return it
    }
    throw IllegalStateException("no random value satisfies the invariants of the type")
}

/** Runs [create], and returns null if an invariant rejects the value. */
internal fun <T : Any> valid(create: () -> T): T? =
    try {
        create()
    } catch (_: ValidationException) {
        null
    }

internal object Samplers {
    private val wide = BigInteger.ONE.shiftLeft(64)
    private val edges = listOf<Long>(0, 1, -1, 2, 255, 256).map(BigInteger::valueOf)

    val nat = integer(BigInteger.ZERO, wide)
    val int = integer(wide.negate(), wide)
    val unit = Sampler({ _, _ -> Unit }) { emptySequence() }

    val bool =
        Sampler({ run, random -> if (run < 2) run == 1L else random.next() < 0 }) {
            if (it) sequenceOf(false) else emptySequence()
        }

    private val reals =
        listOf(0.0, 1.0, -1.0, 0.5, Double.MAX_VALUE, java.lang.Double.MIN_VALUE, -0.0)

    val float =
        Sampler({ run, random ->
            if (run < reals.size) reals[run.toInt()] else random.next() / 1024.0
        }) { x ->
            if (x == 0.0) emptySequence()
            else sequenceOf(0.0, kotlin.math.truncate(x)).distinct().filter { it != x }
        }

    private val singles = listOf(0f, 1f, -1f, 0.5f, Float.MAX_VALUE, java.lang.Float.MIN_VALUE, -0f)

    val float32 =
        Sampler({ run, random ->
            if (run < singles.size) singles[run.toInt()] else random.next().toInt() / 1024f
        }) { x ->
            if (x == 0f) emptySequence()
            else sequenceOf(0f, kotlin.math.truncate(x)).distinct().filter { it != x }
        }

    private val chars =
        listOf('a'.code, 0, '"'.code, 0xe9, 0xffff, 0x1f600, 0x10ffff).map(LeanChar::of)

    val char =
        Sampler({ run, random ->
            if (run < chars.size) chars[run.toInt()]
            else {
                val code = random.below(if (random.next() < 0) 0x80 else 0x110000)
                if (code in 0xd800..0xdfff) chars[0] else LeanChar.of(code)
            }
        }) {
            if (it == chars[0]) emptySequence() else sequenceOf(chars[0])
        }

    private val texts = listOf("", "a", "\ud83d\ude00", "e\u0301", "\u0000\"\\")

    val string =
        Sampler({ run, random ->
            if (run < texts.size) texts[run.toInt()]
            else
                (0 until random.below(12)).joinToString("") {
                    char.sample(random.below(20).toLong(), random).toString()
                }
        }) { text ->
            shorter(text.codePoints().toArray().map(LeanChar::of), char).map { it.joinToString("") }
        }

    private val octets = list(integer(BigInteger.ZERO, BigInteger.valueOf(255)))

    val bytes =
        Sampler({ run, random -> bytes(octets.sample(run, random)) }) { value ->
            octets
                .shrink(value.toByteArray().map { BigInteger.valueOf(it.toLong() and 0xff) })
                .map(::bytes)
        }

    private fun bytes(items: List<BigInteger>): LeanBytes =
        LeanBytes.copyOf(ByteArray(items.size) { items[it].toByte() })

    /** The values of [item] as those of another type. */
    fun <A, B> map(item: Sampler<A>, to: (A) -> B, from: (B) -> A): Sampler<B> =
        Sampler({ run, random -> to(item.sample(run, random)) }) { item.shrink(from(it)).map(to) }

    /** The values of a type with [bits] bits, as the number that [of] takes. */
    fun <T> word(
        bits: Int,
        signed: Boolean,
        toLong: (T) -> Long,
        of: (Long) -> T,
    ): Sampler<T> {
        val size = BigInteger.ONE.shiftLeft(bits)
        val min = if (signed) size.shiftRight(1).negate() else BigInteger.ZERO
        return map(integer(min, min + size - BigInteger.ONE), { of(it.toLong()) }) {
            val value = BigInteger.valueOf(toLong(it))
            if (signed || value.signum() >= 0) value else value + size
        }
    }

    fun integer(min: BigInteger, max: BigInteger): Sampler<BigInteger> {
        val one = BigInteger.ONE
        val first =
            (edges.take(3) + listOf(min, max, min + one, max - one) + edges.drop(3))
                .distinct()
                .filter { it in min..max }
        val size = max - min + one
        return Sampler({ run, random ->
            if (run < first.size) first[run.toInt()]
            // Half of the numbers are small, so that they meet the usual conditions.
            else if (random.next() < 0) {
                val small = random.below(401) - (if (min.signum() < 0) 200 else 0)
                BigInteger.valueOf(small.toLong()).max(min).min(max)
            } else {
                val high = BigInteger.valueOf(random.next()).shiftLeft(64)
                min + (high + BigInteger.valueOf(random.next())).mod(size)
            }
        }) { value ->
            smaller(value).filter { it in min..max }
        }
    }

    /** 0, then numbers that come closer to [n] by half of the distance. */
    private fun smaller(n: BigInteger): Sequence<BigInteger> = sequence {
        if (n.signum() == 0) return@sequence
        yield(BigInteger.ZERO)
        val two = BigInteger.TWO
        var delta = n / two
        while (delta.signum() != 0) {
            yield(n - delta)
            // A condition such as an even number can reject every one of the steps above.
            if (delta.abs() > BigInteger.ONE) {
                yield(n - delta + BigInteger.valueOf(n.signum().toLong()))
            }
            delta /= two
        }
    }

    fun <T> list(item: Sampler<T>): Sampler<List<T>> =
        Sampler({ run, random ->
            // A type that contains lists of itself ends with an empty one.
            val size =
                if (random.depth > DEPTH) 0 else if (run < 2) run.toInt() else random.below(12)
            List(size) {
                item.sample(if (run < 20) run + it else random.below(40).toLong(), random)
            }
        }) {
            shorter(it, item)
        }

    private fun <T> shorter(items: List<T>, item: Sampler<T>): Sequence<List<T>> = sequence {
        if (items.isEmpty()) return@sequence
        yield(emptyList())
        if (items.size > 3) yield(items.take(items.size / 2))
        for (i in items.indices) yield(items.take(i) + items.drop(i + 1))
        for (i in items.indices) {
            for (smaller in item.shrink(items[i])) {
                yield(items.take(i) + listOf(smaller) + items.drop(i + 1))
            }
        }
    }

    /** [some] makes a present value, and [valueOf] reads it. */
    fun <T, O> option(
        item: Sampler<T>,
        valueOf: (O & Any) -> T,
        some: (T) -> O & Any,
    ): Sampler<O?> =
        Sampler({ run, random ->
            val absent = run == 0L || run > 8 && random.below(4) == 0 || random.depth > DEPTH
            if (absent) null else some(item.sample(run - 1, random))
        }) { value ->
            if (value == null) emptySequence()
            else sequenceOf<O?>(null) + item.shrink(valueOf(value)).map(some)
        }

    fun <A, B> pair(fst: Sampler<A>, snd: Sampler<B>): Sampler<Pair<A, B>> =
        Sampler({ run, random -> Pair(fst.sample(run, random), snd.sample(run + 1, random)) }) {
            (a, b) ->
            fst.shrink(a).map { Pair(it, b) } + snd.shrink(b).map { Pair(a, it) }
        }

    fun <E, A> except(error: Sampler<E>, ok: Sampler<A>): Sampler<LeanExcept<E, A>> =
        Sampler({ run, random ->
            val fails = if (run < 8) run % 2 == 1L else random.below(4) == 0
            if (fails) LeanExcept.Error(error.sample(run / 2, random))
            else LeanExcept.Ok(ok.sample(run / 2, random))
        }) { value ->
            when (value) {
                is LeanExcept.Error<E> -> error.shrink(value.error).map { LeanExcept.Error(it) }
                is LeanExcept.Ok<A> -> ok.shrink(value.value).map { LeanExcept.Ok(it) }
            }
        }

    fun <T> choice(values: List<T>): Sampler<T> =
        Sampler({ run, random ->
            if (run < values.size) values[run.toInt()] else values[random.below(values.size)]
        }) {
            values.take(values.indexOf(it)).asSequence()
        }

    /** The nesting from which on the values of recursive types become small. */
    const val DEPTH: Int = 3
}
