# Kotlin

Compile a Lean block into Kotlin and call it from a Kotlin/JVM project. Lean and Lake run at build time.

## Install

Use JDK 21 or later, Kotlin 2.5, the Lean toolchain with Lake and the [leanfran compiler](https://github.com/conao3/lean-leanfran#get-started). Add `io.github.conao3:leanfran-kotlin` from Maven Central at the version that `leanfran --version` prints.

Gradle (`build.gradle.kts`):

```kotlin
repositories { mavenCentral() }
dependencies {
    implementation("io.github.conao3:leanfran-kotlin:0.28.1")
}
```

Maven (`pom.xml`):

```xml
<dependency>
  <groupId>io.github.conao3</groupId>
  <artifactId>leanfran-kotlin</artifactId>
  <version>0.28.1</version>
</dependency>
```

The JAR has the runtime of the generated code and the scanner of Lean blocks. It depends on `kotlin-stdlib` and on `leanfran-java` of the same version.

`leanfran` reads the two leanfran JARs from `~/.m2/repository`. Gradle keeps its downloads elsewhere, so set `LEANFRAN_KOTLIN_CLASSPATH` to the paths of the `leanfran-kotlin` and `leanfran-java` JARs, separated by `:`.

To build the JARs from source, run this command in the root of the checkout that built the compiler. It writes `leanfran-kotlin.jar` and `leanfran-java.jar` to `langs/Kotlin/test-out/`.

```sh
nix develop .#kotlin -c make -C langs/Kotlin jar-bundle
```

## First Lean block

Save the project file `leanfran.toml` in the root of the project.

```toml
[embed.kotlin]
```

Save `src/main/kotlin/app/Main.kt`.

```kotlin
package app

import io.github.conao3.leanfran.kotlin.LeanBlock

@LeanBlock(
    "range_check",
    """
    def inRange (n : UInt32) : Bool := n >= 10 && n <= 20
    theorem includesLower : inRange 10 = true := by decide
    """,
)
private class Blocks

fun main() {
    println(RangeCheck.inRange(10u))
}
```

Generate the object `RangeCheck` and check the theorem.

```sh
leanfran --lang kotlin sync
leanfran --lang kotlin check --require proved
```

Then build and run the program with Gradle or Maven, or with the Kotlin command line tools. It prints `true`.

```sh
kotlinc -jvm-target 21 -cp "$LEANFRAN_KOTLIN_CLASSPATH" -d classes src/main/kotlin
kotlinr -cp "classes:$LEANFRAN_KOTLIN_CLASSPATH" app.MainKt
```

## Next steps

`sync` builds a Lake workspace in `.leanfran/kotlin/workspace` and writes the generated code to `_lean/RangeCheck.kt` beside the source file. Edit the Lean block and rerun `sync` to change the function. A program built with an edited Lean block and stale generated code throws `StaleException`.

Follow the [Kotlin guide](https://github.com/conao3/lean-leanfran/blob/master/docs/kotlin-guide.md#verifying-functions) to translate a Kotlin function into a Lean model and prove its refinement obligation. See the guide for the [types](https://github.com/conao3/lean-leanfran/blob/master/docs/kotlin-guide.md#types) and the [limits](https://github.com/conao3/lean-leanfran/blob/master/docs/kotlin-guide.md#limits), the [samples](https://github.com/conao3/lean-leanfran/tree/master/langs/Kotlin/samples) for complete projects, and the [root README](https://github.com/conao3/lean-leanfran/blob/master/README.md) for the other languages.
