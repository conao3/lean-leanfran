#!/usr/bin/env bash
set -euo pipefail

if [[ $# != 2 || ! $1 =~ ^v[0-9]+\.[0-9]+\.[0-9]+$ || -z $2 ]]; then
    echo "Usage: $0 <vX.Y.Z> <output-directory>" >&2
    exit 2
fi

tag=$1
mkdir -p -- "$(dirname -- "$2")"
output=$(cd -- "$(dirname -- "$2")" && pwd -P)/$(basename -- "$2")
cd "$(dirname "$0")/../.."
lean_version=$(sed -En 's/^def version : String := "([0-9.]+)"$/\1/p' Leanfran/Version.lean)
swift_version=$(sed -En 's/^  public static let version = "([0-9.]+)"$/\1/p' langs/Swift/Sources/Leanfran/Version.swift)
if [[ $lean_version != "$swift_version" || $tag != "v$lean_version" ]]; then
    echo "Tag $tag must match Leanfran/Version.lean ($lean_version) and Version.swift ($swift_version)" >&2
    exit 1
fi

work=$(mktemp -d "$(dirname "$output")/.leanfran-swift.XXXXXXXX")
trap 'rm -rf -- "$work"' EXIT
snapshot=$work/package
git ls-files -z -- langs/Swift/Package.swift langs/Swift/Sources ':(exclude,glob)langs/Swift/Sources/**/*Tests.swift' |
    while IFS= read -r -d '' file; do
        target=$snapshot/${file#langs/Swift/}
        mkdir -p -- "$(dirname -- "$target")"
        install -m 644 -- "$file" "$target"
    done
cp -- LICENSE "$snapshot/"
{
    printf '# leanfran for Swift\n\n'
    printf 'This repository mirrors the Swift package from [conao3/lean-leanfran](https://github.com/conao3/lean-leanfran), where development, issues, and pull requests live.\n\n'
    tail -n +3 langs/Swift/README.md
} > "$snapshot/README.md"

test -s "$snapshot/Sources/Leanfran/lean/LeanSwiftLib/Swift.lean"
swift package --package-path "$snapshot" --scratch-path "$work/build" dump-package >/dev/null
swift build --package-path "$snapshot" --scratch-path "$work/build"
# Replace an empty output directory, but never merge into one with files.
if [[ -d $output ]]; then rmdir -- "$output"; fi
mv -- "$snapshot" "$output"
