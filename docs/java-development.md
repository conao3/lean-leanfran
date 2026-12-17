# Java development

The Java backend generates Java 21 from Lean IR. Use `nix develop .#java` for JDK 21 and `nix develop .#java25` for JDK 25.

## Layout

- `langs/Java/LeanJava/Cli.lean` defines the Java command table. `EmitJava.lean` lowers IR; `Marshal.lean` and `Generate.lean` shape the public API; `RuntimeExterns.lean` lists runtime symbols. The backend uses the shared IR, marshaling, module and check code under `Leanfran/`.
- `langs/Java/src/main/java/io/github/conao3/leanfran/` contains API types and annotations; its `rt/` subpackage implements the runtime. Only `cli/` uses the compiler API. `Main` validates protocol versions and UTF-8 JSON. `Scanner` calls `JavacTask.parse()` without resolving classes, then `LiteralMap` maps UTF-8 offsets to one-based Java code-point columns.
- `langs/Java/LeanJavaTest/` and `maint/Java/` contain the Lean oracle and JVM checks. The public contract fixture is `tests/generate/Contract.lean` with its Java client in `tests/generate/java/`. `langs/Java/samples/` contains runnable examples.

## Conventions

Keep generated code ASCII, use `Leanfran.Header.text`, and avoid case-folded filename collisions. Preserve Lean's extern argument order and ownership. Keep static initialization separate from the IR method classes, mark constant objects persistent, and use the shared IR analysis to recognize tail calls. Runtime reference counts guide buffer reuse; the JVM reclaims objects. Validate and normalize public values deeply and run compiled invariant deciders even when a bound is available.

`LeanBytes` copies on both sides of the runtime boundary. `rt.Json` parses the compiler protocol and generated values. `JsonInput` preserves numeric syntax and paths, and generated readers call record constructors for validation. Test all container forms, invalid input and cross-package references in `BoundaryCheck` and the shared contract.

`Marshal/Inspect.lean` attaches bounds from `Leanfran.Marshal.Bounds` to value fields and anonymous refinements. `Marshal.lean` emits `jsonSchema()`, `jsonSchema(String)` and a `_schema` helper for each generated type. The helper passes one `rt.JsonSchema` context across package boundaries. It keys recursive definitions by Java binary name and applies the tightest bounds for each target. Keep generator version 3 aligned with the runtime.

`maint/Java/test-boundaries.sh` runs `SchemaCheck` and validates serialized values and counterexamples with Python's `jsonschema` in both Java Nix shells. The test translates OpenAPI 3.0 nullable and exclusive bounds to Draft 7 for validation. The Java runtime uses only `java.base`. The shared contract checks proof bounds, and `tests/generate/java/Shared.java` compares schemas across generated packages.

The world argument is erased. `BaseIO` uses the direct value of `ST.Out`. `EST.Out` stores the payload in field zero with tag zero for success and tag one for failure. Include `IO.Error.toString` in the IR roots for fallible actions and honor its borrow flag. Release the message and result in `finally` blocks. `RtIO` closes file channels when the last Lean reference is released. Effectful methods are ineligible for `@LeanSpec` and `csimp` replacement.

The project file `leanfran.toml` supports both `[[generate]]` and `[embed.java]`. `LeanJava/Embed.lean` launches the local JAR and supplies the Lake workspace under `.leanfran/java/workspace`. The scanner sends a Lean block's owner and content-only hash through the batch job. Emit `Lean.ensureFresh` at method entry, never in a class initializer. Keep `Lean.GENERATOR_VERSION` and `Lean.LEAN_VERSION` aligned with the emitter and Lean toolchain. `Contracts` records model IDs, locations, labels, source hashes and transitive static helper inputs. `Translation` calls `JavacTask.analyze()` with `-proc:none` after first-stage block generation. `MethodModel` lowers attributed trees to definitions and obligations in `LeanJavaModel.Project`, imported by `LeanJavaModels`. Each part names all callers that need it. `lean/LeanJavaLib/Java.lean` models checked operations, UTF-16 indexing, shift masks, and exception-returning loops. Blocks importing the models are built separately.

`LeanJava.Cli.policy` and the shared checker gate replacement on the proof, signature and dependency checks. `EmitJava` keeps the original IR and caller copies; `Marshal` generates typed `java:` bridges with the original IR ownership convention, range fallback, and `@LeanSpec` entry points for tests. Only the model tester executes the project methods. Keep compiler APIs in `cli`, not in the Java runtime.

## Testing

From the repository root:

```sh
nix develop .#java -c lake build leanfran LeanfranTest
nix develop .#java -c lake -d langs/Java build LeanJava LeanJava.Cli LeanJavaTest
make check BACKENDS=Java
```

The root Makefile runs the primary check on JDK 21 and `check-secondary` on JDK 25. Compilation targets Java 21 on both, using `javac --release 21 -encoding UTF-8 -Xlint:all -Werror`. The check does not use Maven or Gradle. The tests compare JVM results to a native Lean oracle, exercise buffer scaling, deep tail recursion and concurrent calls, compare regenerated output, and run the shared public contract and samples. Run `make -C langs/Java gen-externs` in the Java shell after adding or removing a runtime extern. `check-cli` exercises host errors, source positions and runtime module dependencies with `jdeps`. `check-verify` compares translated operation results against the JDK with `maint/Java/test-model.sh`, exercises model imports and helper freshness, runs the shared isolation, csimp, property-parity, theorem and freshness suites, then regenerates the embed-range and verified-clamp samples. `ModelTester` uses seeded boundary and random inputs, evaluates the unreplaced specs and shrinks each counterexample without changing its obligation or reason. For manual checks set `LEANFRAN_JAVA_CLASSPATH` to the absolute JAR path and run `maint/test-cli.sh .lake/build/bin/leanfran` for compiler CLI expectations.

## Publishing

`make build BACKENDS=Java` builds `langs/Java/test-out/leanfran-java.jar`. The JAR contains the root license under `META-INF/LICENSE` and declares `Automatic-Module-Name: io.github.conao3.leanfran`. To install it into a local Maven repository, run `mvn -f langs/Java/pom.xml install` with JDK 21 or later. The artifact is `io.github.conao3:leanfran-java`; `io.github.conao3:leanfran` belongs to the separate Clojure runtime on Clojars.

Use the [Maven or Gradle dependency](java-guide.md#install) that matches the compiler release. `Release` updates the POM, `Lean.VERSION` and the dependency examples in the Java README and guide through `maint/set-version.sh` and `maint/apply-version.sh`, then checks Java on the tag.

To inspect a release bundle locally without signing or uploading, run from the repository root:

```sh
nix develop .#java -c mvn -B -f langs/Java/pom.xml -P release \
  -Dgpg.skip -DskipTests -DskipUpload=true deploy
nix develop .#java -c jar tf langs/Java/target/central-publishing/central-bundle.zip
```

Keep `-DskipUpload=true` for local checks. The bundle contains the runtime, sources, public Javadoc and POM, each with MD5, SHA-1, SHA-256 and SHA-512 checksums. The Javadoc excludes `rt` and `cli`. Maven is only needed for packaging and local repository installation, not for `make check`.

After the release checks pass, the `java` job in [Publish](../.github/workflows/publish.yml) checks that the tag matches the POM and `Lean.VERSION`. It skips a version whose POM is already on Maven Central. Only a 404 allows publishing; other lookup failures stop the job. The `maven-central` environment supplies the Central token pair (`MAVEN_CENTRAL_USERNAME` and `MAVEN_CENTRAL_PASSWORD`) and the signing key and passphrase (`MAVEN_GPG_KEY` and `MAVEN_GPG_PASSPHRASE`). The `release` profile signs with Bouncy Castle and waits up to 5,400 seconds for Central publication (`waitMaxTime`, `waitUntil=published`, `autoPublish=true`). The Java job timeout is 105 minutes.
