#!/usr/bin/env bash
# Compare the actual attributed translations and exception model with Java 21 evaluation.
set -euo pipefail
source "$(dirname "$0")/test-common.sh"
export LEANFRAN_JAVA_CLASSPATH="$(realpath "$runtime")"
compiler=$(realpath "$compiler")
mkdir -p "$out/src/app"
cp src/test/java/ModelCheck.java "$out/src/app/"
cp LeanJavaTest/ModelOracle.lean "$out/"
cd "$out"
echo '[embed.java]' >leanfran.toml
"$compiler" --lang java check >rows
if grep -v ': missing$' rows; then exit 1; fi
javac --release 21 -encoding UTF-8 -Xlint:all -Werror -cp "$LEANFRAN_JAVA_CLASSPATH" \
    -d classes src/app/*.java src/app/modelcheck/*.java
java -XX:-UsePerfData -cp "classes:$LEANFRAN_JAVA_CLASSPATH" app.ModelCheck >java.out
lake -d .leanfran/java/workspace env lean --run "$out/ModelOracle.lean" >lean.out
diff -u java.out lean.out
printf 'test-model.sh: %d Java model comparisons passed\n' "$(wc -l <java.out)"
