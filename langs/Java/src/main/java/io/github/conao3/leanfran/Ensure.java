package io.github.conao3.leanfran;

import java.lang.annotation.Documented;
import java.lang.annotation.Retention;
import java.lang.annotation.RetentionPolicy;
import java.lang.annotation.Target;

/** One named postcondition of a model. */
@Documented
@Retention(RetentionPolicy.RUNTIME)
@Target({})
public @interface Ensure {
    String name();
    String value();
}
