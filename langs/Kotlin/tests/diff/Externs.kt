import leantest.externs.Externs

/** Prints the lines of `kotlin-oracle externs`. */
public fun main() {
    for (case in 0u until Externs.count()) {
        val text =
            ByteArray(Externs.size(case).toInt()) { Externs.byte(case, it.toUInt()).toByte() }
        System.out.write(text)
        println()
    }
}
