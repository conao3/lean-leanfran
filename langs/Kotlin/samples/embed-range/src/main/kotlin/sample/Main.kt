package sample

import io.github.conao3.leanfran.kotlin.LeanBlock

@LeanBlock(
    "ranges",
    """
    structure Range where
      first : UInt32
      last : UInt32
      ordered : first ≤ last
    """,
)
@LeanBlock(
    "range_check",
    """
    def inRange (range : Range) (n : UInt32) : Bool := range.first ≤ n && n ≤ range.last

    theorem inRange_first (range : Range) : inRange range range.first = true := by
      simp [inRange, range.ordered]

    theorem inRange_last (range : Range) : inRange range range.last = true := by
      simp [inRange, range.ordered]
    """,
    uses = ["ranges"],
)
private class Blocks

fun main() {
    val range = Ranges.Range(first = 1u, last = 100u)
    for (n in listOf(0u, 1u, 100u, 101u)) {
        println("$n: ${RangeCheck.inRange(range, n)}")
    }
}
