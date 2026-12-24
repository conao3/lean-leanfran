#!/usr/bin/env bash
# Run functions whose tasks share an IO.Ref, under ThreadSanitizer.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Swift"
work=$PWD/test-out/tasks
rm -rf "$work"
mkdir -p "$work"
lake build LeanSwiftTest.Tasks
lake env ../../.lake/build/bin/leanfran --lang swift module generate --module-name LeanSwiftTest.Tasks \
    --output-file "$work/Tasks.swift" >"$work/summary.json"
cat >"$work/main.swift" <<'SWIFT'
import Leanfran

for _ in 0..<5 {
  let count = try Tasks.count(2000), collected = try Tasks.collect(200)
  precondition(count == 4000 && collected == 980)
}
print("tasks passed")
SWIFT
flags=(-swift-version 6 -warnings-as-errors -Onone -sanitize=thread)
swiftc "${flags[@]}" -emit-library -static -emit-module -module-name Leanfran \
    -emit-module-path "$work/Leanfran.swiftmodule" Sources/Leanfran/*.swift Sources/Leanfran/RT/*.swift -o "$work/libLeanfran.a"
swiftc "${flags[@]}" -I "$work" -L "$work" -lLeanfran "$work/Tasks.swift" "$work/main.swift" -o "$work/tasks"
TSAN_OPTIONS=halt_on_error=1 timeout 300 "$work/tasks"
