#!/usr/bin/env bash
# Compare the scan and translate command of a language package with the `host` lines of
# maint/cli-expect/<language>.txt: test-host.sh <path to leanfran> <rust|python|typescript|clojure|php|go|java|ruby|swift|csharp|elixir|kotlin|dart|zig>
# A language without a file is skipped. maint/cli-expect/lib.sh describes the lines. The command runs with the
# environment that leanfran gives it: LEANFRAN_CLI, LEANFRAN_VERSION, LEANFRAN_GENERATOR_VERSION and
# LEANFRAN_LEAN_VERSION. Run it in the development environment of the language, after `make build`.
set -euo pipefail

usage='usage: maint/test-host.sh <path to leanfran> <rust|python|typescript|clojure|php|go|java|ruby|swift|csharp|elixir|kotlin|dart|zig>'
leanfran=${1:?$usage}
lang=${2:?$usage}
leanfran=$(cd "$(dirname "$leanfran")" && pwd)/$(basename "$leanfran")
here=$(cd "$(dirname "$0")" && pwd)
root=$(dirname "$here")
cli_expect_name=test-host.sh
# shellcheck source=cli-expect/lib.sh
source "$here/cli-expect/lib.sh"

expect=$here/cli-expect/$lang.txt
if [[ ! -f $expect ]]; then
    echo "test-host.sh: no expectation file for $lang"
    exit 0
fi

work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
case "$lang" in
    rust)
        (cd "$root/langs/Rust" && cargo build -q -p cargo-leanfran)
        command=("$root/langs/Rust/target/debug/cargo-leanfran" leanfran)
        ;;
    python) command=(env PYTHONDONTWRITEBYTECODE=1 uv run -q --project "$root/langs/Python" python -m leanfran.cli) ;;
    typescript) command=(node -- "$root/langs/TypeScript/dist/cli.js") ;;
    clojure)
        class_path=$(cd "$root/langs/Clojure" && clojure -Spath)
        class_path=$(tr : '\n' <<<"$class_path" | sed "s|^[^/]|$root/langs/Clojure/&|" | paste -sd :)
        command=(java -XX:-UsePerfData -XX:TieredStopAtLevel=1 -cp "$class_path" clojure.main -m leanfran.cli)
        ;;
    php)
        mkdir -p "$work/vendor/conao3"
        ln -s "$root/langs/PHP" "$work/vendor/conao3/leanfran"
        printf '<?php\nrequire %s;\n' "'$root/langs/PHP/vendor/autoload.php'" > "$work/vendor/autoload.php"
        command=(php "$work/vendor/conao3/leanfran/bin/leanfran")
        ;;
    zig) command=("$root/langs/Zig/test-out/leanfran-zig") ;;
    swift) command=("$root/langs/Swift/test-out/leanfran-swift") ;;
    csharp) command=(dotnet "$root/langs/CSharp/test-out/cli/Leanfran.Cli.dll") ;;
    ruby) command=(ruby -I "$root/langs/Ruby/lib" -rleanfran/cli -e "exit Leanfran::CLI.run(ARGV)" --) ;;
    elixir)
        (cd "$root/langs/Elixir" && MIX_ENV=dev mix compile >&2)
        build=${MIX_BUILD_ROOT:-_build}
        [[ $build == /* ]] || build=$root/langs/Elixir/$build
        command=(elixir -pa "$build/dev/lib/leanfran/ebin" -e "Leanfran.CLI.main(System.argv())" --)
        ;;
    java) command=(java -XX:-UsePerfData -cp "$root/langs/Java/test-out/leanfran-java.jar" io.github.conao3.leanfran.cli.Main) ;;
    kotlin)
        # Without kotlin-stdlib, as leanfran starts it.
        jars=$root/langs/Kotlin/test-out
        command=(java -XX:-UsePerfData -cp "$jars/leanfran-kotlin.jar:$jars/leanfran-java.jar" io.github.conao3.leanfran.kotlin.cli.Main)
        ;;
    go)
        (cd "$root/langs/Go" && go build -o "$work/leanfran-go" ./cmd/leanfran-go)
        command=("$work/leanfran-go")
        ;;
    dart) command=(dart "$root/langs/Dart/bin/leanfran.dart") ;;
    *) echo "test-host.sh: unknown language: $lang" >&2; exit 252 ;;
esac

export LEANFRAN_CLI=$leanfran
export LEANFRAN_VERSION=$cli_expect_version
LEANFRAN_GENERATOR_VERSION=$("$leanfran" --lang "$lang" --generator-version)
export LEANFRAN_GENERATOR_VERSION
export LEANFRAN_LEAN_VERSION=$cli_expect_lean

cli_expect_run "$expect" host "${command[@]}"
if [[ $cli_expect_failures -gt 0 ]]; then
    echo "test-host.sh: $lang: $cli_expect_failures of $cli_expect_count checks failed" >&2
    exit 1
fi
echo "test-host.sh: $lang: $cli_expect_count checks passed"
