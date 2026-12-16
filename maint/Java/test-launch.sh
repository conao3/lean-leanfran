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
echo 'test-launch.sh: Java host discovery and release checks passed'
