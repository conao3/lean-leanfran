#!/usr/bin/env bash
# Tests leanfran-zig scan, translate and guard on projects in a temporary directory.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
zig=$root/langs/Zig
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
export ZIG_GLOBAL_CACHE_DIR=${ZIG_GLOBAL_CACHE_DIR:-$zig/test-out/zig-global-cache}
mkdir -p "$ZIG_GLOBAL_CACHE_DIR" "$work/lib/LeanZigLib" "$work/lib/Leanfran/Cli" "$work/lib/Leanfran/Embed"
(cd "$zig" && zig build leanfran-cli --prefix "$zig/test-out/cli-prefix")
cli=$zig/test-out/cli-prefix/bin/leanfran-zig

# The types that the compiler reads the output into, and the library of the translation.
lean "$zig/src/lean/LeanZigLib/Zig.lean" -o "$work/lib/LeanZigLib/Zig.olean" &
pids=($!)
(
    export LEAN_PATH=$work/lib
    lean -R "$root" "$root/Leanfran/Cli/Exit.lean" -o "$work/lib/Leanfran/Cli/Exit.olean"
    lean -R "$root" "$root/Leanfran/Sha256.lean" -o "$work/lib/Leanfran/Sha256.olean"
    lean -R "$root" "$root/Leanfran/Embed/Types.lean" -o "$work/lib/Leanfran/Embed/Types.olean"
) &
pids+=($!)
for pid in "${pids[@]}"; do wait "$pid"; done

LEANFRAN_VERSION=$("$cli" --version)
LEANFRAN_GENERATOR_VERSION=$(sed -n 's/^pub const generator_version[^=]*= \([0-9]*\);/\1/p' "$zig/src/version.zig")
LEANFRAN_LEAN_VERSION=$(sed 's/.*:v//' "$root/lean-toolchain")
export LEANFRAN_VERSION LEANFRAN_GENERATOR_VERSION LEANFRAN_LEAN_VERSION
LEAN_PATH=$work/lib python3 "$zig/tests/cli/test_cli.py" "$cli" "$work"
