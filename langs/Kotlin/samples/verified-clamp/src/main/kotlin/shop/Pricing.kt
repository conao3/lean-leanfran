package shop

import io.github.conao3.leanfran.kotlin.Ensure
import io.github.conao3.leanfran.kotlin.LeanBlock
import io.github.conao3.leanfran.kotlin.Model
import io.github.conao3.leanfran.kotlin.Nat
import java.math.BigInteger

@LeanBlock(
    "facts",
    """
    @[noinline] def clamp (x lo hi : Int32) : Int32 :=
      if x < lo then lo else if x > hi then hi else x

    def percent (x : Int32) : Int32 := clamp x 0 100

    def ordered (_ lo hi : Int32) : Bool := lo ≤ hi

    def inside (_ lo hi r : Int32) : Bool := lo ≤ r && r ≤ hi

    @[noinline] def sumTo (n : Nat) : Nat := n * (n + 1) / 2

    def triangles (n : Nat) : Nat := sumTo n + sumTo (n + 1)
    """,
)
private class Blocks

@Model(refines = "clamp")
fun clamp(x: Int, lo: Int, hi: Int): Int {
    if (x < lo) return lo
    return if (x > hi) hi else x
}

@Model(requires = "ordered")
@Ensure("inside", "inside")
fun limit(x: Int, lo: Int, hi: Int): Int = minOf(maxOf(x, lo), hi)

@Model(refines = "sumTo")
fun sumTo(n: @Nat BigInteger): BigInteger = n * (n + 1.toBigInteger()) / 2.toBigInteger()
