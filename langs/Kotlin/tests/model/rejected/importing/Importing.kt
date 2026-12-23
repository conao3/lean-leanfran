package importing

import dep.pick
import io.github.conao3.leanfran.kotlin.Model

// Without the import, the compiler resolves the call to the function of the same package.
// rejected: Unresolved reference 'dep'
@Model(refines = "spec.picked") fun picked(x: Int): Long = pick(1) + x

// rejected: Unresolved reference 'dep'
@Model(refines = "spec.neighbor") fun neighbor(x: Int): Int = x
