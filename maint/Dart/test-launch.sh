#!/usr/bin/env bash
# Check how leanfran finds and starts the Dart package, and that this leaves no file in the package:
# test-launch.sh [<path to leanfran>]
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
leanfran=$(realpath "${1:-$root/.lake/build/bin/leanfran}")
version=$(sed -n "s/^const String leanfranVersion = '\(.*\)';/\1/p" "$root/langs/Dart/lib/src/version.dart")
work=$(realpath "$(mktemp -d)")
trap 'chmod -R u+w "$work"; rm -rf "$work"' EXIT
export HOME=$work/home PUB_CACHE=$work/pub-cache
mkdir -p "$HOME" "$PUB_CACHE"
unset LEANFRAN_DART_CLI LEANFRAN_AUTO_SYNC
cd "$work"

fail() {
    printf 'test-launch.sh: %s\n' "$*" >&2
    cat "$work/out" "$work/err" >&2
    exit 1
}
touch out err

# The message of a rejected block says which package runs.
copy() {
    mkdir -p "$1"
    (cd "$root/langs/Dart" && tar -cf - bin lib pubspec.yaml) | tar -xf - -C "$1"
    sed -i "s|a Lean block has no argument|$2: no argument|" "$1/lib/src/cli/scan.dart"
}
copy "$work/my package" pub
copy "$work/env" env
copy "$work/config" config
copy "$work/old" old
sed -i "s/^const String leanfranVersion = .*/const String leanfranVersion = '0.0.1';/" "$work/old/lib/src/version.dart"
chmod -R a-w "$work/my package" "$work/env" "$work/config" "$work/old"
packages() { (cd "$work" && find 'my package' env config old -printf '%p %s %T@\n' | sort); }
packages >before

# project <directory> <path of the package or nothing> <lines of the pubspec>
project() {
    mkdir -p "$1/lib"
    {
        printf 'name: app\nenvironment:\n  sdk: ^3.14.3\n%s\n' "${3:-}"
        if [[ -n $2 ]]; then printf 'dependencies:\n  leanfran:\n    path: "%s"\n' "$2"; fi
    } >"$1/pubspec.yaml"
    printf '[embed.dart]\n' >"$1/leanfran.toml"
    printf "import 'package:leanfran/leanfran.dart';\n\nconst a = LeanBlock('a', '', other: 1);\n" >"$1/lib/a.dart"
}
get() { (cd "$1" && dart --suppress-analytics pub get --offline) >out 2>err || fail "pub get in $1"; }
# expect <status> <text> <leanfran arguments>
expect() {
    local expected=$1 text=$2 status=0
    shift 2
    "$leanfran" --lang dart "$@" >"$work/out" 2>"$work/err" || status=$?
    [[ $status == "$expected" ]] || fail "$*: expected status $expected, found $status"
    [[ -z $text ]] || grep -Fq -- "$text" "$work/err" || fail "$*: no message: $text"
}
runs() { expect 254 "$1: no argument other" status --dir "$2"; }

# The configuration that pub writes, with a relative and an absolute path that has a space.
project 'a project' '../my package'
get 'a project'
grep -Fq '"rootUri": "../../my%20package"' 'a project/.dart_tool/package_config.json' || fail 'the relative URI'
runs pub 'a project'
project absolute "$work/my package"
get absolute
grep -Fq "\"rootUri\": \"file://$work/my%20package\"" absolute/.dart_tool/package_config.json || fail 'the file URI'
runs pub absolute
(cd absolute/lib && runs pub .)
(cd / && runs pub "$work/absolute")

# The packages of a workspace share the configuration of its root.
mkdir -p workspace/packages
printf 'name: root\nenvironment:\n  sdk: ^3.14.3\nworkspace:\n  - packages/app\n' >workspace/pubspec.yaml
project workspace/packages/app '../../../my package' 'resolution: workspace'
get workspace
[[ ! -e workspace/packages/app/.dart_tool/package_config.json ]] || fail 'the package has a configuration of its own'
runs pub workspace/packages/app

# A scan path can belong to another package below the project.
project nested ''
project nested/tool/app '../../../my package'
rm nested/tool/app/leanfran.toml nested/lib/a.dart
get nested/tool/app
printf '[embed.dart]\npaths = ["tool/app/lib"]\n' >nested/leanfran.toml
runs pub nested
get nested
runs pub nested

# The order: the environment, the settings, and then pub.
printf '[embed.dart]\ncli = "../config/bin/leanfran.dart"\n' >absolute/leanfran.toml
runs config absolute
LEANFRAN_DART_CLI=env/bin/leanfran.dart runs env absolute
(cd absolute && LEANFRAN_DART_CLI=../env/bin/leanfran.dart runs env .)
LEANFRAN_DART_CLI=$work/env/bin/leanfran.dart runs env absolute
LEANFRAN_DART_CLI='' runs config absolute

# An explicit path that has no such file never falls back.
LEANFRAN_DART_CLI=missing.dart expect 255 "no file $work/missing.dart" status --dir absolute
LEANFRAN_DART_CLI=env expect 255 "no file $work/env" status --dir absolute
LEANFRAN_DART_CLI=absolute/lib/a.dart expect 255 "could not run $work/absolute/lib/a.dart with dart" status --dir absolute
for value in ../missing.dart ../config; do
    printf '[embed.dart]\ncli = "%s"\n' "$value" >absolute/leanfran.toml
    expect 255 "no file $work/absolute/$value" status --dir absolute
done
printf '[embed.dart]\ncli = ""\n' >absolute/leanfran.toml
expect 255 '[embed.dart] cli is empty' status --dir absolute

# Another release of the package.
mismatch="the Dart package leanfran 0.0.1 is installed, but this compiler is $version"
LEANFRAN_DART_CLI=old/bin/leanfran.dart expect 255 "$mismatch" status --dir absolute
project outdated ../old
get outdated
expect 255 "$mismatch" sync --dir outdated

# No package at all.
project none ''
expect 255 "no .dart_tool/package_config.json in $work/none; run 'dart pub get'" status --dir none
get none
expect 255 "has no package leanfran; run 'dart pub add leanfran:$version'" status --dir none
printf '{' >none/.dart_tool/package_config.json
expect 255 'could not read' status --dir none
for config in '' '"configVersion": 1, ' '"configVersion": 3, ' '"configVersion": "2", ' '"configVersion": 2.5, '; do
    printf '{%s"packages": [{"name": "leanfran", "rootUri": "file://%s"}]}' "$config" "$work/env" >none/.dart_tool/package_config.json
    expect 255 "could not read $work/none/.dart_tool/package_config.json: configVersion is not 2; run 'dart pub get'" status --dir none
done
printf '{"configVersion": 2, "packages": [{"name": "leanfran", "rootUri": "file://%s"}]}' "$work/env" >none/.dart_tool/package_config.json
runs env none

# sync, check and status add no file to the package, and none of pub to the project.
printf "import 'package:leanfran/leanfran.dart';\n\nconst a = LeanBlock('a', 'def one : Nat := 1');\n" >'a project/lib/a.dart'
rm 'a project/pubspec.lock'
for command in sync check status; do expect 0 '' "$command" --dir 'a project'; done
[[ ! -e 'a project/pubspec.lock' ]] || fail 'leanfran ran pub'
LEANFRAN_DART_CLI="$work/my package/bin/leanfran.dart"
export LEANFRAN_DART_CLI
rm -r 'a project/.dart_tool'
expect 0 '' sync --dir 'a project'
[[ ! -e 'a project/.dart_tool' && ! -e 'a project/pubspec.lock' ]] || fail 'the start of the script wrote a file of pub'
packages | diff before - >&2 || fail 'the packages changed'
echo 'test-launch.sh: passed'
