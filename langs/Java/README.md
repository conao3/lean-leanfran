# Java

leanfran generates Java 21 source from Lean modules. The generated code calls a dependency-free Java runtime JAR.

## Install

From the repository root, run `make build BACKENDS=Java` to build the compiler and JAR. With the matching Lean toolchain and JDK 21 already on `PATH`, use `make -C langs/Java build` instead. The compiler is `.lake/build/bin/leanfran` and the JAR is `langs/Java/test-out/leanfran-java.jar`. Put the JAR on both the compile and runtime classpaths.

For Maven projects, run `mvn -f langs/Java/pom.xml install` from the repository root to install `io.github.conao3:leanfran-java` in your local Maven repository. Set the dependency version to the project version from that POM. No Maven Central release is available.

## First Lean block

Java does not embed a Lean block. Instead, put the definitions in a Lake project's `.lean` file and add a Java `[[generate]]` table to the project file `leanfran.toml`. Run `leanfran generate`, then compile all sources in the generated Java package against the runtime JAR. The [quick start](../../docs/java-guide.md#quick-start) walks through a complete example.

There is no `.leanfran/java/workspace` or Java-to-Lean model or obligation workflow.

## Next steps

- [Java guide](../../docs/java-guide.md) for public types, validation and generation.
- [Pricing and sum-to samples](samples) for runnable examples.
- [Java development](../../docs/java-development.md) for checks and packaging.
