package io.github.conao3.leanfran.kotlin

import java.io.IOException

/** An `IO.Error` that a Lean function threw, with the text of `IO.Error.toString`. */
public class LeanIOException(message: String) : IOException(message)
