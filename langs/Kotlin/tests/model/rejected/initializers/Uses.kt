package initializers

import io.github.conao3.leanfran.kotlin.Model

// rejected: property initializers/LIMIT
@Model(refines = "spec.limited") fun limited(x: Int): Int = x + LIMIT

// accepted
@Model(refines = "spec.copied") fun copied(x: Int): Int = x + COPIED
