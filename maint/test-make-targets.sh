#!/usr/bin/env bash
# Check that every backend's Makefile has the shared targets: test-make-targets.sh
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
targets=(build test test-generate check-samples check-verify check-cli check format format-check gen-externs)
failed=0
for backend in Rust Python TypeScript Clojure PHP Go C Java Ruby Swift CSharp Elixir Kotlin Dart Zig Cpp Verilog SQL; do
    for target in "${targets[@]}"; do
        if ! make -C "$root/langs/$backend" -n "$target" >/dev/null 2>&1; then
            printf 'test-make-targets.sh: langs/%s/Makefile has no target %s\n' "$backend" "$target" >&2
            failed=1
        fi
    done
    for target in test verify; do
        if ! make -C "$root/langs/$backend/samples" -n "$target" >/dev/null 2>&1; then
            printf 'test-make-targets.sh: langs/%s/samples/Makefile has no target %s\n' "$backend" "$target" >&2
            failed=1
        fi
    done
done
if ! make -C "$root/langs/Java" -n check-secondary >/dev/null 2>&1; then
    printf 'test-make-targets.sh: langs/Java/Makefile has no target check-secondary\n' >&2
    failed=1
fi
if ! make -C "$root/langs/Ruby" -n check-secondary >/dev/null 2>&1; then
    printf 'test-make-targets.sh: langs/Ruby/Makefile has no target check-secondary\n' >&2
    failed=1
fi
if ! make -C "$root/langs/Elixir" -n check-secondary >/dev/null 2>&1; then
    printf 'test-make-targets.sh: langs/Elixir/Makefile has no target check-secondary\n' >&2
    failed=1
fi
if ! make -C "$root/langs/Kotlin" -n check-secondary >/dev/null 2>&1; then
    printf 'test-make-targets.sh: langs/Kotlin/Makefile has no target check-secondary\n' >&2
    failed=1
fi
if ! make -C "$root/langs/Cpp" -n check-secondary >/dev/null 2>&1; then
    printf 'test-make-targets.sh: langs/Cpp/Makefile has no target check-secondary\n' >&2
    failed=1
fi
if [[ $failed != 0 ]]; then exit 1; fi
echo "test-make-targets.sh: ${#targets[@]} shared backend targets and 2 sample targets passed for every backend"
