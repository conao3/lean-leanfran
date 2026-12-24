#!/usr/bin/env bash
# Compares LeanZigLib and the translation of langs/Zig/tests/model with the same expressions in Zig, in Debug and in
# ReleaseSafe. A trap of Zig is a child process that ends abnormally. The driver uses system calls of Linux.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
zig=$root/langs/Zig
out=$zig/test-out/model
export ZIG_GLOBAL_CACHE_DIR=${ZIG_GLOBAL_CACHE_DIR:-$zig/test-out/zig-global-cache}
[[ $(uname -s) == Linux ]] || { echo 'test-model.sh: this test needs Linux' >&2; exit 1; }
rm -rf "$out"
mkdir -p "$out/lib/LeanZigLib" "$ZIG_GLOBAL_CACHE_DIR"
(cd "$zig" && zig build leanfran-cli --prefix "$zig/test-out/cli-prefix")
cli=$zig/test-out/cli-prefix/bin/leanfran-zig

# lean_quiet <file> [<argument>...]: a warning is an error.
lean_quiet() {
    local log
    log=$(LEAN_PATH=$out/lib lean "$@" 2>&1) || { printf '%s\n' "$log" >&2; return 1; }
    [[ -z $log ]] || { printf '%s\n' "$log" >&2; return 1; }
}
library=$zig/src/lean/LeanZigLib/Zig.lean
if grep -nw sorry "$library"; then exit 1; fi
lean_quiet "$library" -o "$out/lib/LeanZigLib/Zig.olean"

LEANFRAN_VERSION=$("$cli" --version)
LEANFRAN_GENERATOR_VERSION=$(sed -n 's/^pub const generator_version[^=]*= \([0-9]*\);/\1/p' "$zig/src/version.zig")
LEANFRAN_LEAN_VERSION=$(sed 's/.*:v//' "$root/lean-toolchain")
export LEANFRAN_VERSION LEANFRAN_GENERATOR_VERSION LEANFRAN_LEAN_VERSION
python3 "$zig/tests/model/generate.py" "$cli" "$zig/tests/model" "$out"

while read -r file; do
    mkdir -p "$(dirname "$out/lib/$file")"
    lean_quiet "$out/lean/$file" -o "$out/lib/${file%.lean}.olean"
done <"$out/modules.txt"

lean_quiet "$zig/tests/model/Proofs.lean" &
pids=($!)
for mode in Debug ReleaseSafe; do
    (
        zig build-exe "-O$mode" -femit-bin="$out/$mode" --cache-dir "$out/cache-$mode" \
            --dep calc -Mroot="$out/zig/driver.zig" --dep leanfran -Mcalc="$out/zig/src/calc.zig" -Mleanfran="$out/zig/leanfran.zig"
        "$out/$mode" <"$out/cases.txt" >"$out/$mode.out"
    ) &
    pids+=($!)
done
status=0
LEAN_PATH=$out/lib lean --run "$out/lean/Main.lean" "$out/cases.txt" >"$out/lean.out" || { tail "$out/lean.out" >&2; status=1; }
for pid in "${pids[@]}"; do wait "$pid" || status=1; done
[[ $status == 0 ]] || exit "$status"
python3 "$zig/tests/model/generate.py" --compare "$out"
