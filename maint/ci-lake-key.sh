#!/usr/bin/env bash
# Print the part of the key of the .lake/build cache that names the toolchain: ci-lake-key.sh [SHELL]
# Lake may reuse executables linked against a previous Nix store loader. The derivation of the development shell SHELL,
# .#compiler by default, names the derivations of all of its programs, so the key changes with the compiler, the linker,
# the loader, the C library and every other input of the shell, and a change of another shell keeps it. The evaluation
# downloads and builds none of them. .#compiler is the part of .#c that builds the compiler; the two have different keys.
# The path of the derivation goes to the standard error.
set -euo pipefail
cd "$(dirname "$0")/.."

system=$(nix eval --raw --impure --expr builtins.currentSystem)
drv=$(nix eval --raw ".#devShells.$system.${1:-compiler}.drvPath")
[[ $drv == /nix/store/*.drv ]] || { echo "ci-lake-key.sh: unexpected derivation '$drv'" >&2; exit 1; }
printf '%s\n' "$drv" >&2
{ printf '%s\n' "$drv"; cat lean-toolchain; } | python3 -c '
import hashlib, sys
print(hashlib.sha256(sys.stdin.buffer.read()).hexdigest()[:32])'
