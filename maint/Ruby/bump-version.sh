#!/usr/bin/env bash
set -euo pipefail

if [[ $# != 1 || ! ${1-} =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
    echo 'usage: maint/Ruby/bump-version.sh X.Y.Z' >&2
    exit 2
fi

cd "$(dirname "$0")/../../langs/Ruby"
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

bump lib/leanfran/version.rb "  VERSION = '" "'"
for doc in README.md ../../docs/ruby-guide.md; do
    bump "$doc" 'gem "leanfran", "' '"'
    bump "$doc" 'gem install leanfran -v ' ''
done
