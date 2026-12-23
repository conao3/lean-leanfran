package io.github.conao3.leanfran.kotlin

import io.github.conao3.leanfran.Lean as JavaLean

/**
 * A Lean `Char`: one Unicode scalar value, unlike the UTF-16 unit of [kotlin.Char].
 *
 * @property code the code point
 */
@JvmInline
public value class LeanChar private constructor(public val code: Int) {
    /** The character as a string of one or two UTF-16 units. */
    override fun toString(): String = Character.toString(code)

    public companion object {
        /**
         * Returns the character with the code point [code].
         *
         * @throws ValidationException if [code] is a surrogate or outside of Unicode
         */
        public fun of(code: Int): LeanChar = LeanChar(JavaLean.scalar(code, "$"))

        /**
         * Returns the only character of [text].
         *
         * @throws ValidationException if [text] does not have exactly one Unicode scalar value
         */
        public fun fromStringSingle(text: String): LeanChar {
            if (text.isEmpty() || text.codePointCount(0, text.length) != 1) {
                throw ValidationException("$", "must have exactly one character")
            }
            return of(text.codePointAt(0))
        }
    }
}
