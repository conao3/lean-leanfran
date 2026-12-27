#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/test-common.sh"

compiler=$(realpath "$compiler")
runtime=$(realpath "$runtime")
export HOME="$out/home"
project="$out/example"
mkdir -p "$project/src/app"
cp samples/embed-range/src/app/Facts.java "$project/src/app/"
cd "$project"
unset LEANFRAN_JAVA_CLASSPATH
touch pom.xml

reject() {
    local status=0
    "$compiler" --lang java sync >log 2>&1 || status=$?
    if [[ $status != 255 ]] || ! grep -Fq "$1" log; then
        cat log >&2
        exit 1
    fi
}
reject 'LEANFRAN_JAVA_CLASSPATH'

release=$("$compiler" --version | cut -d' ' -f2)
repo="$HOME/.m2/repository/io/github/conao3/leanfran-java/$release"
mkdir -p "$repo"
ln -s "$runtime" "$repo/leanfran-java-$release.jar"
"$compiler" --lang java sync
printf '[embed.java]\nclasspath = "no-such.jar"\n' >leanfran.toml
reject '[embed.java] classpath'
LEANFRAN_JAVA_CLASSPATH="$runtime" "$compiler" --lang java sync
ln -s "$runtime" host.jar
printf '[embed.java]\nclasspath = "host.jar"\n' >leanfran.toml
(cd src && "$compiler" --lang java sync)
"$compiler" --lang java status

cat > Main.java <<'JAVA'
package io.github.conao3.leanfran.cli;

public class Main {
    public static void main(String[] args) {
        System.out.println("0.0.0");
    }
}
JAVA
javac --release 21 -encoding UTF-8 -Xlint:all -Werror -d build Main.java
LEANFRAN_JAVA_CLASSPATH="$PWD/build" reject 'leanfran-java 0.0.0 is installed'

# Compiling a new owner without its annotation must not poison the facade class.
printf 'package app;\npublic final class Facts {}\n' >src/app/Facts.java
cat > Missing.java <<'JAVA'
public class Missing {
    public static void main(String[] args) {
        for (int i = 0; i < 2; i++) {
            try {
                app.facts.Facts.inRange(1);
                throw new AssertionError("stale method ran");
            } catch (IllegalStateException expected) {
                if (!expected.getMessage().contains("app.Facts is out of date")) throw expected;
            }
        }
    }
}
JAVA
javac --release 21 -encoding UTF-8 -Xlint:all -Werror -cp "$runtime" \
    -d classes src/app/Facts.java src/app/facts/*.java Missing.java
LEANFRAN_AUTO_SYNC=0 java -XX:-UsePerfData -cp "$runtime:classes" Missing
echo 'test-launch.sh: Java host discovery, release and missing annotation checks passed'
