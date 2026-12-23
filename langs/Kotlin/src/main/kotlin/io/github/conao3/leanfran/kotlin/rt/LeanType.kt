package io.github.conao3.leanfran.kotlin.rt

import io.github.conao3.leanfran.kotlin.ValidationException
import io.github.conao3.leanfran.kotlin.testing.ModelRandom
import io.github.conao3.leanfran.kotlin.testing.Sampler
import io.github.conao3.leanfran.kotlin.testing.Samplers
import io.github.conao3.leanfran.kotlin.testing.retry
import io.github.conao3.leanfran.kotlin.testing.valid
import io.github.conao3.leanfran.rt.Json
import io.github.conao3.leanfran.rt.JsonInput
import io.github.conao3.leanfran.rt.JsonSchema
import io.github.conao3.leanfran.rt.Rt

/**
 * A field of a constructor.
 *
 * @param name name in Lean and JSON
 * @param offset index of an object, or byte offset of a scalar of [size] bytes
 * @param size 0 for an object, and -1 for a value that the constructor does not store
 * @param bounds the keys and values of the bounds in the JSON Schema
 */
public class LeanField<T>(
    internal val name: String,
    internal val codec: LeanCodec<T>,
    internal val offset: Int,
    internal val size: Int,
    internal vararg val bounds: String,
) {
    internal fun normalize(value: Any?): Any? = inside({ ".$name" }) { codec.normalize(value) }

    @Suppress("UNCHECKED_CAST") internal fun encode(value: Any?): Any? = codec.encode(value as T)

    @Suppress("UNCHECKED_CAST")
    internal fun write(value: Any?, out: StringBuilder) {
        out.append(Json.write(name)).append(':')
        inside({ ".$name" }) { codec.write(value as T, out) }
    }

    internal fun parse(input: JsonInput): Any? {
        val child = input.field(name).value()
        return inside({ ".$name" }) { codec.parse(child) }
    }

    /** Stores the boxed Lean value [boxed] in [target]. */
    internal fun store(target: Any?, boxed: Any?) {
        when (size) {
            0 -> Rt.setObj(target, offset, boxed)
            1 -> Rt.setScalar8(target, offset, Rt.unbox(boxed).toInt())
            2 -> Rt.setScalar16(target, offset, Rt.unbox(boxed).toInt())
            4 -> Rt.setScalar32(target, offset, Rt.unbox(boxed).toInt())
            8 -> Rt.setScalar64(target, offset, Rt.unbox(boxed))
        }
    }

    /** The values of the field for the random tests, and the simpler ones. */
    internal val sampler: Sampler<T> by lazy(LazyThreadSafetyMode.PUBLICATION) { codec.sampler() }

    @Suppress("UNCHECKED_CAST")
    internal fun shrink(value: Any?): Sequence<Any?> = sampler.shrink(value as T)

    internal fun load(source: Any?): Any? =
        when (size) {
            0 -> Rt.getObj(source, offset)
            1 -> Rt.box(Rt.getScalar8(source, offset).toLong())
            2 -> Rt.box(Rt.getScalar16(source, offset).toLong())
            4 -> Rt.box(Rt.getScalar32(source, offset).toLong() and 0xffffffffL)
            8 -> Rt.box(Rt.getScalar64(source, offset))
            else -> Rt.box(0L)
        }
}

/**
 * A constructor and the final class of its values.
 *
 * @param name name in JSON
 * @param objects number of objects in the Lean value
 * @param scalars number of bytes in the Lean value
 * @param trivial the field that represents the whole value, or -1
 * @param values reads the fields of a value
 * @param make calls the constructor, which checks the fields again
 */
public class LeanVariant<T : Any>(
    internal val name: String,
    private val objects: Int,
    private val scalars: Int,
    private val trivial: Int,
    internal val type: Class<out T>,
    private val fields: Array<LeanField<*>>,
    private val proofs: Array<LeanProof>,
    internal val values: (T) -> Array<Any?>,
    internal val make: (Array<Any?>) -> T,
) {
    /** Checks the arguments of the constructor, and copies the lists in them. */
    internal fun check(arguments: Array<out Any?>): Array<Any?> {
        val result = Array(fields.size) { fields[it].normalize(arguments[it]) }
        if (proofs.isNotEmpty()) {
            val boxed = Array(fields.size) { fields[it].encode(result[it]) }
            for (proof in proofs) proof.check(boxed)
        }
        return result
    }

    internal fun encode(value: T, tag: Int): Any? {
        val content = values(value)
        if (trivial >= 0) return fields[trivial].encode(content[trivial])
        if (objects == 0 && scalars == 0) return Rt.box(tag.toLong())
        val result = Rt.ctor(tag, objects, scalars)
        for (i in fields.indices) fields[i].store(result, fields[i].encode(content[i]))
        return result
    }

    internal fun decode(value: Any?): T =
        make(
            Array(fields.size) {
                fields[it].codec.decode(if (it == trivial) value else fields[it].load(value))
            }
        )

    internal val size: Int
        get() = fields.size

    /** Calls the constructor with random fields until the invariants hold. */
    internal fun sample(run: Long, random: ModelRandom): T =
        retry(run) { next ->
            valid { make(Array(fields.size) { fields[it].sampler.sample(next + it, random) }) }
        }

    /** The values with one simpler field. */
    internal fun shrink(value: T): Sequence<T> = sequence {
        val content = values(value)
        for (i in fields.indices) {
            for (smaller in fields[i].shrink(content[i])) {
                valid { make(content.copyOf().also { it[i] = smaller }) }?.let { yield(it) }
            }
        }
    }

    internal fun write(value: T, out: StringBuilder) {
        val content = values(value)
        out.append('{')
        for (i in fields.indices) {
            if (i > 0) out.append(',')
            fields[i].write(content[i], out)
        }
        out.append('}')
    }

    internal fun parse(input: JsonInput): Array<Any?> {
        input.fields(*Array(fields.size) { fields[it].name })
        return Array(fields.size) { fields[it].parse(input) }
    }

    internal fun text(value: T): String {
        if (fields.isEmpty()) return type.simpleName
        val content = values(value)
        return fields.indices.joinToString(prefix = "${type.simpleName}(", postfix = ")") {
            "${fields[it].name}=${content[it]}"
        }
    }

    internal fun schema(context: SchemaContext): Map<String, Any?> =
        context.json.`object`(
            *Array(fields.size) {
                val field = fields[it]
                JsonSchema.Field(
                    field.name,
                    context.bounded(field.codec.schema(context), field.bounds),
                )
            }
        )
}

/**
 * The codec of a structure, or of an inductive type when [sum] is true.
 *
 * @param name qualified name of the Kotlin type
 * @param create one function for each constructor; they run at the first use, so that types can
 *   refer to each other
 */
public class LeanType<T : Any>(
    private val name: String,
    private val sum: Boolean,
    vararg create: () -> LeanVariant<out T>,
) : LeanCodec<T>() {
    @Suppress("UNCHECKED_CAST")
    private val variants: List<LeanVariant<T>> by
        lazy(LazyThreadSafetyMode.PUBLICATION) { create.map { it() as LeanVariant<T> } }

    /** Java code can implement a sealed interface that was compiled for an old JVM. */
    private fun tag(value: Any): Int {
        val type = value.javaClass
        val tag = variants.indexOfFirst { it.type == type }
        if (tag < 0) invalid("unknown constructor")
        return tag
    }

    /** The fields of an inductive type are inside of the key `fields`. */
    private inline fun <R> content(action: () -> R): R =
        if (sum) inside({ ".fields" }, action) else action()

    /**
     * Checks the arguments of the constructor with the index [tag].
     *
     * @return the values of the properties
     * @throws ValidationException if an argument is invalid or an invariant does not hold
     */
    public fun construct(tag: Int, vararg arguments: Any?): Array<Any?> =
        inside({ "$" }) { content { variants[tag].check(arguments) } }

    /** The constructor checked and copied the content of [value]. */
    @Suppress("UNCHECKED_CAST")
    override fun normalize(value: Any?): T {
        tag(present(value))
        return value as T
    }

    override fun encode(value: T): Any? {
        val tag = tag(value)
        return variants[tag].encode(value, tag)
    }

    override fun decode(value: Any?): T {
        val tag = if (variants.size == 1) 0 else Rt.tag(value)
        return variants[tag].decode(value)
    }

    override fun sampler(): Sampler<T> =
        Sampler({ run, random ->
            // A value of a recursive type ends with the smallest constructor.
            val variant =
                if (random.depth > Samplers.DEPTH) variants.minBy { it.size }
                else if (run < variants.size) variants[run.toInt()]
                else variants[random.below(variants.size)]
            random.depth++
            try {
                variant.sample(run / variants.size, random)
            } finally {
                random.depth--
            }
        }) {
            variants[tag(it)].shrink(it)
        }

    override fun write(value: T, out: StringBuilder) {
        val variant = variants[tag(value)]
        if (!sum) return variant.write(value, out)
        out.append("{\"ctor\":").append(Json.write(variant.name)).append(",\"fields\":")
        content { variant.write(value, out) }
        out.append('}')
    }

    override fun parse(value: Any?): T {
        var input = JsonInput(value, "")
        var variant = variants[0]
        if (sum) {
            input.fields("ctor", "fields")
            val ctor = input.field("ctor")
            val name = ctor.text()
            variant = variants.find { it.name == name } ?: throw ctor.error("unknown constructor")
            input = JsonInput(input.field("fields").value(), "")
        }
        val arguments = content { variant.parse(input) }
        try {
            return variant.make(arguments)
        } catch (e: ValidationException) {
            // The path that a constructor reports starts at the object itself.
            throw ValidationException(e.path().removePrefix("$"), e.message.orEmpty())
        }
    }

    override fun schema(context: SchemaContext): Map<String, Any?> =
        context.named(name) {
            if (!sum) variants[0].schema(context)
            else
                context.json.choice(
                    *Array(variants.size) {
                        context.json.variant(variants[it].name, variants[it].schema(context))
                    }
                )
        }

    /**
     * Compares the class and the fields. A floating point number is equal to one with the same bits
     * and NaN to NaN, as in [java.lang.Double.compare].
     */
    public fun same(value: T, other: Any?): Boolean {
        if (value === other) return true
        if (other == null || value.javaClass != other.javaClass) return false
        val variant = variants[tag(value)]
        @Suppress("UNCHECKED_CAST")
        return variant.values(value).contentEquals(variant.values(other as T))
    }

    public fun hash(value: T): Int {
        val tag = tag(value)
        return 31 * variants[tag].values(value).contentHashCode() + tag
    }

    public fun text(value: T): String = variants[tag(value)].text(value)
}
