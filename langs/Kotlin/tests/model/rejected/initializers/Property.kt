package initializers

import io.github.conao3.leanfran.kotlin.Model

private val table = listOf(1, 2).map { it / 0 }

val LIMIT = 5

const val COPIED = 6

// rejected: the initialization of its file may have effects at line 5
@Model(refines = "spec.lookup") fun lookup(x: Int): Int = x

object Eager {
    init {
        error("eager")
    }

    // rejected: the initialization of its object may have effects at line 15
    @Model(refines = "spec.eager") fun eager(x: Int): Int = x
}

object Lazy {
    // accepted
    @Model(refines = "spec.lazy") fun lazy(x: Int): Int = x
}

object Derived : Comparable<Int> {
    override fun compareTo(other: Int): Int = 0

    // rejected: its object has a supertype
    @Model(refines = "spec.derived") fun derived(x: Int): Int = x
}
