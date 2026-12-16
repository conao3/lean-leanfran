#!/usr/bin/env bash
set -euo pipefail

if [[ $# != 1 || ! ${1-} =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
    echo 'usage: maint/Java/bump-version.sh X.Y.Z' >&2
    exit 2
fi

cd "$(dirname "$0")/../../langs/Java"
pattern='^  <version>[0-9]+\.[0-9]+\.[0-9]+</version>$'
if [[ $(grep -Ec "$pattern" pom.xml) != 1 ]]; then
    echo 'bump-version.sh: expected one release version declaration in pom.xml' >&2
    exit 1
fi
sed -E -i.bak "s@$pattern@  <version>$1</version>@" pom.xml
rm -- pom.xml.bak

api=src/main/java/io/github/conao3/leanfran/Lean.java
pattern='^    public static final String VERSION = "[0-9]+\.[0-9]+\.[0-9]+";$'
if [[ $(grep -Ec "$pattern" "$api") != 1 ]]; then
    echo 'bump-version.sh: expected one release version declaration in Lean.java' >&2
    exit 1
fi
sed -E -i.bak "s@$pattern@    public static final String VERSION = \"$1\";@" "$api"
rm -- "$api.bak"
