# Sourced by the Java backend checks.
cd "$(dirname "${BASH_SOURCE[0]}")/../../langs/Java"

compiler=${LEANFRAN_CLI:-../../.lake/build/bin/leanfran}
runtime=${LEANFRAN_JAVA_JAR:-test-out/leanfran-java.jar}
java_bin=${JAVA:-java}
javac_bin=${JAVAC:-javac}
mkdir -p test-out
out=$(mktemp -d "$PWD/test-out/java-check.XXXXXX")
trap 'rm -rf "$out"' EXIT

generate_java() {
    local module=$1 package=$2 directory=$3
    shift 3
    local -a roots=()
    for name in "$@"; do roots+=("$module.$name"); done
    "$compiler" --lang java module generate --module-name "$module" \
        --search-path .lake/build/lib/lean ../../.lake/build/lib/lean --output-dir "$directory" \
        --java-package "$package" --facade Api --roots "${roots[@]}"
}

compile_java() {
    local generated=$1
    shift
    local -a sources=()
    mapfile -d '' -t sources < <(find "$generated" -type f -name '*.java' -print0 | sort -z)
    (("${#sources[@]}" > 0))
    "$javac_bin" --release 21 -encoding UTF-8 -Xlint:all -Werror \
        -cp "$runtime" -d "$out/classes" "${sources[@]}" "$@"
}

# JVMs that start at the same time can print warnings about their performance data to the standard output.
run_java() {
    "$java_bin" -XX:-UsePerfData -Dfile.encoding=UTF-8 -cp "$runtime:$out/classes" "$@"
}
