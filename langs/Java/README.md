# Java

leanfran generates Java 21 source from Lean modules. The generated code calls a dependency-free Java runtime JAR.

## Install

For a published compiler release, use `io.github.conao3:leanfran-java` from [Maven Central](https://central.sonatype.com/artifact/io.github.conao3/leanfran-java) at the same version as `leanfran --version`.

Maven (`pom.xml`):

```xml
<dependency>
  <groupId>io.github.conao3</groupId>
  <artifactId>leanfran-java</artifactId>
  <version>0.25.0</version>
</dependency>
```

Gradle (`build.gradle.kts`):

```kotlin
repositories { mavenCentral() }
dependencies {
    implementation("io.github.conao3:leanfran-java:0.25.0")
}
```

To build from source without Maven, run `make build BACKENDS=Java` at the repository root. With the matching Lean toolchain and JDK 21 on `PATH`, use `make -C langs/Java build` instead. Add the repository’s `.lake/build/bin` directory to `PATH` and `langs/Java/test-out/leanfran-java.jar` to the compile and runtime classpaths. For an unpublished version, you can also install it locally with `nix develop .#java -c mvn -f langs/Java/pom.xml install`.

The [Publish workflow](../../docs/java-development.md#publishing) signs the runtime, sources, Javadoc and POM after the release checks pass.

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

## Boundary values

Generated records, enums and sealed interfaces support `value.toJson()` and `Type.fromJson(json)`. Decoding runs the same range and proof checks as construction. Inspect `ValidationException.path()` for the failing field. Use `LeanBytes.copyOf(bytes)` and `value.toByteArray()` for immutable `ByteArray` values. JSON uses standard padded Base64.

`Type.jsonSchema()` returns a Draft 2020-12 schema string for the same JSON format. `Type.jsonSchema(target)` accepts `"draft-2020-12"`, `"draft-07"` and `"openapi-3.0"`. Schemas include recursive references, integer ranges and supported proof-derived bounds. Use `fromJson` to check all Lean predicates. See the [JSON Schema guide](../../docs/java-guide.md#json-schema).

An `IO α` method returns the mapped value and declares `throws java.io.IOException`. A `BaseIO α` method returns its value without a checked exception. Use pure specifications for `@Model`.

## Next steps

- [Java guide](../../docs/java-guide.md) for public types, validation and generation.
- [Pricing and sum-to samples](samples) for runnable examples.
- [Java development](../../docs/java-development.md) for checks and packaging.
