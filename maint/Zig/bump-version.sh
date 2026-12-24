#!/usr/bin/env bash
set -euo pipefail

if [[ $# != 1 || ! ${1-} =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
    echo 'usage: maint/Zig/bump-version.sh X.Y.Z' >&2
    exit 2
fi

cd "$(dirname "$0")/../../langs/Zig"
version=$1
bump() {
    local file=$1 pattern="^($2)[0-9]+\.[0-9]+\.[0-9]+($3)$"
    if [[ $(grep -Ec "$pattern" "$file") != 1 ]]; then
        echo "bump-version.sh: expected one release version matching $pattern in $file" >&2
        exit 1
    fi
    sed -E -i.bak "s@$pattern@\\1$version\\2@" "$file"
    rm -- "$file.bak"
}

# The fingerprint in build.zig.zon identifies the package in every release, so it stays.
bump build.zig.zon '    \.version = "' '",'
bump src/version.zig 'pub const version = "' '";'
for doc in README.md ../../docs/zig-guide.md; do
    bump "$doc" '.*This example targets ' '\.'
    bump "$doc" 'zig fetch --save git\+https://github\.com/conao3/leanfran-zig#v' ''
done
