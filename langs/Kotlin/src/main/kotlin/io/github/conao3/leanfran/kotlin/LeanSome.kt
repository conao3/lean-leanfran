package io.github.conao3.leanfran.kotlin

/**
 * A present value of a nested Lean `Option`.
 *
 * `Option (Option Nat)` is `LeanSome<BigInteger?>?`: `null` is `none`, and `LeanSome(null)` is
 * `some none`.
 *
 * @property value the value of the outer `some`
 */
public class LeanSome<out T>(public val value: T) {
    override fun equals(other: Any?): Boolean = other is LeanSome<*> && value == other.value

    override fun hashCode(): Int = 31 + value.hashCode()

    override fun toString(): String = "LeanSome($value)"
}
