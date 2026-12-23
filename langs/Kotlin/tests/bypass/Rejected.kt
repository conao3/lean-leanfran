import boundary.Boundaries
import io.github.conao3.leanfran.kotlin.LeanChar
import java.math.BigInteger

// The compiler rejects every line with a comment, and no other one.
fun destructure(x: Boundaries.Small): BigInteger {
    val (value) = x // component1
    return value
}

fun destructure(x: Boundaries.Tree.Branch): Any {
    val (children) = x // component1
    return children
}

fun construct(): Any = LeanChar(0xd800) // private

fun assign(x: Boundaries.Small) {
    x.value = BigInteger.TEN // val
}

class Derived : Boundaries.Tree { // sealed
    override fun toJson(): String = "{}"
}

class Smaller : Boundaries.Small(BigInteger.ONE) // final
