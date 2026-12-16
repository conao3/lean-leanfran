package io.github.conao3.leanfran;

import java.lang.annotation.ElementType;
import java.lang.annotation.Retention;
import java.lang.annotation.RetentionPolicy;
import java.lang.annotation.Target;

/** A Lean module embedded in a public top-level type. */
@Retention(RetentionPolicy.RUNTIME)
@Target(ElementType.TYPE)
public @interface LeanBlock {
    /** {@return the Lean source to compile} */
    String value();
}
