#!/usr/bin/env bash
# Build the runtime library of the block tests in langs/Swift/test-out/block after a change of its sources, with the
# flags and the condition of maint/block-project.sh, which then uses the same files.
set -euo pipefail
swift=$(cd "$(dirname "$0")/../../langs/Swift" && pwd)
library=$swift/test-out/block
mkdir -p "$library"
if [[ -f $library/libLeanfran.a ]] &&
    ! find "$swift/Sources" -newer "$library/libLeanfran.a" -print -quit | grep -q .; then
    exit
fi
# Scripts that run at the same time replace the files as a whole, the archive last.
build=$(mktemp -d "$library/build.XXXXXX")
trap 'rm -rf "$build"' EXIT
swiftc -swift-version 6 -emit-library -static -emit-module -module-name Leanfran \
    -emit-module-path "$build/Leanfran.swiftmodule" "$swift"/Sources/Leanfran/{,RT/}*.swift \
    -o "$build/libLeanfran.a"
mv "$build"/Leanfran.* "$library/"
mv "$build/libLeanfran.a" "$library/"
