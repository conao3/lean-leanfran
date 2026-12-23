package io.github.conao3.leanfran.kotlin.rt

import io.github.conao3.leanfran.rt.JsonSchema
import java.math.BigInteger
import java.util.TreeMap

/** One JSON Schema document. A recursive type becomes a definition under its Kotlin name. */
internal class SchemaContext private constructor(val json: JsonSchema, private val target: String) {
    private val definitionsKey = if (target == LATEST) "\$defs" else "definitions"
    private val open = HashSet<String>()
    private val definitions = TreeMap<String, Map<String, Any?>>()

    /**
     * The class of the shared [JsonSchema.named] has a binary name, with `$` for a nested class.
     */
    fun named(name: String, describe: () -> Map<String, Any?>): Map<String, Any?> {
        if (name !in definitions && open.add(name)) {
            val schema = describe()
            open.remove(name)
            if (name !in definitions) return schema
            definitions[name] = schema
        } else {
            // The outer call for the same type fills in the definition.
            definitions.putIfAbsent(name, emptyMap())
        }
        return mapOf(REF to "#/$definitionsKey/$name")
    }

    /** A nonnegative integer below [bound]. */
    fun natural(bound: BigInteger?): Map<String, Any?> {
        val schema = json.bound(json.type("integer"), "minimum", "0")
        return if (bound == null) schema
        else json.bound(schema, "exclusiveMaximum", bound.toString())
    }

    /** Adds the keys at the even positions of [bounds] with the values after them. */
    fun bounded(schema: Map<String, Any?>, bounds: Array<out String>): Map<String, Any?> {
        var result = schema
        for (i in bounds.indices step 2) result = json.bound(result, bounds[i], bounds[i + 1])
        return result
    }

    private fun document(codec: LeanCodec<*>): Map<String, Any?> {
        val root = codec.schema(this)
        // Before Draft 2019-09, the keys next to a $ref have no effect.
        val body = if (target != LATEST && REF in root) mapOf("allOf" to listOf(root)) else root
        return if (definitions.isEmpty()) body else body + (definitionsKey to definitions)
    }

    companion object {
        private const val LATEST = "draft-2020-12"
        private const val REF = "\$ref"

        fun render(codec: LeanCodec<*>, target: String): String =
            JsonSchema.of(target, codec.javaClass) { SchemaContext(it, target).document(codec) }
    }
}
