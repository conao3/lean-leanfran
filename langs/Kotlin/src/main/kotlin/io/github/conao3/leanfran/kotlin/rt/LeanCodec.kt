package io.github.conao3.leanfran.kotlin.rt

import io.github.conao3.leanfran.Lean as JavaLean
import io.github.conao3.leanfran.kotlin.LeanBytes
import io.github.conao3.leanfran.kotlin.LeanChar
import io.github.conao3.leanfran.kotlin.LeanExcept
import io.github.conao3.leanfran.kotlin.LeanIOException
import io.github.conao3.leanfran.kotlin.LeanSome
import io.github.conao3.leanfran.kotlin.ValidationException
import io.github.conao3.leanfran.kotlin.testing.Sampler
import io.github.conao3.leanfran.kotlin.testing.Samplers
import io.github.conao3.leanfran.kotlin.testing.valid
import io.github.conao3.leanfran.rt.Json
import io.github.conao3.leanfran.rt.JsonInput
import io.github.conao3.leanfran.rt.Rt
import java.math.BigInteger
import java.util.Collections

/** Runs [action], and adds [step] in front of the path of a rejected value. */
internal inline fun <R> inside(step: () -> String, action: () -> R): R =
    try {
        action()
    } catch (e: ValidationException) {
        throw ValidationException(step() + e.path(), e.message.orEmpty())
    }

internal fun invalid(reason: String): Nothing = throw ValidationException("", reason)

internal fun present(value: Any?): Any = value ?: invalid("must not be null")

private fun json(value: Any?): JsonInput = JsonInput(value, "")

/**
 * Converts between the Kotlin type [T] and Lean values, and checks what enters Lean.
 *
 * Generated code uses this class. The members with a path relative to the value are internal.
 */
public abstract class LeanCodec<T> internal constructor() {
    /** Checks a value that can come from a caller, and copies what the caller can still change. */
    internal abstract fun normalize(value: Any?): T

    /** Converts a normalized value to an owned Lean value. */
    internal abstract fun encode(value: T): Any?

    /** Converts a borrowed Lean value. */
    internal abstract fun decode(value: Any?): T

    internal abstract fun write(value: T, out: StringBuilder)

    /** Reads a value of the tree of [JsonInput.parse]. */
    internal abstract fun parse(value: Any?): T

    internal abstract fun schema(context: SchemaContext): Map<String, Any?>

    /** The values for the random tests. */
    internal abstract fun sampler(): Sampler<T>

    /** Converts a Lean value that stays with the caller. */
    public fun peek(value: Any?): T = decode(value)

    /**
     * Converts an argument of a function to an owned Lean value.
     *
     * @throws ValidationException if Lean would reject the value; its path starts with [path]
     */
    public fun box(value: T, path: String): Any? = inside({ path }) { encode(normalize(value)) }

    /** Converts the owned result of a function, and releases it. */
    public fun take(result: Any?): T =
        try {
            decode(result)
        } finally {
            Rt.dec(result)
        }

    /** Converts the owned result of a function in `EIO Empty`, and releases it. */
    public fun takeInfallible(result: Any?): T =
        try {
            decode(Rt.getObj(result, 0))
        } finally {
            Rt.dec(result)
        }

    /**
     * Converts the owned result of a function in `IO`, and releases it.
     *
     * @param borrows whether [text] leaves its argument to the caller
     * @param text the compiled `IO.Error.toString`
     * @throws LeanIOException if the function threw
     */
    public fun takeIo(result: Any?, borrows: Boolean, text: (Any?) -> Any?): T =
        try {
            val payload = Rt.getObj(result, 0)
            if (Rt.tag(result) != 0) {
                if (!borrows) Rt.inc(payload)
                val message = text(payload)
                try {
                    throw LeanIOException(Rt.asString(message))
                } finally {
                    Rt.dec(message)
                }
            }
            decode(payload)
        } finally {
            Rt.dec(result)
        }

    /** @throws ValidationException if [value] has a number that JSON cannot represent */
    public fun toJson(value: T): String =
        inside({ "$" }) { StringBuilder().also { write(normalize(value), it) }.toString() }

    /** @throws ValidationException if [text] is not the JSON of a value of this type */
    public fun fromJson(text: String): T =
        try {
            val tree = JsonInput.parse(text).value()
            inside({ "$" }) { parse(tree) }
        } catch (_: StackOverflowError) {
            throw ValidationException("$", "too many nested values")
        }

    /**
     * Returns the JSON Schema of the type.
     *
     * @param target `draft-2020-12`, `draft-07` or `openapi-3.0`
     * @throws IllegalArgumentException if [target] is another one
     */
    public fun jsonSchema(target: String): String = SchemaContext.render(this, target)

    /** The codecs of the Lean types. */
    public companion object {
        @JvmField public val nat: LeanCodec<BigInteger> = NatCodec(null)
        @JvmField public val int: LeanCodec<BigInteger> = IntCodec
        @JvmField public val bool: LeanCodec<Boolean> = BoolCodec
        @JvmField public val string: LeanCodec<String> = StringCodec
        @JvmField public val char: LeanCodec<LeanChar> = CharCodec
        @JvmField public val float: LeanCodec<Double> = FloatCodec
        @JvmField public val float32: LeanCodec<Float> = Float32Codec
        @JvmField public val unit: LeanCodec<Unit> = UnitCodec
        @JvmField public val bytes: LeanCodec<LeanBytes> = BytesCodec

        @JvmField
        public val uint8: LeanCodec<UByte> = word(8, false, { it.toLong() }, { it.toUByte() })

        @JvmField
        public val uint16: LeanCodec<UShort> = word(16, false, { it.toLong() }, { it.toUShort() })

        @JvmField
        public val uint32: LeanCodec<UInt> = word(32, false, { it.toLong() }, { it.toUInt() })

        @JvmField
        public val uint64: LeanCodec<ULong> = word(64, false, { it.toLong() }, { it.toULong() })

        @JvmField public val int8: LeanCodec<Byte> = word(8, true, { it.toLong() }, { it.toByte() })

        @JvmField
        public val int16: LeanCodec<Short> = word(16, true, { it.toLong() }, { it.toShort() })

        @JvmField public val int32: LeanCodec<Int> = word(32, true, { it.toLong() }, { it.toInt() })

        @JvmField public val int64: LeanCodec<Long> = word(64, true, { it }, { it })

        private fun <T : Any> word(
            bits: Int,
            signed: Boolean,
            bitsOf: (T) -> Long,
            of: (Long) -> T,
        ): LeanCodec<T> = WordCodec(bits, signed, bitsOf, of)

        /** `Fin bound` for a [bound] of at most 2^31. */
        public fun finInt(bound: String): LeanCodec<Int> =
            FinCodec(BigInteger(bound), { it.toLong() }, { it.toInt() })

        /** `Fin bound` for a [bound] above 2^31 and up to 2^63. */
        public fun finLong(bound: String): LeanCodec<Long> =
            FinCodec(BigInteger(bound), { it }, { it })

        /** `Fin bound` for a [bound] above 2^63. */
        public fun finBig(bound: String): LeanCodec<BigInteger> = NatCodec(BigInteger(bound))

        public fun <T> list(item: LeanCodec<T>): LeanCodec<List<T>> = ListCodec(item)

        public fun <T> array(item: LeanCodec<T>): LeanCodec<List<T>> = ArrayCodec(item)

        /** `Option` of a type whose values are not null. */
        public fun <T : Any> option(item: LeanCodec<T>): LeanCodec<T?> =
            OptionCodec(item, { it }, { it })

        /** `Option` of a type for which null is a value. */
        public fun <T> nested(item: LeanCodec<T>): LeanCodec<LeanSome<T>?> =
            OptionCodec(item, { (it as? LeanSome<*> ?: invalid("expected LeanSome")).value }) {
                LeanSome(it)
            }

        public fun <A, B> pair(fst: LeanCodec<A>, snd: LeanCodec<B>): LeanCodec<Pair<A, B>> =
            PairCodec(fst, snd)

        public fun <E, A> except(
            error: LeanCodec<E>,
            value: LeanCodec<A>,
        ): LeanCodec<LeanExcept<E, A>> = ExceptCodec(error, value)

        /** A subtype without a name: the values of [item] that satisfy [proof]. */
        public fun <T> refined(
            item: LeanCodec<T>,
            proof: LeanProof,
            vararg bounds: String,
        ): LeanCodec<T> = RefinedCodec(item, proof, bounds)

        /**
         * An inductive type whose constructors have no fields.
         *
         * @param name qualified name of the Kotlin type
         * @param values the constants, in the order of the constructors
         * @param names the names of the constants in JSON
         */
        public fun <T : Enum<T>> enumeration(
            name: String,
            values: List<T>,
            vararg names: String,
        ): LeanCodec<T> = EnumerationCodec(name, values, names)
    }
}

private abstract class ScalarCodec<T : Any>(private val type: String) : LeanCodec<T>() {
    override fun write(value: T, out: StringBuilder) {
        out.append(value)
    }

    override fun schema(context: SchemaContext): Map<String, Any?> = context.json.type(type)
}

private object BoolCodec : ScalarCodec<Boolean>("boolean") {
    override fun normalize(value: Any?): Boolean = present(value) as Boolean

    override fun encode(value: Boolean): Any? = Rt.box(if (value) 1L else 0L)

    override fun decode(value: Any?): Boolean = Rt.unbox(value) != 0L

    override fun parse(value: Any?): Boolean = json(value).bool()

    override fun sampler(): Sampler<Boolean> = Samplers.bool
}

private object IntCodec : ScalarCodec<BigInteger>("integer") {
    override fun normalize(value: Any?): BigInteger = JavaLean.integer(value as BigInteger?, "")

    override fun encode(value: BigInteger): Any? = Rt.integer(value)

    override fun decode(value: Any?): BigInteger = Rt.asBigInteger(value)

    override fun parse(value: Any?): BigInteger = json(value).integer()

    override fun sampler(): Sampler<BigInteger> = Samplers.int
}

/** `Nat`, and `Fin` with a bound that no primitive type holds. */
private class NatCodec(private val bound: BigInteger?) : ScalarCodec<BigInteger>("integer") {
    override fun normalize(value: Any?): BigInteger =
        if (bound == null) JavaLean.nat(value as BigInteger?, "")
        else JavaLean.finite(value as BigInteger?, bound, "")

    override fun encode(value: BigInteger): Any? = Rt.integer(value)

    override fun decode(value: Any?): BigInteger = Rt.asBigInteger(value)

    override fun parse(value: Any?): BigInteger = normalize(json(value).integer())

    override fun schema(context: SchemaContext): Map<String, Any?> = context.natural(bound)

    override fun sampler(): Sampler<BigInteger> =
        if (bound == null) Samplers.nat
        else Samplers.integer(BigInteger.ZERO, bound - BigInteger.ONE)
}

private class FinCodec<T : Any>(
    private val bound: BigInteger,
    private val toLong: (T) -> Long,
    private val of: (Long) -> T,
) : ScalarCodec<T>("integer") {
    @Suppress("UNCHECKED_CAST")
    override fun normalize(value: Any?): T {
        val checked = present(value) as T
        JavaLean.finite(toLong(checked), bound, "")
        return checked
    }

    override fun encode(value: T): Any? = Rt.box(toLong(value))

    override fun decode(value: Any?): T = of(Rt.unbox(value))

    override fun parse(value: Any?): T =
        of(JavaLean.finite(json(value).integer(), bound, "").toLong())

    override fun schema(context: SchemaContext): Map<String, Any?> = context.natural(bound)

    override fun sampler(): Sampler<T> =
        Samplers.map(
            Samplers.integer(BigInteger.ZERO, bound - BigInteger.ONE),
            { of(it.toLong()) },
            { BigInteger.valueOf(toLong(it)) },
        )
}

/** An integer of a fixed width, which Lean keeps as its zero-extended bits. */
private class WordCodec<T : Any>(
    private val bits: Int,
    private val signed: Boolean,
    private val toLong: (T) -> Long,
    private val of: (Long) -> T,
) : ScalarCodec<T>("integer") {
    @Suppress("UNCHECKED_CAST") override fun normalize(value: Any?): T = present(value) as T

    override fun encode(value: T): Any? = Rt.box(toLong(value) and (-1L ushr (64 - bits)))

    override fun decode(value: Any?): T = of(Rt.unbox(value))

    override fun parse(value: Any?): T {
        val input = json(value)
        return of(
            if (signed) input.signed(bits)
            else JavaLean.unsigned(input.integer(), bits, "").toLong()
        )
    }

    override fun schema(context: SchemaContext): Map<String, Any?> =
        context.json.integer(signed, bits)

    override fun sampler(): Sampler<T> = Samplers.word(bits, signed, toLong, of)
}

private object StringCodec : ScalarCodec<String>("string") {
    override fun normalize(value: Any?): String = JavaLean.string(value as String?, "")

    override fun encode(value: String): Any? = Rt.string(value)

    override fun decode(value: Any?): String = Rt.asString(value)

    override fun write(value: String, out: StringBuilder) {
        out.append(Json.write(value))
    }

    override fun parse(value: Any?): String = json(value).text()

    override fun sampler(): Sampler<String> = Samplers.string
}

private object CharCodec : ScalarCodec<LeanChar>("string") {
    /** Reflection reaches the functions that take the bare [Int], so the code is checked again. */
    override fun normalize(value: Any?): LeanChar {
        val char = present(value) as LeanChar
        JavaLean.scalar(char.code, "")
        return char
    }

    override fun encode(value: LeanChar): Any? = Rt.box(value.code.toLong())

    override fun decode(value: Any?): LeanChar = LeanChar.of(Rt.unbox(value).toInt())

    override fun write(value: LeanChar, out: StringBuilder) {
        out.append(Json.write(value.toString()))
    }

    override fun parse(value: Any?): LeanChar {
        val text = json(value).text()
        if (text.codePointCount(0, text.length) != 1) invalid("must have exactly one character")
        return LeanChar.of(text.codePointAt(0))
    }

    override fun schema(context: SchemaContext): Map<String, Any?> =
        context.json.type("string") + mapOf("minLength" to 1, "maxLength" to 1)

    override fun sampler(): Sampler<LeanChar> = Samplers.char
}

/** [JsonInput] also reads the names of non-finite numbers, which JSON has no number for. */
private fun number(value: Any?): JsonInput {
    if (value is String) invalid("expected a number")
    return json(value)
}

private object FloatCodec : ScalarCodec<Double>("number") {
    override fun normalize(value: Any?): Double = present(value) as Double

    override fun encode(value: Double): Any? = Rt.boxFloat(value)

    override fun decode(value: Any?): Double = Rt.unboxFloat(value)

    override fun write(value: Double, out: StringBuilder) {
        if (!value.isFinite()) invalid("JSON has no number for $value")
        out.append(value)
    }

    override fun parse(value: Any?): Double = number(value).float64()

    override fun sampler(): Sampler<Double> = Samplers.float
}

private object Float32Codec : ScalarCodec<Float>("number") {
    override fun normalize(value: Any?): Float = present(value) as Float

    override fun encode(value: Float): Any? = Rt.boxFloat32(value)

    override fun decode(value: Any?): Float = Rt.unboxFloat32(value)

    override fun write(value: Float, out: StringBuilder) {
        if (!value.isFinite()) invalid("JSON has no number for $value")
        out.append(value)
    }

    override fun parse(value: Any?): Float = number(value).float32()

    override fun sampler(): Sampler<Float> = Samplers.float32
}

private object UnitCodec : LeanCodec<Unit>() {
    override fun normalize(value: Any?): Unit = present(value) as Unit

    override fun encode(value: Unit): Any? = Rt.box(0L)

    override fun decode(value: Any?): Unit = Unit

    override fun write(value: Unit, out: StringBuilder) {
        out.append("null")
    }

    override fun parse(value: Any?) {
        json(value).unit()
    }

    override fun schema(context: SchemaContext): Map<String, Any?> = context.json.unit()

    override fun sampler(): Sampler<Unit> = Samplers.unit
}

private object BytesCodec : LeanCodec<LeanBytes>() {
    override fun normalize(value: Any?): LeanBytes = present(value) as LeanBytes

    override fun encode(value: LeanBytes): Any? = Rt.bytes(value)

    override fun decode(value: Any?): LeanBytes = Rt.asBytes(value)

    override fun write(value: LeanBytes, out: StringBuilder) {
        out.append('"').append(value).append('"')
    }

    override fun parse(value: Any?): LeanBytes = json(value).bytes()

    override fun schema(context: SchemaContext): Map<String, Any?> = context.json.bytes()

    override fun sampler(): Sampler<LeanBytes> = Samplers.bytes
}

private abstract class SequenceCodec<T>(protected val item: LeanCodec<T>) : LeanCodec<List<T>>() {
    protected fun <S> convert(items: Iterable<S>, size: Int, read: (S) -> T): List<T> {
        val result = ArrayList<T>(size)
        inside({ "[${result.size}]" }) { for (x in items) result.add(read(x)) }
        return Collections.unmodifiableList(result)
    }

    override fun normalize(value: Any?): List<T> {
        val items = present(value) as List<*>
        return convert(items, items.size, item::normalize)
    }

    override fun write(value: List<T>, out: StringBuilder) {
        out.append('[')
        var index = 0
        inside({ "[$index]" }) {
            for (x in value) {
                if (index > 0) out.append(',')
                item.write(x, out)
                index++
            }
        }
        out.append(']')
    }

    override fun parse(value: Any?): List<T> {
        val items = value as? List<*> ?: invalid("expected array")
        return convert(items, items.size, item::parse)
    }

    override fun schema(context: SchemaContext): Map<String, Any?> =
        context.json.array(item.schema(context))

    override fun sampler(): Sampler<List<T>> = Samplers.list(item.sampler())
}

private class ListCodec<T>(item: LeanCodec<T>) : SequenceCodec<T>(item) {
    override fun encode(value: List<T>): Any? {
        var result: Any? = Rt.box(0L)
        for (i in value.indices.reversed()) {
            val cell = Rt.ctor(1, 2, 0)
            Rt.setObj(cell, 0, item.encode(value[i]))
            Rt.setObj(cell, 1, result)
            result = cell
        }
        return result
    }

    override fun decode(value: Any?): List<T> {
        val result = ArrayList<T>()
        var rest = value
        while (Rt.tag(rest) != 0) {
            result.add(item.decode(Rt.getObj(rest, 0)))
            rest = Rt.getObj(rest, 1)
        }
        return Collections.unmodifiableList(result)
    }
}

private class ArrayCodec<T>(item: LeanCodec<T>) : SequenceCodec<T>(item) {
    override fun encode(value: List<T>): Any? =
        Rt.array(*Array(value.size) { item.encode(value[it]) })

    override fun decode(value: Any?): List<T> {
        val size = Rt.arraySize(value)
        return convert(0 until size, size) { item.decode(Rt.arrayGet(value, it)) }
    }
}

/** [valueOf] reads the value of a present [O], and [some] is its inverse. */
private class OptionCodec<T, O>(
    private val item: LeanCodec<T>,
    private val valueOf: (Any) -> Any?,
    private val some: (T) -> O & Any,
) : LeanCodec<O?>() {
    @Suppress("UNCHECKED_CAST") private fun content(value: O & Any): T = valueOf(value) as T

    override fun normalize(value: Any?): O? =
        if (value == null) null else some(inside({ ".value" }) { item.normalize(valueOf(value)) })

    override fun encode(value: O?): Any? {
        if (value == null) return Rt.box(0L)
        return Rt.ctor(1, 1, 0).also { Rt.setObj(it, 0, item.encode(content(value))) }
    }

    override fun decode(value: Any?): O? =
        if (Rt.tag(value) == 0) null else some(item.decode(Rt.getObj(value, 0)))

    override fun write(value: O?, out: StringBuilder) {
        out.append('{')
        if (value != null) out.field("value", item, content(value))
        out.append('}')
    }

    override fun parse(value: Any?): O? {
        if (value is Map<*, *> && value.isEmpty()) return null
        val input = json(value)
        input.fields("value")
        return some(input.read("value", item))
    }

    override fun schema(context: SchemaContext): Map<String, Any?> =
        context.json.option(item.schema(context))

    override fun sampler(): Sampler<O?> = Samplers.option(item.sampler(), ::content, some)
}

private fun <T> StringBuilder.field(name: String, codec: LeanCodec<T>, value: T) {
    append(Json.write(name)).append(':')
    inside({ ".$name" }) { codec.write(value, this) }
}

private fun <T> JsonInput.read(name: String, codec: LeanCodec<T>): T {
    val child = field(name).value()
    return inside({ ".$name" }) { codec.parse(child) }
}

private class PairCodec<A, B>(private val fst: LeanCodec<A>, private val snd: LeanCodec<B>) :
    LeanCodec<Pair<A, B>>() {
    override fun normalize(value: Any?): Pair<A, B> {
        val pair = present(value) as Pair<*, *>
        return Pair(
            inside({ ".fst" }) { fst.normalize(pair.first) },
            inside({ ".snd" }) { snd.normalize(pair.second) },
        )
    }

    override fun encode(value: Pair<A, B>): Any? =
        Rt.ctor(0, 2, 0).also {
            Rt.setObj(it, 0, fst.encode(value.first))
            Rt.setObj(it, 1, snd.encode(value.second))
        }

    override fun decode(value: Any?): Pair<A, B> =
        Pair(fst.decode(Rt.getObj(value, 0)), snd.decode(Rt.getObj(value, 1)))

    override fun write(value: Pair<A, B>, out: StringBuilder) {
        out.append('{')
        out.field("fst", fst, value.first)
        out.append(',')
        out.field("snd", snd, value.second)
        out.append('}')
    }

    override fun parse(value: Any?): Pair<A, B> {
        val input = json(value)
        input.fields("fst", "snd")
        return Pair(input.read("fst", fst), input.read("snd", snd))
    }

    override fun schema(context: SchemaContext): Map<String, Any?> =
        context.json.pair(fst.schema(context), snd.schema(context))

    override fun sampler(): Sampler<Pair<A, B>> = Samplers.pair(fst.sampler(), snd.sampler())
}

private class ExceptCodec<E, A>(private val error: LeanCodec<E>, private val ok: LeanCodec<A>) :
    LeanCodec<LeanExcept<E, A>>() {
    // Java code can implement a sealed interface that was compiled for an old JVM.
    override fun normalize(value: Any?): LeanExcept<E, A> =
        when (present(value)) {
            is LeanExcept.Error<*> ->
                LeanExcept.Error(
                    inside({ ".error" }) { error.normalize((value as LeanExcept.Error<*>).error) }
                )
            is LeanExcept.Ok<*> ->
                LeanExcept.Ok(
                    inside({ ".value" }) { ok.normalize((value as LeanExcept.Ok<*>).value) }
                )
            else -> invalid("unknown constructor")
        }

    override fun encode(value: LeanExcept<E, A>): Any? =
        when (value) {
            is LeanExcept.Error<E> ->
                Rt.ctor(0, 1, 0).also { Rt.setObj(it, 0, error.encode(value.error)) }
            is LeanExcept.Ok<A> ->
                Rt.ctor(1, 1, 0).also { Rt.setObj(it, 0, ok.encode(value.value)) }
        }

    override fun decode(value: Any?): LeanExcept<E, A> {
        val payload = Rt.getObj(value, 0)
        return if (Rt.tag(value) == 0) LeanExcept.Error(error.decode(payload))
        else LeanExcept.Ok(ok.decode(payload))
    }

    override fun write(value: LeanExcept<E, A>, out: StringBuilder) {
        out.append('{')
        when (value) {
            is LeanExcept.Error<E> -> out.field("error", error, value.error)
            is LeanExcept.Ok<A> -> out.field("value", ok, value.value)
        }
        out.append('}')
    }

    override fun parse(value: Any?): LeanExcept<E, A> {
        val input = json(value)
        if (value is Map<*, *> && value.containsKey("error")) {
            input.fields("error")
            return LeanExcept.Error(input.read("error", error))
        }
        input.fields("value")
        return LeanExcept.Ok(input.read("value", ok))
    }

    override fun schema(context: SchemaContext): Map<String, Any?> =
        context.json.except(error.schema(context), ok.schema(context))

    override fun sampler(): Sampler<LeanExcept<E, A>> =
        Samplers.except(error.sampler(), ok.sampler())
}

/**
 * An invariant that a compiled `Decidable` instance checks.
 *
 * @param field name of the proof field, or an empty string for a subtype without a name
 * @param message the proposition
 * @param owned the arguments that [decide] consumes
 * @param decide the instance, whose arguments are the values of the fields before the proof
 */
public class LeanProof(
    private val field: String,
    private val message: String,
    private val owned: IntArray,
    private val decide: (Array<Any?>) -> Boolean,
) {
    internal fun check(values: Array<Any?>) {
        for (i in owned) Rt.inc(values[i])
        if (!decide(values)) {
            throw ValidationException(if (field.isEmpty()) "" else ".$field", message)
        }
    }
}

private class EnumerationCodec<T : Enum<T>>(
    private val name: String,
    private val values: List<T>,
    private val names: Array<out String>,
) : LeanCodec<T>() {
    @Suppress("UNCHECKED_CAST") override fun normalize(value: Any?): T = present(value) as T

    override fun encode(value: T): Any? = Rt.box(value.ordinal.toLong())

    override fun decode(value: Any?): T = values[Rt.tag(value)]

    override fun write(value: T, out: StringBuilder) {
        out.append(Json.write(names[value.ordinal]))
    }

    override fun parse(value: Any?): T {
        val index = names.indexOf(json(value).text())
        return values.getOrNull(index) ?: invalid("unknown constructor")
    }

    override fun schema(context: SchemaContext): Map<String, Any?> =
        context.named(name) { context.json.enumeration(*names) }

    override fun sampler(): Sampler<T> = Samplers.choice(values)
}

private class RefinedCodec<T>(
    private val item: LeanCodec<T>,
    private val proof: LeanProof,
    private val bounds: Array<out String>,
) : LeanCodec<T>() {
    private fun checked(value: T): T {
        proof.check(arrayOf(item.encode(value)))
        return value
    }

    override fun normalize(value: Any?): T = checked(item.normalize(value))

    override fun encode(value: T): Any? = item.encode(value)

    override fun decode(value: Any?): T = item.decode(value)

    override fun write(value: T, out: StringBuilder): Unit = item.write(value, out)

    override fun parse(value: Any?): T = checked(item.parse(value))

    override fun schema(context: SchemaContext): Map<String, Any?> =
        context.bounded(item.schema(context), bounds)

    override fun sampler(): Sampler<T> =
        item.sampler().filter { value ->
            valid { proof.check(arrayOf(item.encode(value))) } != null
        }
}
