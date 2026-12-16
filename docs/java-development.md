# Java development

The Java backend generates Java 21 from Lean IR. Use `nix develop .#java` for JDK 21 and `nix develop .#java25` for JDK 25.

## Layout

- `langs/Java/LeanJava/Cli.lean` defines the Java command table. `EmitJava.lean` lowers IR; `Marshal.lean` and `Generate.lean` shape the public API; `RuntimeExterns.lean` lists runtime symbols. The backend uses the shared IR, marshaling, module and check code under `Leanfran/`.
- `langs/Java/src/main/java/io/github/conao3/leanfran/` contains API types and annotations; its `rt/` subpackage implements the runtime. This code does not depend on Clojure.
- `langs/Java/LeanJavaTest/` and `maint/Java/` contain the Lean oracle and JVM checks. The public contract fixture is `tests/generate/Contract.lean` with its Java client in `tests/generate/java/`. `langs/Java/samples/` contains runnable examples.

## Conventions

Keep generated code ASCII, use `Leanfran.Header.text`, and avoid case-folded filename collisions. Preserve Lean's extern argument order and ownership. Keep static initialization separate from the IR method classes, mark constant objects persistent, and use the shared IR analysis to recognize tail calls. Runtime reference counts guide buffer reuse; the JVM reclaims objects. Validate and normalize public values deeply and run compiled invariant deciders even when a bound is available.

Use the project file `leanfran.toml` with `[[generate]]` for Java. Java does not support embedding a Lean block, does not create a `.leanfran/java/workspace`, and does not produce a model or proof obligation from a Java function.

## Testing

From the repository root:

```sh
nix develop .#java -c lake build leanfran LeanfranTest
nix develop .#java -c lake -d langs/Java build LeanJava LeanJava.Cli LeanJavaTest
make check BACKENDS=Java
```

The root Makefile runs the primary check on JDK 21 and `check-secondary` on JDK 25. Compilation targets Java 21 on both, using `javac --release 21 -encoding UTF-8 -Xlint:all -Werror`. The check does not use Maven or Gradle. The tests compare JVM results to a native Lean oracle, exercise buffer scaling, deep tail recursion and concurrent calls, compare regenerated output, and run the shared public contract and samples. Run `make -C langs/Java gen-externs` in the Java shell after adding or removing a runtime extern. Use `maint/test-cli.sh .lake/build/bin/leanfran` for compiler CLI expectations.

## Publishing

`make build BACKENDS=Java` builds `langs/Java/test-out/leanfran-java.jar`. The JAR contains the root license under `META-INF/LICENSE` and declares `Automatic-Module-Name: io.github.conao3.leanfran`. To install it into a local Maven repository, run `mvn -f langs/Java/pom.xml install` with JDK 21 or later. The artifact is `io.github.conao3:leanfran-java`; `io.github.conao3:leanfran` belongs to the separate Clojure runtime on Clojars.

The Release workflow updates and verifies the Java POM version through `maint/set-version.sh` and `maint/apply-version.sh`, then checks Java on the release tag. There is no Maven Central upload job.
