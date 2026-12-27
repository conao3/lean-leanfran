#!/usr/bin/env bash
# Compile every namespace of the library, which leanfran.cli and the generated code load, to
# langs/Clojure/test-out/cli-classes, which the projects of the tests have on their class path. The library, its JAR
# and the samples have only the sources.
set -euo pipefail
self=$(realpath "$0")
cd "$(dirname "$0")/../../langs/Clojure"
classes=test-out/cli-classes
java=$(java -version 2>&1)
if [[ -f $classes/java-version && $(<"$classes/java-version") == "$java" &&
      -z $(find src resources deps.edn "$self" -newer "$classes/java-version" -print -quit) ]]; then
    exit 0
fi
rm -rf "$classes"
mkdir -p "$classes"
clojure -J-XX:TieredStopAtLevel=1 -J-XX:-UsePerfData -M -e "(binding [*compile-path* \"$classes\"]
  (run! compile '[clojure.data.json
                 leanfran.cli leanfran.core leanfran.dsl leanfran.load leanfran.malli leanfran.marks
                 leanfran.models leanfran.property leanfran.registry leanfran.repl leanfran.runtime
                 leanfran.scan leanfran.tools leanfran.translate leanfran.typed leanfran.types]))"
echo "$java" >"$classes/java-version"
