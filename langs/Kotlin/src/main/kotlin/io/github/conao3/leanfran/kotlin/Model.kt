package io.github.conao3.leanfran.kotlin

/**
 * A function that leanfran translates to Lean and verifies.
 *
 * @property refines Lean definition that the function refines, or an empty string
 * @property requires Lean precondition on the arguments, or an empty string for no restriction
 */
@Target(AnnotationTarget.FUNCTION)
@Retention(AnnotationRetention.RUNTIME)
public annotation class Model(val refines: String = "", val requires: String = "")
