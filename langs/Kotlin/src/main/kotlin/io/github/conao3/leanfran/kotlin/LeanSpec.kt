package io.github.conao3.leanfran.kotlin

/**
 * The generated entry point for testing an original Lean definition.
 *
 * @property value qualified name of the Lean definition
 */
@Target(AnnotationTarget.FUNCTION)
@Retention(AnnotationRetention.RUNTIME)
public annotation class LeanSpec(val value: String)
