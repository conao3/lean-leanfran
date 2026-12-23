package overloads

import io.github.conao3.leanfran.kotlin.Model

fun over(x: Long): Long = 2L

// rejected: call of over, which another function with an unresolved type overloads
@Model(refines = "spec.chosen") fun chosen(x: Long): Long = over(x)

// accepted
@Model(refines = "spec.alone") fun alone(x: Long): Long = x
