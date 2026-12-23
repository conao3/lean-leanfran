package importing

import io.github.conao3.leanfran.kotlin.Model

const val BASE = 100

fun pick(x: Long): Long = x

// accepted
@Model(refines = "spec.direct") fun direct(x: Long): Long = pick(x)

// rejected: calls importing.neighbor, which is not translated: line 3: Unresolved reference 'dep'
@Model(refines = "spec.caller") fun caller(x: Int): Int = neighbor(x)

// rejected: property importing/LIMIT
@Model(refines = "spec.constant") fun constant(x: Int): Int = x + LIMIT
