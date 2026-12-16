# Java

leanfran generates Java 21 source from Lean modules. The generated code calls a dependency-free Java runtime JAR.

## Install

From the repository root, run `make build BACKENDS=Java` to build the compiler and JAR. With the matching Lean toolchain and JDK 21 already on `PATH`, use `make -C langs/Java build` instead. The compiler is `.lake/build/bin/leanfran` and the JAR is `langs/Java/test-out/leanfran-java.jar`. Put the JAR on both the compile and runtime classpaths.

For Maven projects, run `mvn -f langs/Java/pom.xml install` from the repository root to install `io.github.conao3:leanfran-java` in your local Maven repository. Set the dependency version to the project version from that POM. No Maven Central release is available.

## First Lean block

Set `LEANFRAN_JAVA_CLASSPATH` to the absolute JAR path. Add `[embed.java]` to the project file `leanfran.toml` and save a Lean block in `src/app/Facts.java`:

```java
package app;

import io.github.conao3.leanfran.LeanBlock;

@LeanBlock("""
    def twice (n : UInt32) : UInt32 := n + n
    theorem twice_two : twice 2 = 4 := by decide
    """)
public final class Facts {}
```

Run `leanfran --lang java sync` to build the workspace `.leanfran/java/workspace`. Compile the owner and generated code under `src/app/facts/` and call `app.facts.Facts.twice(3)`. Run `leanfran --lang java check --require proved` to verify the Lean theorems and `leanfran --lang java status` to check freshness. See the [runnable example](samples/embed-range).

Use `@Model(refines = "facts.clamp")` on a public static method to generate a Lean model and a refinement obligation. Test against the original Lean body with `java -cp "$LEANFRAN_JAVA_CLASSPATH" io.github.conao3.leanfran.cli.ModelTester`. An unconditional proof can replace the spec in generated code. The [verified-clamp sample](samples/verified-clamp) includes a proof and the generated Java bridge.

## Next steps

- [Java guide](../../docs/java-guide.md) for public types, validation and generation.
- [Pricing and sum-to samples](samples) for runnable examples.
- [Java development](../../docs/java-development.md) for checks and packaging.
