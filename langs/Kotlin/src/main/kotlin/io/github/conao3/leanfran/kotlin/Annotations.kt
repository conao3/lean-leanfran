package io.github.conao3.leanfran.kotlin

/** Marks an integer that generated code requires to be nonnegative. */
@Target(AnnotationTarget.TYPE) @Retention(AnnotationRetention.RUNTIME) public annotation class Nat

/**
 * Marks a nonnegative integer with an exclusive upper bound.
 *
 * @property value the bound in decimal
 */
@Target(AnnotationTarget.TYPE)
@Retention(AnnotationRetention.RUNTIME)
public annotation class Fin(val value: String)

/** Marks a Lean `USize`, which has 64 bits in generated code. */
@Target(AnnotationTarget.TYPE) @Retention(AnnotationRetention.RUNTIME) public annotation class USize

/** Marks a Lean `ISize`, which has 64 bits in generated code. */
@Target(AnnotationTarget.TYPE) @Retention(AnnotationRetention.RUNTIME) public annotation class ISize
