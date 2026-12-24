#!/usr/bin/env bash
# Collect the files of the pub package and check them: build-package.sh <new or empty directory>
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
out=${1:?usage: maint/Dart/build-package.sh <new or empty directory>}

fail() {
    echo "build-package.sh: $*" >&2
    exit 1
}
if [[ -e $out ]]; then
    [[ -d $out && -z $(ls -A "$out") ]] || fail "$out is not an empty directory"
fi
mkdir -p "$out"
out=$(cd "$out" && pwd)
# Inside a repository, pub leaves out the files that .gitignore names.
[[ $out/ != "$root"/* ]] || fail "$out is inside the repository"

cd "$root/langs/Dart"
# -L copies the content of a link, which the archive of pub could not hold.
cp -RL pubspec.yaml README.md CHANGELOG.md "$root/LICENSE" lib bin lean "$out/"

for file in LICENSE README.md CHANGELOG.md lean/LeanDartLib/Dart.lean bin/leanfran.dart lib/leanfran.dart lib/rt.dart; do
    [[ -f $out/$file && -s $out/$file ]] || fail "the package has no $file"
done
cmp "$root/LICENSE" "$out/LICENSE"
links=$(find "$out" -type l)
[[ -z $links ]] || fail "the package has a symbolic link: $links"
# The package works without a resolution of its dependencies, and its script is not an executable of pub.
if grep -En '^["'\'']?(dependencies|dev_dependencies|dependency_overrides|executables|publish_to)["'\'']?[[:space:]]*:' "$out/pubspec.yaml" >&2; then
    fail 'pubspec.yaml has a key that the package cannot have'
fi

only() { sed -En "s/^$1([0-9]+\.[0-9]+\.[0-9]+)$2\$/\1/p" "$out/$3"; }
version=$(only 'version: ' '' pubspec.yaml)
[[ $version =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]] || fail 'no release version in pubspec.yaml'
[[ $(only "const String leanfranVersion = '" "';" lib/src/version.dart) == "$version" ]] ||
    fail "lib/src/version.dart has another version than $version"
grep -Fxq "## $version" "$out/CHANGELOG.md" || fail "CHANGELOG.md has no section $version"
