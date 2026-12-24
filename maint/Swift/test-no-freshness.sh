#!/usr/bin/env bash
# A build with LEANFRAN_NO_FRESHNESS runs the generated code of an edited block, and a build without it stops.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Swift"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
mkdir -p "$work/app/_Lean"
printf 'import Leanfran\nLeanfran.lean("facts", "def one := 1")\n' >"$work/app/main.swift"
cat >"$work/check.swift" <<'SWIFT'
import Leanfran

do {
  try Leanfran.ensureFresh(
    block: "facts", expectedHash: "edited", sourceFile: ("\(CommandLine.arguments[1])/_Lean/Facts.swift", "main.swift"))
  print("runs")
} catch { print("stops") }
SWIFT
for flags in '' -DLEANFRAN_NO_FRESHNESS; do
    # shellcheck disable=SC2086
    swiftc -swift-version 6 -warnings-as-errors $flags -emit-library -static -emit-module -module-name Leanfran \
        -emit-module-path "$work/Leanfran.swiftmodule" Sources/Leanfran/*.swift Sources/Leanfran/RT/*.swift -o "$work/libLeanfran.a"
    cp "$work/check.swift" "$work/main.swift"
    swiftc -swift-version 6 -I "$work" -L "$work" -lLeanfran "$work/main.swift" -o "$work/check"
    expected=stops
    if [[ $flags ]]; then expected=runs; fi
    found=$("$work/check" "$work/app")
    [[ $found == "$expected" ]] || { echo "test-no-freshness.sh: '$flags': expected $expected, found $found" >&2; exit 1; }
done
echo 'test-no-freshness.sh: passed'
