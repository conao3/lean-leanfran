#!/usr/bin/env bash
# Write the release version into the C# package: bump-version.sh X.Y.Z
set -euo pipefail

if [[ $# != 1 || ! ${1-} =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
    echo 'usage: maint/CSharp/bump-version.sh X.Y.Z' >&2
    exit 2
fi

cd "$(dirname "$0")/../../langs/CSharp"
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

# Leanfran.csproj reads the version of the package from the first file.
bump src/Leanfran/LeanfranVersion.cs '    public const string Version = "' '";'
for doc in README.md ../../docs/csharp-guide.md; do
    bump "$doc" 'dotnet add package Leanfran --version ' ''
done
