package io.github.conao3.leanfran.kotlin

/**
 * One named postcondition of a verified function.
 *
 * @property label name of the obligation, unique for the function
 * @property pred Lean predicate on the arguments and the result
 */
@Repeatable
@Target(AnnotationTarget.FUNCTION)
@Retention(AnnotationRetention.RUNTIME)
public annotation class Ensure(val label: String, val pred: String)
