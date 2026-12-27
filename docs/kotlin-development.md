# Kotlin development

The Kotlin backend generates Kotlin/JVM source from Lean IR. Use `nix develop .#kotlin` for JDK 21 and `nix develop .#kotlin25` for JDK 25. Both have Kotlin 2.5, `ktfmt` and Python with `jsonschema`, and `.#kotlin` also has Maven. The `kotlinc` wrapper of nixpkgs puts its own JDK first on `PATH`, so both shells use `pkgs.kotlin.override { jre = jdk; }` with the JDK of the shell.

## Layout

- `langs/Kotlin/LeanKotlin/Cli.lean` defines the commands and the replacement policy. `Generate.lean` selects roots and writes the file of a module, `EmitKotlin.lean` lowers Lean IR and `Marshal.lean` emits the public API. `Marshal/Inspect.lean` reads the Lean types, and `RuntimeExterns.lean` lists the runtime symbols.
- `langs/Kotlin/LeanKotlin/Embed.lean` connects the project file `leanfran.toml` to the shared compiler. It finds the JARs, runs the host commands and supplies the workspace at `.leanfran/kotlin/workspace`. The generated code goes to `_lean/` beside the source of the Lean block.
- `langs/Kotlin/lean/LeanKotlinLib/Kotlin.lean` defines the operations of a model.
- `langs/Kotlin/src/` has the sources of the JAR, in the three layers below.
- `langs/Kotlin/LeanKotlinTest/` supplies the native oracle. `langs/Kotlin/tests/` has the Kotlin consumers, `langs/Kotlin/samples/` the runnable examples, `langs/Kotlin/mk/` the parts of the Makefile and `maint/Kotlin/` the scripts.

The single JAR `leanfran-kotlin` has three layers, which are compiled apart from each other:

| Layer | Sources | Compiled with | Runs with |
| --- | --- | --- | --- |
| Public API and runtime | `src/main/kotlin/` | `kotlinc` at language version 2.3 and JVM target 21 | `kotlin-stdlib` and `leanfran-java` |
| Host commands | `src/main/java/`, package `cli` | `javac --release 21` | The JDK and the two leanfran JARs. Only `cli.translate.Extract` needs a Kotlin compiler |
| Extractor | `src/extractor/`, a compiler plugin | `kotlinc` at language version 2.5 and JVM target 21 | The Kotlin compiler of the user |

The extractor is a JAR inside the JAR, at `META-INF/leanfran-kotlin/extractor.jar`. Its `META-INF/services` entry would load the plugin in every compiler that has `leanfran-kotlin` on its class path, so it must stay out of the outer JAR. `translate` unpacks the extractor to `.leanfran/kotlin/extractor-<sha256>.jar`, named after the hash of its bytes, passes it to the compiler with `-Xplugin` and keeps it for the next run.

The low-level runtime `io.github.conao3.leanfran.rt` comes from `leanfran-java`. `make -C langs/Kotlin jar` compiles `langs/Java/src/main/java` to `langs/Kotlin/test-out/leanfran-java.jar`, and a change of the Java backend selects the Kotlin checks in CI.

## Conventions

Format handwritten Kotlin with `ktfmt --kotlinlang-style`, through `make -C langs/Kotlin format`. Generated files keep the layout of the emitter.

Write one file with one `public object` for each Lean module, and no top-level function or property. Import every name of another package with an alias that starts with `Lf_`, because Kotlin has no `global::` and a declaration of the user's package would hide a plain name. Emit explicit visibility and types, and only syntax of language version 2.3, so that the file compiles with `explicitApi()` and `-Werror`. Split the IR functions, the constants and the codecs into private objects of 200 declarations, which keeps them below the class file limits of the JVM.

Keep `inline` functions out of the public API, since the compiler would copy their bodies into the classes of the user. Do not use `data class` for a generated type: public classes check their arguments in the constructor, have a `copy` that calls it and have no `componentN`. Close each branch over a sealed interface at the boundary with a `ValidationException`, because Java code can implement the interface.

Preserve Lean's ownership when you change the shared runtime. Call `Lean.ensureFresh` on entry of a function, a constructor and `fromJson`, never in a class initializer. It reads the annotation with `Class.forName(owner, false, loader)`, which does not run `<clinit>` of the owner. `Lean.checkJavaVersion` reads the version of `leanfran-java` by reflection, since the compiler would copy the constant.

`scan` never starts a Kotlin compiler. Only `translate` does, in a child JVM. It adds `--sun-misc-unsafe-memory-access=allow` on JDK 24 or later, where the compiler would otherwise print a warning. The extractor and `Extract` must not refer to `com.intellij`: `kotlin-compiler-embeddable` has these classes in another package, and one extractor has to run in both compilers. Isolate each obligation, so that an unsupported function only affects its callers.

Keep `generatorVersion` in `Generate.lean` and `Lean.GENERATOR_VERSION` in `Lean.kt` equal. Raise the translator version when the translation of an unchanged function changes. Regenerate the extern list with `make -C langs/Kotlin gen-externs` after a change of the runtime symbols.

## Testing

Run these commands from the repository root.

```sh
make build BACKENDS=Kotlin
make check BACKENDS=Kotlin
```

`make check` runs `check` on JDK 21 and `check-secondary`, which leaves out the format and the extern list, on JDK 25. The checks use `kotlinc`, `javac`, `jar` and `java`, without Maven, Gradle and a network. `JOBS` sets how many scripts run at a time. CI sets 3 on its runners with four processors, because each script starts JVMs of its own. `make format BACKENDS=Kotlin` formats the handwritten sources.

Extend these scripts with the part that you change. Build first, then run a script in `nix develop .#kotlin`. `test-model.sh` and `test-launch.sh` need `make -C langs/Kotlin translate`, and `test-publish.sh` needs `make -C langs/Kotlin jar-bundle`.

| Script in `maint/Kotlin/` | Subject |
| --- | --- |
| `test-diff.sh`, `test-depth.sh`, `test-determinism.sh` | Operations against the native oracle, a million tail calls on a stack of 256 KB, equal output of two runs |
| `test-complexity.sh` | Updates of unshared data in place, and the time of `kotlinc` for a module of over 3,000 IR functions |
| `test-boundaries.sh`, `test-bypass.sh` | Public types, JSON, JSON Schema and `IO`, and code that tries to skip a decider |
| `test-consumer.sh` | Generated code without warnings beside declarations named `Int`, `String` or `require`, at language versions 2.3 and 2.5 |
| `test-scan.sh`, `test-embed.sh` | Literals and source positions against the class files of `kotlinc`, stale blocks and the search for the JARs |
| `test-model.sh`, `test-launch.sh` | Models of functions against their evaluation on the JVM, the reasons of rejected functions, the search for a compiler |
| `test-contracts.sh` | The changes that make a proof stale, the messages for rejected functions, and the random tests of types without a translation |
| `csimp.sh` | The Kotlin project of `maint/test-csimp.sh`, which compares the replaced definitions with the original Lean body. `test-csimp.sh` sources it |
| `test-publish.sh` | The contents of the JARs, a consumer of them and `bump-version.sh` |

`test-complexity.sh` fails when `kotlinc` takes more than 180 seconds. `LEANFRAN_COMPILE_LIMIT` sets another limit.

`make -C langs/Kotlin check-deps` runs `jdeps`: the public API may not refer to the host commands, `kotlin-reflect` or a compiler, and the host commands may refer to `java.base` and the two leanfran JARs only. `check-translate-deps` searches the classes of the extractor and of `translate` for `com/intellij` and accepts no match.

Run the commands of the [Kotlin guide](kotlin-guide.md) again when the generated code, the messages or the options change.

## Publishing

`make -C langs/Kotlin jar-bundle` compiles the three layers, without Lean and Lake, and writes the contents of the published JARs to `langs/Kotlin/test-out/`. `langs/Kotlin/pom.xml` packs these directories and compiles nothing, so the published classes are the ones that the checks ran. The Maven build stops when the directories are missing.

| Artifact of `io.github.conao3:leanfran-kotlin` | Contents |
| --- | --- |
| JAR | The three layers and `META-INF/LICENSE`, with the module name `io.github.conao3.leanfran.kotlin` |
| `-sources.jar` | The Kotlin and Java sources, and those of the extractor under `extractor/` |
| `-javadoc.jar` | `langs/Kotlin/src/javadoc/README` and the license. Maven Central requires the artifact, and the KDoc comments are in the sources |
| POM | Dependencies on `kotlin-stdlib` and on `leanfran-java` of the same version |

`maint/Kotlin/bump-version.sh` writes the release version to `pom.xml`, `Lean.kt`, the [README](../langs/Kotlin/README.md) and the [guide](kotlin-guide.md). It expects one Maven and one Gradle dependency in each document, and `test-publish.sh` runs it on a copy of the files.

Build the release bundle without signing or uploading it:

```sh
nix develop .#kotlin -c make -C langs/Kotlin jar-bundle
nix develop .#kotlin -c mvn -B -f langs/Kotlin/pom.xml -P release \
  -Dgpg.skip -DskipTests -DskipUpload=true deploy
```

`deploy` also installs the JAR into `~/.m2/repository`, where `leanfran` finds it in later runs. This command leaves out the installation and checks the files and the checksums of the bundle. Both download the Maven plugins.

```sh
nix develop .#kotlin -c maint/Kotlin/test-publish.sh --maven-dry-run
```

The `kotlin` job of `publish.yml` publishes to Maven Central. It has `needs: [java]`, because the POM depends on `leanfran-java` of the same version, and uses the GitHub environment `maven-central` with the Central token and the signing key of the Java job. Maven resolves that dependency, so the job first waits until Maven Central serves the POM of `leanfran-java`. The `release` profile signs with Bouncy Castle and waits up to 5,400 seconds until Central has published the version. Only the `Publish` workflow should publish the package.
