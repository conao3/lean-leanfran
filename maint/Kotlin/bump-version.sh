#!/usr/bin/env bash
# Write the release version into the files of the Kotlin package: bump-version.sh X.Y.Z
set -euo pipefail

if [[ $# != 1 || ! ${1-} =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
    echo 'usage: maint/Kotlin/bump-version.sh X.Y.Z' >&2
    exit 2
fi

cd "$(dirname "$0")/../../langs/Kotlin"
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

# The dependency on leanfran-java has ${project.version}.
bump pom.xml '  <version>' '</version>'
bump src/main/kotlin/io/github/conao3/leanfran/kotlin/Lean.kt '    public const val VERSION: String = "' '"'
for doc in README.md ../../docs/kotlin-guide.md; do
    if [[ -e $doc ]]; then
        bump "$doc" '  <version>' '</version>'
        bump "$doc" '    implementation\("io\.github\.conao3:leanfran-kotlin:' '"\)'
    fi
done
