package io.github.conao3.leanfran.kotlin.testing

import io.github.conao3.leanfran.kotlin.LeanExcept
import io.github.conao3.leanfran.kotlin.LeanSome
import io.github.conao3.leanfran.kotlin.rt.LeanCodec
import io.github.conao3.leanfran.rt.InternalPanic
import io.github.conao3.leanfran.rt.Json

/**
 * A parameter of a tested function.
 *
 * @param name name for the counterexamples
 * @param codec the type, whose values the tests generate
 */
public class ModelInput<T>(internal val name: String, codec: LeanCodec<T>) {
    private val sampler = codec.sampler()

    internal fun sample(run: Long, random: ModelRandom): Any? = sampler.sample(run, random)

    @Suppress("UNCHECKED_CAST")
    internal fun shrink(value: Any?): Sequence<Any?> = sampler.shrink(value as T)
}

/**
 * A postcondition.
 *
 * @param label name of the obligation
 * @param name Lean name of the predicate
 * @param holds the predicate on the arguments followed by the result
 */
public class ModelEnsure(
    internal val label: String,
    internal val name: String,
    internal val holds: (Array<Any?>) -> Any?,
)

/**
 * Compares Kotlin functions with Lean definitions for random inputs.
 *
 * The generated object `LeanfranModelTests` of a package calls it. The environment variable
 * `LEANFRAN_RUNS` has the number of inputs, 200 without it, and `LEANFRAN_SEED` the seed, 1 without
 * it.
 */
public object ModelTester {
    /** Two failures with the same label and reason are the same to the shrinking. */
    private class Failure(val label: String, val reason: String, val detail: String) {
        fun same(other: Failure): Boolean = label == other.label && reason == other.reason
    }

    private val discard = Failure("", "", "")

    private fun <T : Any> setting(name: String, otherwise: T, read: (String) -> T?): T {
        val text = System.getenv(name).orEmpty()
        if (text.isEmpty()) return otherwise
        return read(text)
            ?: throw IllegalArgumentException("leanfran: $name is not a valid number: $text")
    }

    /**
     * Prints that a function cannot be tested.
     *
     * @return false
     */
    public fun reject(id: String, reason: String): Boolean {
        System.err.println("$id [model]: $reason")
        return false
    }

    /**
     * Fails the evaluation of a definition that generated code cannot call.
     *
     * @throws IllegalArgumentException always
     */
    public fun missing(reason: String): Nothing = throw IllegalArgumentException(reason)

    /**
     * Prints a counterexample to the standard error, or returns true.
     *
     * @param id qualified name of the function
     * @param host the function on the values of [inputs]
     * @param requires the precondition, or null
     * @param refines the Lean definition, not a function that replaces it, or null
     * @param ensures the postconditions, which are evaluated in this order
     */
    public fun check(
        id: String,
        inputs: Array<ModelInput<*>>,
        host: (Array<Any?>) -> Any?,
        requires: ((Array<Any?>) -> Any?)?,
        refines: ((Array<Any?>) -> Any?)?,
        vararg ensures: ModelEnsure,
    ): Boolean {
        val runs = setting("LEANFRAN_RUNS", 200) { text -> text.toIntOrNull()?.takeIf { it > 0 } }
        val seed = setting("LEANFRAN_SEED", 1UL) { it.toULongOrNull() }
        if (refines == null && ensures.isEmpty()) return reject(id, "expected refines or ensures")
        val random = ModelRandom(seed.toLong())
        val evaluate = { values: Array<Any?> -> test(values, host, requires, refines, ensures) }
        var run = 0
        var discarded = 0L
        while (run < runs) {
            val values =
                try {
                    Array(inputs.size) { inputs[it].sample(run + discarded + it, random) }
                } catch (e: Exception) {
                    return reject(id, "no random inputs: ${reason(e)}")
                }
            val failure = evaluate(values)
            if (failure == null) {
                run++
            } else if (failure !== discard) {
                val last = shrink(inputs, values, failure, evaluate)
                val input = inputs.indices.joinToString { "${inputs[it].name}=${text(values[it])}" }
                System.err.println("$id [${last.label}]: ${last.reason} (seed $seed, run $run)")
                System.err.println("  input: $input")
                System.err.println("  ${last.detail}")
                return false
            } else if (++discarded > 100L * runs) {
                System.err.println(
                    "$id [requires]: too many discarded inputs (seed $seed, run $run)"
                )
                return false
            }
        }
        return true
    }

    /** Replaces [values] by simpler ones with the same failure. */
    private fun shrink(
        inputs: Array<ModelInput<*>>,
        values: Array<Any?>,
        first: Failure,
        evaluate: (Array<Any?>) -> Failure?,
    ): Failure {
        var failure = first
        for (i in inputs.indices) {
            var changed = true
            while (changed) {
                changed = false
                for (smaller in inputs[i].shrink(values[i])) {
                    val candidate = values.copyOf()
                    candidate[i] = smaller
                    val next = evaluate(candidate) ?: continue
                    if (!next.same(failure)) continue
                    failure = next
                    values[i] = smaller
                    changed = true
                    break
                }
            }
        }
        return failure
    }

    private fun test(
        values: Array<Any?>,
        host: (Array<Any?>) -> Any?,
        requires: ((Array<Any?>) -> Any?)?,
        refines: ((Array<Any?>) -> Any?)?,
        ensures: Array<out ModelEnsure>,
    ): Failure? {
        var label = "requires"
        try {
            if (requires != null && !(requires(values) as Boolean)) return discard
            var expected: String? = null
            if (refines != null) {
                label = "refines"
                expected = text(refines(values))
            }
            var result: Any? = null
            var failed: String? = null
            try {
                result = host(values)
            } catch (e: Throwable) {
                failed = "failed: ${reason(e)}"
            }
            val got = failed ?: text(result)
            if (expected != null && (failed != null || expected != got)) {
                return Failure(label, "mismatch", "expected: $expected, got: $got")
            }
            for (ensure in ensures) {
                label = ensure.label
                if (failed != null || !(ensure.holds(arrayOf(*values, result)) as Boolean)) {
                    return Failure(label, "${ensure.name} does not hold", "got: $got")
                }
            }
            return null
        } catch (e: Throwable) {
            return Failure(label, "the spec failed", "error: ${reason(e)}")
        }
    }

    private val panic = Regex("^PANIC at .*?:[0-9]+:[0-9]+: ")
    private val lines = Regex("\\R")

    /** The position of a panic is that of the generated Lean file. */
    private fun reason(e: Throwable): String {
        val message = e.message.orEmpty()
        if (e is InternalPanic) return "panic: " + message.replace(panic, "").replace(lines, " ")
        return "${e.javaClass.simpleName}: ${message.replace(lines, " ")}"
    }

    /** The form that shows and compares a value. Integers of all types have the same one. */
    private fun text(value: Any?): String =
        when (value) {
            null -> "null"
            is String -> Json.write(value)
            is Unit -> "()"
            is List<*> -> value.joinToString(prefix = "[", postfix = "]") { text(it) }
            is Pair<*, *> -> "(${text(value.first)}, ${text(value.second)})"
            is LeanSome<*> -> "LeanSome(${text(value.value)})"
            is LeanExcept.Error<*> -> "Error(${text(value.error)})"
            is LeanExcept.Ok<*> -> "Ok(${text(value.value)})"
            else -> value.toString()
        }
}
