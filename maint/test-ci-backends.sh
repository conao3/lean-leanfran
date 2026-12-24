#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."

check() {
    local expected=$1 actual
    shift
    actual=$(printf '%s\0' "$@" | bash maint/ci-backends.sh)
    if [[ $actual != "$expected" ]]; then
        printf 'Expected %s, got %s for [%s]\n' "$expected" "$actual" "$*" >&2
        exit 1
    fi
}

verilog() {
    local expected=$1 actual
    shift
    actual=$(printf '%s\0' "$@" | bash maint/ci-backends.sh --verilog)
    if [[ $actual != "$expected" ]]; then
        printf 'Expected Verilog %s, got %s for [%s]\n' "$expected" "$actual" "$*" >&2
        exit 1
    fi
}

sql() {
    local expected=$1 actual
    shift
    actual=$(printf '%s\0' "$@" | bash maint/ci-backends.sh --sql)
    if [[ $actual != "$expected" ]]; then
        printf 'Expected SQL %s, got %s for [%s]\n' "$expected" "$actual" "$*" >&2
        exit 1
    fi
}

all='["Rust","Python","TypeScript","Clojure","PHP","Go","C","Java","Ruby","Swift","CSharp","Elixir","Kotlin","Dart","Zig","Cpp"]'
test "$(bash maint/ci-backends.sh --all)" = "$all"
test "$(bash maint/ci-backends.sh </dev/null)" = '[]'
check '["Rust"]' langs/Rust/crates/example.rs
check '["Python","Clojure"]' langs/Python/src/fixture.py maint/Clojure/test-diff.sh
check '["Python","PHP"]' langs/Python/LeanPython/RuntimeExterns.lean
check '["C"]' langs/C/support/leanfran.c
check '["Go","C"]' langs/Go/LeanGo/Emit.lean
check '["PHP","Go"]' langs/PHP/LeanPhp/RuntimeExterns.lean
check '["TypeScript","Go"]' $'langs/TypeScript/file with\nnewline.ts'
check "$all" langs/Python/src/fixture.py flake.lock
check "$all" langs/Rust/Cargo.toml
check '["C"]' docs/c-guide.md
check '["Java"]' docs/java-guide.md docs/java-development.md
check '["Ruby"]' docs/ruby-guide.md docs/ruby-development.md
check '["Ruby"]' langs/Ruby/lib/leanfran/rt.rb maint/Ruby/test-diff.sh
check '["Java","Kotlin"]' langs/Java/pom.xml maint/Java/test-diff.sh
check '["Java","Kotlin"]' maint/Java/gen-externs
check '["Clojure","Java","Kotlin"]' langs/Clojure/deps.edn langs/Java/src/main/java/io/github/conao3/leanfran/Lean.java
check '["Rust"]' docs/rust-guide.md langs/Rust/crates/example.rs
check "$all" docs/add-language.md
check "$all" maint/new-backend/test.sh
check '["Swift"]' langs/Swift/LeanSwift.lean maint/Swift/test-diff.sh docs/swift-development.md
check '["CSharp"]' langs/CSharp/LeanCSharp.lean maint/CSharp/test-diff.sh docs/csharp-development.md
check '["Elixir"]' langs/Elixir/mix.exs maint/Elixir/test-diff.sh docs/elixir-development.md
check '["Kotlin"]' langs/Kotlin/LeanKotlin.lean maint/Kotlin/test-smoke.sh docs/kotlin-guide.md docs/kotlin-development.md
check '["Dart"]' langs/Dart/LeanDart.lean maint/Dart/test-diff.sh docs/dart-guide.md docs/dart-development.md
check '["Zig"]' langs/Zig/LeanZig.lean maint/Zig/test-diff.sh docs/zig-guide.md docs/zig-development.md
check '["Cpp"]' langs/Cpp/LeanCpp.lean maint/Cpp/test-core.sh docs/cpp-guide.md docs/cpp-development.md
check '["C","Cpp"]' langs/C/LeanC/Verify/Flags.lean
check '[]' langs/Verilog/LeanVerilog.lean maint/Verilog/test-diff.sh docs/verilog-development.md
check '["Python"]' langs/Verilog/LeanVerilog.lean langs/Python/src/fixture.py
test "$(bash maint/ci-backends.sh --verilog </dev/null)" = false
verilog true langs/Verilog/LeanVerilog.lean
verilog true langs/Python/src/fixture.py maint/Verilog/test-diff.sh
verilog true docs/verilog-development.md
verilog true Leanfran/Header.lean
verilog true langs/Python/src/fixture.py flake.lock
verilog true langs/Rust/Cargo.toml
verilog false langs/Python/src/fixture.py maint/Go/test-diff.sh docs/c-guide.md
check '[]' langs/SQL/LeanSql.lean maint/SQL/test-diff.sh docs/sql-development.md
check '["Python"]' langs/SQL/LeanSql.lean langs/Python/src/fixture.py
verilog false langs/SQL/LeanSql.lean maint/SQL/test-diff.sh docs/sql-guide.md
test "$(bash maint/ci-backends.sh --sql </dev/null)" = false
sql true langs/SQL/LeanSql.lean
sql true langs/Python/src/fixture.py maint/SQL/test-diff.sh
sql true docs/sql-guide.md
sql true docs/sql-development.md
sql true Leanfran/Header.lean
sql true langs/Python/src/fixture.py flake.lock
sql true langs/Rust/Cargo.toml
sql false langs/Python/src/fixture.py maint/Go/test-diff.sh docs/c-guide.md
sql false langs/Verilog/LeanVerilog.lean maint/Verilog/test-diff.sh docs/verilog-guide.md

# A backend that the selection or the job matrix omits would pass CI without running a check.
for makefile in langs/*/Makefile; do
    backend=$(basename "$(dirname "$makefile")")
    if [[ $backend == Verilog || $backend == SQL ]]; then continue; fi # Synthesis targets have their own jobs.
    if [[ $all != *"\"$backend\""* ]]; then
        printf 'langs/%s is not a CI backend\n' "$backend" >&2
        exit 1
    fi
    if [[ $(printf 'langs/%s/Makefile\0' "$backend" | bash maint/ci-backends.sh) != *"\"$backend\""* ]]; then
        printf 'A change in langs/%s does not select its check\n' "$backend" >&2
        exit 1
    fi
    # The C checks are separate jobs.
    if [[ $backend != C ]] && ! grep -qx " *- dir: $backend" .github/workflows/ci.yml; then
        printf 'ci.yml has no check of langs/%s\n' "$backend" >&2
        exit 1
    fi
done
if ! grep -qx ' *- run: make test-verilog' .github/workflows/ci.yml; then
    echo 'ci.yml has no check of langs/Verilog' >&2
    exit 1
fi
if ! grep -qx ' *- run: make test-sql' .github/workflows/ci.yml; then
    echo 'ci.yml has no check of langs/SQL' >&2
    exit 1
fi
echo "ci-backends-test: registration, selection, cross-backend inputs and full-check fallback passed"
