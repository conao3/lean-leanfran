import boundary.Boundaries
import io.github.conao3.leanfran.kotlin.LeanBytes
import io.github.conao3.leanfran.kotlin.LeanChar
import io.github.conao3.leanfran.kotlin.LeanExcept
import io.github.conao3.leanfran.kotlin.LeanSome
import java.math.BigInteger

/** Calls the generated code from a module that also has the declarations of `Shadow.kt`. */
public fun main() {
    val bytes = LeanBytes.copyOf(byteArrayOf(0, -1))
    val packet =
        Boundaries.Packet(
            data = bytes,
            tree = Boundaries.Tree.Branch(listOf(Boundaries.Tree.Leaf(bytes))),
            color = Boundaries.Color.Green,
            nested = listOf(null, LeanSome(null), LeanSome(bytes)),
            unit = null,
            pair = bytes to LeanExcept.Error(bytes),
            small = Boundaries.Small(BigInteger.ONE),
        )
    check(Boundaries.packet(packet) == listOf(packet))
    check(Boundaries.Packet.fromJson(packet.toJson()) == packet)
    // The `when` is exhaustive without an else branch.
    val size =
        when (val tree = packet.tree) {
            is Boundaries.Tree.Leaf -> tree.data.size()
            is Boundaries.Tree.Branch -> tree.children.size
        }
    val color =
        when (packet.color) {
            Boundaries.Color.Red -> "red"
            Boundaries.Color.Green -> "green"
        }
    val character = LeanChar.fromStringSingle("猫")
    check(Boundaries.pairs(listOf(character to LeanExcept.Ok(1.5))).single().first == character)
    println("$size $color ${Boundaries.text("é猫🌱")} ${packet.copy(unit = Unit).unit}")
}
