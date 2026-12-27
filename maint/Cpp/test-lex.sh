#!/usr/bin/env bash
# Compares what LeanCpp.Lex reads from tests/lex/*.cxx with tests/lex/expected.txt.
# `test-lex.sh --update` writes the expected file.
set -euo pipefail

backend="$(cd "$(dirname "$0")/../../langs/Cpp" && pwd)"
mkdir -p "$backend/test-out"
scratch=$(mktemp -d "$backend/test-out/lex.XXXXXXXX")
trap 'rm -rf "$scratch"' EXIT

# shellcheck source=maint/Cpp/no-gcc.sh
source "$backend/../../maint/Cpp/no-gcc.sh"
no_gcc "$scratch/no-gcc"

cd "$backend"
lake build LeanCppTest.Lex.Main
read_files() { PATH="$scratch/bin:$PATH" lake env lean --run LeanCppTest/Lex/Main.lean "$@"; }

# The scanner must start no process: a compiler that it finds first on PATH fails and leaves a mark.
mkdir "$scratch/bin"
for tool in clang clang++ gcc g++ c++ cc; do
    printf '#!/bin/sh\ntouch %q\nexit 1\n' "$scratch/started" >"$scratch/bin/$tool"
    chmod +x "$scratch/bin/$tool"
done

read_files tests/lex/*.cxx >"$scratch/actual.txt"
if [[ ${1:-} == --update ]]; then
    cp "$scratch/actual.txt" tests/lex/expected.txt
fi
diff -u tests/lex/expected.txt "$scratch/actual.txt"

# CRLF line ends and a byte order mark change no position and no text.
mkdir "$scratch/crlf" "$scratch/bom"
for file in tests/lex/*.cxx; do
    awk '{ printf "%s\r\n", $0 }' "$file" >"$scratch/crlf/$(basename "$file")"
    { printf '\xef\xbb\xbf' && cat "$file"; } >"$scratch/bom/$(basename "$file")"
done
grep -q $'\r$' "$scratch/crlf/macros.cxx"
for variant in crlf bom; do
    read_files "$scratch/$variant"/*.cxx >"$scratch/$variant.txt" &
done
wait
diff -u tests/lex/expected.txt "$scratch/crlf.txt"
diff -u tests/lex/expected.txt "$scratch/bom.txt"
test ! -e "$scratch/started"
if no_gcc_started; then exit 1; fi
echo "lex: $(find tests/lex -name '*.cxx' | wc -l) files matched in LF, CRLF and with a byte order mark"
