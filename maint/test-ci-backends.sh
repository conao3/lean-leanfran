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

all='["Rust","Python","TypeScript","Clojure","PHP","Go","C","Java","Ruby","Swift","CSharp"]'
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
check '["Java"]' langs/Java/pom.xml maint/Java/test-diff.sh
check '["Clojure","Java"]' langs/Clojure/deps.edn langs/Java/src/main/java/io/github/conao3/leanfran/Lean.java
check '["Rust"]' docs/rust-guide.md langs/Rust/crates/example.rs
check "$all" docs/add-language.md
check "$all" maint/new-backend/test.sh
check '["Swift"]' langs/Swift/LeanSwift.lean maint/Swift/test-diff.sh docs/swift-development.md
check '["CSharp"]' langs/CSharp/LeanCSharp.lean maint/CSharp/test-diff.sh docs/csharp-development.md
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
echo "ci-backends-test: selection, cross-backend inputs and full-check fallback passed"
