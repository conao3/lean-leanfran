package overloads

import io.github.conao3.leanfran.kotlin.Model

fun over(x: Missing, y: Int): Long = 1L

// An error outside a body rejects each function of the file.
// rejected: Unresolved reference 'Missing'
@Model(refines = "spec.beside") fun beside(x: Int): Int = x
