package app.deep

import io.github.conao3.leanfran.kotlin.LeanBlock

/** The check of a block does not initialize its owner. */
@LeanBlock(
    "report",
    "def sum (shapes : List Shape) : UInt32 := shapes.foldl (fun s x => s + total x .shapes) 0",
    uses = ["app.areas"],
)
internal object Deep {
    init {
        error("the owner was initialized")
    }
}
