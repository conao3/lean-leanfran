package io.github.conao3.leanfran;

import java.lang.annotation.Documented;
import java.lang.annotation.ElementType;
import java.lang.annotation.Retention;
import java.lang.annotation.RetentionPolicy;
import java.lang.annotation.Target;

/** A public static method with a Lean specification and ordered postconditions. */
@Documented
@Retention(RetentionPolicy.RUNTIME)
@Target(ElementType.METHOD)
public @interface Model {
    /** {@return the Lean definition to refine, or an empty string for no refinement} */
    String refines() default "";

    /** {@return the Lean precondition on the arguments, or an empty string for no restriction} */
    String requires() default "";

    /** {@return the postconditions in declaration order} */
    Ensure[] ensures() default {};
}
