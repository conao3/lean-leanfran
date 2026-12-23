import demo.smoke.Smoke
import io.github.conao3.leanfran.kotlin.Lean

private val values: List<UInt> =
    listOf(
        0u,
        1u,
        2u,
        10u,
        11u,
        0x7fffffffu,
        0x80000000u,
        0x9e3779b9u,
        0xfffffffeu,
        0xffffffffu,
    )

/** Prints the lines of `LeanKotlinTest/SmokeOracle.lean`. */
public fun main() {
    Lean.checkJavaVersion()
    println("limit ${Smoke.limit()}")
    for (a in values) {
        println("mix $a ${Smoke.mix(a)}")
        for (b in values) {
            println("$a $b ${Smoke.add(a, b)} ${Smoke.larger(a, b)} ${Smoke.clamp(a, f0 = b)}")
        }
    }
}
