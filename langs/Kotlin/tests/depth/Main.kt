import leantest.depth.Depth

/** Prints one result, as `kotlin-oracle <mode> <n>` does. */
public fun main(args: Array<String>) {
    val n = args[1].toUInt()
    val result =
        when (args[0]) {
            "self" -> Depth.self(n)
            "mutualCount" -> Depth.mutualCount(n)
            "cps" -> Depth.cps(n)
            "chain" -> Depth.chain(n)
            "excessive" -> Depth.excessive(n)
            "loop" -> Depth.loop(n)
            "release" -> Depth.release(n)
            else -> throw IllegalArgumentException(args[0])
        }
    println(result)
}
