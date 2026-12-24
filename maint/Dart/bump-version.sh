#!/usr/bin/env bash
# Write the release version into the Dart package: bump-version.sh X.Y.Z
set -euo pipefail

if [[ $# != 1 || ! ${1-} =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
    echo 'usage: maint/Dart/bump-version.sh X.Y.Z' >&2
    exit 2
fi

cd "$(dirname "$0")/../../langs/Dart"
version=$1
number='[0-9]+\.[0-9]+\.[0-9]+'
rows=(
    "pubspec.yaml|version: |"
    "lib/src/version.dart|const String leanfranVersion = '|';"
    "CHANGELOG.md|## |"
    "CHANGELOG.md|See the \[release notes\]\(https://github\.com/conao3/lean-leanfran/releases/tag/v$number\) of leanfran |\."
    "README.md|dart pub add leanfran:|"
    "../../docs/dart-guide.md|dart pub add leanfran:|"
)
# Check every file before the first change, so that an error leaves all of them as they are.
for row in "${rows[@]}"; do
    IFS='|' read -r file before after <<<"$row"
    if [[ $(grep -Ec "^$before$number$after\$" "$file") != 1 ]]; then
        echo "bump-version.sh: expected one release version matching ^$before$number$after\$ in $file" >&2
        exit 1
    fi
done
for row in "${rows[@]}"; do
    IFS='|' read -r file before after <<<"$row"
    sed -E -i.bak "\\@^$before$number$after\$@s@$number@$version@g" "$file"
    rm -- "$file.bak"
done
