import boundary.Boundaries
import io.github.conao3.leanfran.kotlin.LeanBytes
import io.github.conao3.leanfran.kotlin.LeanChar
import io.github.conao3.leanfran.kotlin.LeanExcept
import io.github.conao3.leanfran.kotlin.ValidationException
import java.lang.reflect.InvocationTargetException
import java.math.BigInteger

private fun <R> throws(type: Class<out Throwable>, message: String, action: () -> R): Throwable {
    val result =
        try {
            action()
        } catch (e: Throwable) {
            val cause = if (e is InvocationTargetException) e.targetException else e
            check(type.isInstance(cause)) { "expected ${type.name} for $message, found $cause" }
            return cause
        }
    error("expected ${type.name} for $message, found $result")
}

private fun invalid(path: String, action: () -> Any?) {
    val e = throws(ValidationException::class.java, path, action) as ValidationException
    check(e.path() == path) { "expected $path, found ${e.path()}: ${e.message}" }
}

/** An integer that lies about its value. */
private class Liar(value: Long) : BigInteger(value.toString()) {
    var sign = 1

    override fun signum(): Int = sign

    override fun compareTo(other: BigInteger): Int = -1

    override fun toByte(): Byte = 0

    override fun toShort(): Short = 0
}

private val leaf: Boundaries.Tree = Boundaries.Tree.Leaf(LeanBytes.copyOf(byteArrayOf(1)))

private fun lists() {
    val source = mutableListOf(leaf)
    val branch = Boundaries.Tree.Branch(source)
    source.add(leaf)
    check(branch.children.size == 1)
    val result = Boundaries.trees(source, BigInteger.ONE)
    for (list in listOf(branch.children, branch.copy().children, result)) {
        @Suppress("UNCHECKED_CAST")
        throws(UnsupportedOperationException::class.java, "a change of a list") {
            (list as MutableList<Boundaries.Tree>).add(leaf)
        }
    }
    val inner = mutableListOf(true)
    val limits = Boundaries.Limits(3u, "a", emptyList(), inner, BigInteger.ZERO, null)
    inner.clear()
    check(limits.xs == listOf(true))
    @Suppress("UNCHECKED_CAST")
    invalid("$.fields.children[0]") {
        Boundaries.Tree.Branch(listOf<Any?>(null) as List<Boundaries.Tree>)
    }
}

private fun integers() {
    val small = Boundaries.Small(Liar(2))
    check(small.value.javaClass == BigInteger::class.java && small.value == BigInteger.TWO)
    invalid("$.value") { Boundaries.Small(Liar(3)) }
    invalid("$.value") { Boundaries.Small(Liar(-1)) }
    invalid("$.x") { Boundaries.huge(Liar(-1)) }
    check(Boundaries.effect(Liar(5)).javaClass == BigInteger::class.java)
}

private fun copies() {
    val small = Boundaries.Small(BigInteger.ONE)
    invalid("$.value") { small.copy(value = BigInteger.TEN) }
    invalid("$.value") { small.copy(BigInteger.ONE.negate()) }
    for (type in Boundaries::class.java.declaredClasses) {
        val names = type.declaredMethods.map { it.name }
        // Lean fields can have such names, which Kotlin reads as properties.
        check(names.none { Regex("component[0-9]+").matches(it) }) { "$type has a component" }
    }
}

/** The JVM signature of a function with a [LeanChar] takes the bare Int. */
private fun characters() {
    val function = Boundaries::class.java.methods.single { it.name.startsWith("character-") }
    check(function.invoke(Boundaries, 0x1f34e) == 0x1f34e)
    for (code in listOf(-1, 0xd800, 0x110000)) {
        invalid("$.c") { function.invoke(Boundaries, code) }
    }
    val constructor =
        Boundaries.Mixed::class.java.declaredConstructors.first {
            Int::class.java in it.parameterTypes
        }
    constructor.isAccessible = true
    val arguments =
        constructor.parameterTypes.map<Class<*>, Any?> {
            when (it) {
                BigInteger::class.java -> BigInteger.ONE
                Long::class.java -> 1L
                Double::class.java -> 1.0
                Float::class.java -> 1f
                Boolean::class.java -> true
                Short::class.java -> 1.toShort()
                Int::class.java -> 0xdfff
                else -> null
            }
        }
    invalid("$.cp") { constructor.newInstance(*arguments.toTypedArray()) }
}

private fun subclasses() {
    val fake: Boundaries.Tree = FakeTree()
    invalid("$.t") { Boundaries.tree(fake) }
    invalid("$.xs[1]") { Boundaries.trees(listOf(leaf, fake), BigInteger.ONE) }
    invalid("$.fields.children[0]") { Boundaries.Tree.Branch(listOf(fake)) }
    invalid("$") { Boundaries.Tree.codec.toJson(fake) }
    val foreign = Boundaries.Tree.Branch(listOf(leaf))
    check(foreign != fake && Boundaries.tree(foreign) == foreign)
    check(LeanExcept.Error(1) != LeanExcept.Ok(1))
}

fun main() {
    lists()
    integers()
    copies()
    characters()
    subclasses()
    println("no way around the checks")
}
