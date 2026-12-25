#!/usr/bin/env bash
# Check several Lean blocks of a project, the freshness of a JAR without sources, and where leanfran finds the JARs of
# leanfran-kotlin: test-embed.sh <leanfran>
set -euo pipefail
leanfran=$(realpath "${1:?usage: maint/Kotlin/test-embed.sh <path to leanfran>}")
cd "$(dirname "$0")/../../langs/Kotlin"
tests=$PWD/tests/embed
kotlin_jar=$PWD/test-out/leanfran-kotlin.jar java_jar=$PWD/test-out/leanfran-java.jar
runtime=$kotlin_jar:$java_jar
stdlib=$(dirname "$(readlink -f "$(command -v kotlinc)")")/../lib/kotlin-stdlib.jar
out=$(mktemp -d "$PWD/test-out/embed.XXXXXX")
trap 'rm -rf "$out"' EXIT
unset LEANFRAN_AUTO_SYNC LEANFRAN_KOTLIN_CLASSPATH

fail() {
    printf 'test-embed.sh: %s\n' "$*" >&2
    cat "$out/log" >&2
    exit 1
}

# expect <status> <text of the output> <leanfran arguments...>
expect() {
    local expected=$1 text=$2 status=0
    shift 2
    "$leanfran" --lang kotlin "$@" >"$out/log" 2>&1 || status=$?
    [[ $status == "$expected" ]] || fail "$*: expected status $expected, found $status"
    [[ $(<"$out/log") == *"$text"* ]] || fail "$*: no '$text'"
}

compile() {
    kotlinc -J-Xmx1024m -J-XX:TieredStopAtLevel=1 -jvm-target 21 -Xjdk-release=21 "$@" >"$out/log" 2>&1 || fail 'kotlinc failed'
}

# run <classes or JAR> <fresh|stale>, in a directory without sources
run() {
    mkdir -p "$out/empty"
    (cd "$out/empty" && java -XX:-UsePerfData -cp "$1:$runtime:$stdlib" app.MainKt "$2") >"$out/log" 2>&1 || fail "the $2 run failed"
    [[ $(<"$out/log") == "$2" ]] || fail "unexpected output of the $2 run"
}

# The local Maven repository, then the setting. build.gradle.kts marks the root.
export HOME=$out/home
project=$out/project
source=$project/src/main/kotlin
mkdir -p "$source"
cp -R "$tests/app" "$source/"
touch "$project/build.gradle.kts"
cd "$project"
expect 255 'LEANFRAN_KOTLIN_CLASSPATH' sync
release=$("$leanfran" --version | cut -d ' ' -f 2)
repository=$HOME/.m2/repository/io/github/conao3
mkdir -p "$repository"/leanfran-{kotlin,java}/"$release"
ln -s "$kotlin_jar" "$repository/leanfran-kotlin/$release/leanfran-kotlin-$release.jar"
expect 255 'LEANFRAN_KOTLIN_CLASSPATH' sync
ln -s "$java_jar" "$repository/leanfran-java/$release/leanfran-java-$release.jar"
# A handwritten file is not replaced, unless the manifest has it.
mkdir "$source/app/_lean"
echo '// handwritten' >"$source/app/_lean/Shapes.kt"
expect 254 'src/main/kotlin/app/_lean/Shapes.kt' sync
[[ $(<"$source/app/_lean/Shapes.kt") == '// handwritten' ]] || fail 'a handwritten file was changed'
rm "$source/app/_lean/Shapes.kt"
expect 0 '4 blocks checked and generated' sync
[[ $(cd "$source" && find . -path '*/_lean/*' | LC_ALL=C sort | tr '\n' ' ') == \
    './app/_lean/Areas.kt ./app/_lean/Shapes.kt ./app/deep/_lean/Object.kt ./app/deep/_lean/Report.kt ' ]] || fail 'the generated files'
expect 0 '' status

printf '[embed.kotlin]\nclasspath = "no-such.jar"\n' >leanfran.toml
expect 255 '[embed.kotlin] classpath' status
mkdir lib
ln -s "$kotlin_jar" "$java_jar" lib/
printf '[embed.kotlin]\nclasspath = "lib/leanfran-kotlin.jar:%s"\n' "$java_jar" >leanfran.toml
(cd "$source/app" && expect 0 '4 blocks' sync)
expect 0 '' status
mkdir -p "$out/other/io/github/conao3/leanfran/kotlin/cli"
cat >"$out/other/io/github/conao3/leanfran/kotlin/cli/Main.java" <<'JAVA'
package io.github.conao3.leanfran.kotlin.cli;

public class Main {
    public static void main(String[] args) {
        System.out.println("0.0.0");
    }
}
JAVA
javac --release 21 -d "$out/other" "$out/other/io/github/conao3/leanfran/kotlin/cli/Main.java"
LEANFRAN_KOTLIN_CLASSPATH=$out/other expect 255 'leanfran-kotlin 0.0.0 is installed' status

# The generated code and the owners compile without warnings and run without the sources.
compile -Werror -Wextra -cp "$runtime" -d "$out/fresh" src/main/kotlin
run "$out/fresh" fresh
jar --create --file "$out/fresh.jar" -C "$out/fresh" .
run "$out/fresh.jar" fresh

# A build that has another source of the block than the generated code, and one that lost the annotation.
cp -R "$out/fresh" "$out/changed"
sed 's/3 \* radius/4 * radius/' src/main/kotlin/app/Blocks.kt >"$out/Blocks.kt"
compile -Werror -cp "$runtime" -d "$out/changed" "$out/Blocks.kt"
jar --create --file "$out/changed.jar" -C "$out/changed" .
run "$out/changed.jar" stale
cp -R "$out/fresh" "$out/renamed"
sed 's/"shapes",$/"others",/' src/main/kotlin/app/Blocks.kt >"$out/Blocks.kt"
compile -Werror -cp "$runtime" -d "$out/renamed" "$out/Blocks.kt"
run "$out/renamed" stale

# The state of the project after a change of a source or of the uses.
sed -i.bak 's/3 \* radius/4 * radius/' src/main/kotlin/app/Blocks.kt
expect 1 'app.shapes: stale' status
mv src/main/kotlin/app/Blocks.kt.bak src/main/kotlin/app/Blocks.kt
expect 0 '' status
sed -i.bak 's/uses = \["app.areas"\]/uses = ["app.areas", "app.shapes"]/' src/main/kotlin/app/deep/Deep.kt
expect 1 'stale' status
mv src/main/kotlin/app/deep/Deep.kt.bak src/main/kotlin/app/deep/Deep.kt

# A type of the package cannot have the name of a generated object, but a file can.
printf 'package app\n\nclass Shapes\n' >src/main/kotlin/app/Shapes.kt
expect 254 'src/main/kotlin/app/Shapes.kt:3:' sync
rm src/main/kotlin/app/Shapes.kt
printf 'package app\n\nclass Handwritten\n' >src/main/kotlin/app/Shapes.kt
expect 0 '' sync
[[ $(sed -n 3p src/main/kotlin/app/Shapes.kt) == 'class Handwritten' ]] || fail 'a file with the name of a block was changed'
expect 0 '' status
echo 'test-embed.sh: four blocks, their stale builds and the discovery of the JARs passed'
