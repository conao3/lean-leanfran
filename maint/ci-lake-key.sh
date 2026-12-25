#!/usr/bin/env bash
# Print the part of the key of the .lake/build cache that names the toolchain: ci-lake-key.sh
# Lake may reuse executables linked against a previous Nix store loader. The store paths of the programs that Lake
# runs in .#c fix the compiler, the linker, the loader and the C library, so a change of another shell keeps the key.
# The paths go to the standard error.
set -euo pipefail
cd "$(dirname "$0")/.."

paths=$(nix develop .#c -c lake env bash -euc '
  for tool in "$LEAN" lake leanc "$LEAN_CC" "$LEAN_AR" cc ld; do
    path=$(command -v "$tool")
    printf "%s %s\n" "$tool" "$(realpath "$path")"
  done
  printf "NIX_CC %s\nNIX_BINTOOLS %s\n" "$NIX_CC" "$NIX_BINTOOLS"
')
printf '%s\n' "$paths" >&2
{ printf '%s\n' "$paths"; cat lean-toolchain; } | python3 -c '
import hashlib, sys
print(hashlib.sha256(sys.stdin.buffer.read()).hexdigest()[:32])'
