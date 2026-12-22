package io.github.conao3.leanfran.kotlin

import io.github.conao3.leanfran.Lean as JavaLean

/** Immutable bytes of a Lean `ByteArray`. */
public typealias LeanBytes = io.github.conao3.leanfran.LeanBytes

/** A value that Lean would reject, with the path to it. */
public typealias ValidationException = io.github.conao3.leanfran.ValidationException

/** Versions and checks shared by the generated Lean APIs. */
public object Lean {
    /** Release shared with the leanfran compiler. */
    public const val VERSION: String = "0.27.1"

    /** Kotlin generator compatibility version. */
    public const val GENERATOR_VERSION: String = "1"

    /** Lean toolchain version supported by this runtime. */
    public const val LEAN_VERSION: String = "4.35.0"

    /**
     * Checks that the `leanfran-java` on the class path has the release of this library.
     *
     * @throws IllegalStateException if the releases differ
     */
    public fun checkJavaVersion() {
        // A direct reference to the constant would be inlined when this file is compiled.
        val loaded = JavaLean::class.java.getDeclaredField("VERSION").get(null)
        if (loaded != VERSION) {
            throw IllegalStateException(
                "leanfran: leanfran-kotlin $VERSION requires leanfran-java $VERSION, found $loaded"
            )
        }
    }
}
