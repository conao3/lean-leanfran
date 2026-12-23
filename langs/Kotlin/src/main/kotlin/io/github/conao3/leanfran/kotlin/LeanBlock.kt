package io.github.conao3.leanfran.kotlin

/**
 * A Lean module embedded in a top-level class, object or interface.
 *
 * `leanfran --lang kotlin sync` generates the object `<Name>` in the package of the annotated type.
 *
 * @property name name of the block, unique in its package: a lowercase letter, then lowercase
 *   letters, digits and underscores
 * @property source Lean source as one string literal; the common indentation of a raw string is
 *   removed
 * @property uses blocks that this block imports: `<name>` in the same package, or
 *   `<package>.<name>`
 */
@Repeatable
@Target(AnnotationTarget.CLASS)
@Retention(AnnotationRetention.RUNTIME)
public annotation class LeanBlock(
    val name: String,
    val source: String,
    val uses: Array<String> = [],
)
