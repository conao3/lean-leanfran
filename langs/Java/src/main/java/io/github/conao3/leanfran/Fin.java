package io.github.conao3.leanfran;

import java.lang.annotation.Documented;
import java.lang.annotation.ElementType;
import java.lang.annotation.Retention;
import java.lang.annotation.RetentionPolicy;
import java.lang.annotation.Target;

/** Marks a nonnegative integer strictly below a fixed bound. */
@Documented
@Retention(RetentionPolicy.RUNTIME)
@Target(ElementType.TYPE_USE)
public @interface Fin {
    /** {@return the exclusive upper bound as a decimal numeral} */
    String value();
}
