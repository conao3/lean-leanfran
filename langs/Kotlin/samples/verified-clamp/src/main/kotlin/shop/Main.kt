package shop

import java.math.BigInteger

fun main() {
    println("percent: ${Facts.percent(250)} ${Facts.percent(-3)}")
    println("triangles: ${Facts.triangles(BigInteger.valueOf(4))}")
    check(LeanfranModelTests.run()) { "a model test failed" }
    println("verified clamp passed")
}
