import contract.Api
import io.github.conao3.leanfran.kotlin.LeanBytes
import io.github.conao3.leanfran.kotlin.LeanSome
import io.github.conao3.leanfran.kotlin.ValidationException
import java.math.BigInteger

private const val THREE_SCALARS = "é猫🌱"

private fun n(value: Long): BigInteger = BigInteger.valueOf(value)

private fun equal(expected: Any?, actual: Any?) {
    check(expected == actual) { "expected $expected, found $actual" }
}

private fun invalid(path: String, action: () -> Any?) {
    val result =
        try {
            action()
        } catch (e: ValidationException) {
            check(e.path() == path) { "expected $path, found ${e.path()}: ${e.message}" }
            check(!e.message.isNullOrBlank()) { "no message at $path" }
            return
        }
    error("expected an error at $path, found $result")
}

/** A subclass whose sign differs from its value. */
private class MisleadingInteger(value: String) : BigInteger(value) {
    override fun toByte(): Byte = toInt().toByte()

    override fun toShort(): Short = toInt().toShort()

    override fun signum(): Int = -super.signum()
}

fun main() {
    val huge = BigInteger.TEN.pow(400)
    val row = Api.Row("🍎\u0000", true, huge, -huge)
    equal(row, Api.record(row))
    equal(row, Api.Row.fromJson(row.toJson()))
    val plain = Api.Row("", false, MisleadingInteger("42"), MisleadingInteger("-7"))
    equal(BigInteger::class.java, plain.count.javaClass)
    equal(n(42) to n(-7), plain.count to plain.delta)
    invalid("$.count") { Api.Row("", false, MisleadingInteger("-1"), n(0)) }

    val choice: Api.Choice = Api.Choice.Row(row)
    equal(choice, Api.variant(choice))
    equal(choice, Api.Choice.fromJson(choice.toJson()))
    equal(Api.Choice.Empty(), Api.variant(Api.Choice.Empty()))
    equal("{\"ctor\":\"Empty\",\"fields\":{}}", Api.Choice.Empty().toJson())
    equal("{\"ctor\":\"Row\",\"fields\":{\"value\":${row.toJson()}}}", choice.toJson())

    val inner: MutableList<UByte?> = mutableListOf(null, 255u)
    val outer: MutableList<List<UByte?>> = mutableListOf(inner, emptyList())
    val containers = Api.containers(outer)
    inner.clear()
    outer.clear()
    equal(listOf(listOf(null, 255.toUByte()), emptyList()), containers)

    equal(255, Api.finite(255))
    invalid("$.x") { Api.finite(256) }
    invalid("$.x") { Api.finite(-1) }
    equal(
        255.toUByte() to (Byte.MIN_VALUE to (ULong.MAX_VALUE to Long.MIN_VALUE)),
        Api.widths(255u, Byte.MIN_VALUE, ULong.MAX_VALUE, Long.MIN_VALUE),
    )
    equal(LeanSome(n(3)), Api.aliasResult(n(3)))
    equal(Unit, Api.optionalUnit(Unit))
    equal(null, Api.optionalUnit(null))
    val nested: List<Pair<LeanSome<BigInteger?>?, String>> =
        listOf(
            null to "{}",
            LeanSome<BigInteger?>(null) to "{\"value\":{}}",
            LeanSome<BigInteger?>(n(0)) to "{\"value\":{\"value\":0}}",
        )
    for ((value, json) in nested) {
        val patch = Api.Patch(value)
        equal(value, Api.nested(value))
        equal(patch, Api.patchValue(patch))
        equal("{\"value\":$json}", patch.toJson())
        equal(patch, Api.Patch.fromJson(patch.toJson()))
    }
    invalid("$.value") { Api.Patch.fromJson("{}") }
    invalid("$.value") { Api.Patch.fromJson("{\"value\":null}") }

    equal(n(4), Api.refined(n(4)))
    invalid("$.x") { Api.refined(n(5)) }
    val ticket = Api.Ticket(count = n(2), label = THREE_SCALARS)
    equal(ticket, Api.checked(ticket))
    equal(ticket, Api.Ticket.fromJson(ticket.toJson()))
    equal(n(7), ticket.copy(count = n(7)).count)
    invalid("$.positive") { Api.Ticket(n(0), "") }
    invalid("$.limited") { Api.Ticket(n(8), "") }
    invalid("$.allowed") { ticket.copy(count = n(4)) }
    invalid("$.short") { Api.Ticket(n(2), THREE_SCALARS + "𐐷") }
    invalid("$.label") { Api.Ticket(n(2), "a\udc00") }
    invalid("$.allowed") { Api.Ticket.fromJson("{\"count\":4,\"label\":\"ok\"}") }
    invalid("$.count") { Api.Ticket.fromJson("{\"count\":1,\"co\\u0075nt\":2,\"label\":\"\"}") }
    invalid("$.label") { Api.Ticket.fromJson("{\"count\":1,\"label\":\"\\ud800\"}") }
    invalid("$.count") { Api.Ticket.fromJson("{\"count\":1e0,\"label\":\"\"}") }
    invalid("$.extra") { Api.Ticket.fromJson("{\"count\":1,\"label\":\"\",\"extra\":0}") }
    invalid("$.label") { Api.Ticket.fromJson("{\"count\":1}") }

    val bytes = LeanBytes.copyOf(byteArrayOf(0, -1))
    equal(bytes, Api.binary(bytes))
    equal(huge, Api.basic(huge))
    println(Api.Ticket.jsonSchema())
}
