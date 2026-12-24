#!/usr/bin/env bash
# Compares the clang++ of this shell with that of `nix develop .#cpp`, where `make check` runs, and writes `same` or
# `different` to langs/Cpp/test-out/clang-identity. The same Clang has the same path in the Nix store, include
# directories (also those of the C++ library) and hardening flags. Without an answer of Nix the result is `different`.
set -euo pipefail

root=$(cd "$(dirname "$0")/../.." && pwd)
out=$root/langs/Cpp/test-out
mkdir -p "$out"
# shellcheck disable=SC2016
identity='
set -euo pipefail
readlink -f "$(command -v clang++)"
clang++ --version
clang++ -v -x c++ /dev/null -fsyntax-only 2>&1 | sed -n "/^#include /,/^End of search list/p" | grep .
printf "NIX_HARDENING_ENABLE=%s\n" "${NIX_HARDENING_ENABLE-}"'

result=different
bash -c "$identity" >"$out/clang-identity.secondary"
if nix --extra-experimental-features 'nix-command flakes' develop --ignore-environment "$root#cpp" -c bash -c "$identity" \
    >"$out/clang-identity.primary" 2>"$out/clang-identity.log"; then
    if diff -u "$out/clang-identity.primary" "$out/clang-identity.secondary"; then result=same; fi
else
    cat "$out/clang-identity.log" >&2
fi
echo "$result" >"$out/clang-identity"
echo "clang-identity.sh: $result: $(head -n 1 "$out/clang-identity.secondary")"
if [[ $result == same ]]; then
    sed 's/^/  /' "$out/clang-identity.secondary"
    echo 'clang-identity.sh: `make check` runs the builds of this clang++; the scripts with both compilers run those of g++'
else
    echo 'clang-identity.sh: the scripts run the builds of both compilers'
fi
