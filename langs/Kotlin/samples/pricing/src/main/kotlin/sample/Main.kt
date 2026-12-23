package sample

import example.Pricing
import io.github.conao3.leanfran.kotlin.ValidationException
import java.math.BigInteger

fun main() {
    val item = Pricing.LineItem.fromJson("""{"cents":125,"quantity":3}""")
    val other = Pricing.LineItem(cents = BigInteger("100"), quantity = BigInteger.TWO)
    try {
        other.copy(quantity = BigInteger.ZERO)
        error("accepted an empty line")
    } catch (e: ValidationException) {
        println("rejected ${e.path()}")
    }
    println("${Pricing.total(listOf(item, other))} cents")
}
