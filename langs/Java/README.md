# Java

[leanfran](https://github.com/conao3/lean-leanfran/blob/master/README.md) for Java: embed Lean 4 blocks with `@LeanBlock`, generate Java 21 source and validated boundary types backed by a dependency-free runtime JAR, and verify Java methods against Lean specifications with `@Model`.

## Install

Install the prebuilt `leanfran` compiler (Linux and macOS):

```sh
curl -fsSL https://github.com/conao3/lean-leanfran/releases/latest/download/install.sh | sh
```

Or install with Nix (`nix profile install 'github:conao3/lean-leanfran/v<version>#leanfran'`). JDK 21 or later and Lean 4.35.0 (`lean` and `lake`) on `PATH` are required for generation. Add `io.github.conao3:leanfran-java` from [Maven Central](https://central.sonatype.com/artifact/io.github.conao3/leanfran-java) at the same version as `leanfran --version`.

Maven (`pom.xml`):

```xml
<dependency>
  <groupId>io.github.conao3</groupId>
  <artifactId>leanfran-java</artifactId>
  <version>0.28.1</version>
</dependency>
```

Gradle (`build.gradle.kts`):

```kotlin
repositories { mavenCentral() }
dependencies {
    implementation("io.github.conao3:leanfran-java:0.28.1")
}
```

To build from source without Maven, run `make build BACKENDS=Java` at the repository root (or `make -C langs/Java build` with the matching Lean toolchain and JDK 21 on `PATH`). Add `.lake/build/bin` to `PATH` and `langs/Java/test-out/leanfran-java.jar` to the compile and runtime classpaths, or install into your local Maven repository with `nix develop .#java -c mvn -f langs/Java/pom.xml install`. See [Java publishing](https://github.com/conao3/lean-leanfran/blob/master/docs/java-development.md#publishing) for release signing details.

## First Lean block

Set `LEANFRAN_JAVA_CLASSPATH` to the absolute JAR path if it is outside `~/.m2/repository`. Add `[embed.java]` to the project file `leanfran.toml` and save a Lean block in `src/app/Facts.java`:

```java
package app;

import io.github.conao3.leanfran.LeanBlock;

@LeanBlock("""
    def twice (n : UInt32) : UInt32 := n + n
    theorem twice_two : twice 2 = 4 := by decide
    """)
public final class Facts {}
```

Run `leanfran --lang java sync` to build the workspace `.leanfran/java/workspace`. Compile the owner and generated code under `src/app/facts/` and call `app.facts.Facts.twice(3)`. Run `leanfran --lang java check --require proved` to verify the Lean theorems and `leanfran --lang java status` to check freshness without Lean. See the [embed-range sample](https://github.com/conao3/lean-leanfran/tree/master/langs/Java/samples/embed-range).

Generated records, enums and sealed interfaces expose `value.toJson()`, `Type.fromJson(json)` (throwing `ValidationException` with `path()` on range or proof failures), and `Type.jsonSchema()` / `Type.jsonSchema(target)` for Draft 2020-12, Draft 7 and OpenAPI 3.0; `LeanBytes` wraps immutable `ByteArray` values, `IO` methods declare `throws java.io.IOException`, and `BaseIO` methods return directly. Use `@Model(refines = "facts.clamp")` on a pure public static method to translate it into a Lean model, test it with `java -cp "$LEANFRAN_JAVA_CLASSPATH" io.github.conao3.leanfran.cli.ModelTester`, and replace the spec once proved, as shown in [verified-clamp](https://github.com/conao3/lean-leanfran/tree/master/langs/Java/samples/verified-clamp).

## Next steps

- [Full Java guide](https://github.com/conao3/lean-leanfran/blob/master/docs/java-guide.md): Lean blocks, public types, [JSON Schema](https://github.com/conao3/lean-leanfran/blob/master/docs/java-guide.md#types), host-method verification, commands, configuration and limits.
- [Samples](https://github.com/conao3/lean-leanfran/tree/master/langs/Java/samples), including `pricing`, `sum-to`, `embed-range` and `verified-clamp`.
- [Development](https://github.com/conao3/lean-leanfran/blob/master/CONTRIBUTING.md) and [Java implementation notes](https://github.com/conao3/lean-leanfran/blob/master/docs/java-development.md).
