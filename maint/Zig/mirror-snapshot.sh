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
package_version=$(sed -En 's/^    \.version = "([0-9.]+)",$/\1/p' langs/Zig/build.zig.zon)
runtime_version=$(sed -En 's/^pub const version = "([0-9.]+)";$/\1/p' langs/Zig/src/version.zig)
if [[ $tag != "v$lean_version" || $tag != "v$package_version" || $tag != "v$runtime_version" ]]; then
    echo "Tag $tag must match Leanfran/Version.lean ($lean_version), build.zig.zon ($package_version) and version.zig ($runtime_version)" >&2
    exit 1
fi

work=$(mktemp -d "$(dirname "$output")/.leanfran-zig.XXXXXXXX")
trap 'chmod -R u+w "$work"; rm -rf -- "$work"' EXIT
snapshot=$work/package
git ls-files -z -- langs/Zig/build.zig langs/Zig/build.zig.zon langs/Zig/src langs/Zig/cli |
    while IFS= read -r -d '' file; do
        target=$snapshot/${file#langs/Zig/}
        mkdir -p -- "$(dirname -- "$target")"
        install -m 644 -- "$file" "$target"
    done
cp -- LICENSE "$snapshot/"
{
    printf '# leanfran for Zig\n\n'
    printf 'This repository mirrors the Zig package from [conao3/lean-leanfran](https://github.com/conao3/lean-leanfran), where development, issues, and pull requests live.\n\n'
    tail -n +3 langs/Zig/README.md
} > "$snapshot/README.md"

test -s "$snapshot/src/lean/LeanZigLib/Zig.lean"
export ZIG_GLOBAL_CACHE_DIR=${ZIG_GLOBAL_CACHE_DIR:-$work/zig-global-cache}
mkdir -p "$ZIG_GLOBAL_CACHE_DIR"
(cd "$snapshot" && zig build leanfran-cli --prefix "$work/prefix" --cache-dir "$work/zig-cache")
[[ $("$work/prefix/bin/leanfran-zig" --version) == "${tag#v}" ]]
# Replace an empty output directory, but never merge into one with files.
if [[ -d $output ]]; then rmdir -- "$output"; fi
mv -- "$snapshot" "$output"
