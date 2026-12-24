#!/usr/bin/env bash
# Checks which leanfran-zig the compiler starts, and the check of the Lean blocks in a build.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
zig=$root/langs/Zig
compiler=$root/.lake/build/bin/leanfran
export ZIG_GLOBAL_CACHE_DIR=${ZIG_GLOBAL_CACHE_DIR:-$zig/test-out/zig-global-cache}
mkdir -p "$ZIG_GLOBAL_CACHE_DIR"
unset LEANFRAN_ZIG_CLI LEANFRAN_CLI LEANFRAN_AUTO_SYNC LEANFRAN_SYNC_MODELS
work=$(cd "$(mktemp -d)" && pwd -P)
trap 'rm -rf "$work"' EXIT
app="$work/unsynced app"
sample=$zig/samples/embed-range
mkdir -p "$app/src/deep"
cp "$sample/src/main.zig" "$app/src/"
cp "$sample/build.zig" "$sample/leanfran.toml" "$app/"
package=$(python3 -c 'import os, sys; print(os.path.relpath(*map(os.path.realpath, sys.argv[1:])))' "$zig" "$app")
sed "s|\.path = \"../..\"|.path = \"$package\"|" "$sample/build.zig.zon" >"$app/build.zig.zon"
cd "$work"

fail() {
    printf 'test-launch.sh: %s\n' "$1" >&2
    cat out err >&2
    exit 1
}

status() { "$compiler" --lang zig status --dir "$app/src/deep"; }
expect_environment() {
    local rc=0
    status >out 2>err || rc=$?
    [[ $rc == 255 && ! -s out ]] || fail "expected exit code 255, got $rc"
    grep -F "$1" err || fail "no message '$1'"
    # A program that was chosen has no substitute.
    if grep -Fq 'building leanfran-zig' err; then fail 'a wrong setting builds leanfran-zig'; fi
}

printf '#!/bin/sh\necho 0.0.0\n' >"wrong version"
printf '#!/bin/sh\nexit 3\n' >"failing"
chmod +x "wrong version" failing
mkdir "$app/tools"
cp "wrong version" "$app/tools/"

LEANFRAN_ZIG_CLI="$work/missing" expect_environment "no file $work/missing; set LEANFRAN_ZIG_CLI"
LEANFRAN_ZIG_CLI=no-such-leanfran-zig expect_environment 'set LEANFRAN_ZIG_CLI'
LEANFRAN_ZIG_CLI="$work/failing" expect_environment 'exit code 3'
# A relative path starts in the current directory.
LEANFRAN_ZIG_CLI="./wrong version" expect_environment 'leanfran-zig 0.0.0 is installed'

cp "$app/leanfran.toml" leanfran.toml.saved
printf 'cli = "tools/missing"\n' >>"$app/leanfran.toml"
expect_environment "no file $app/tools/missing; set [embed.zig] cli"
cp leanfran.toml.saved "$app/leanfran.toml"
printf 'cli = "tools/wrong version"\n' >>"$app/leanfran.toml"
expect_environment 'leanfran-zig 0.0.0 is installed'
# The variable comes before the file, and an empty variable counts as none.
LEANFRAN_ZIG_CLI="" expect_environment 'leanfran-zig 0.0.0 is installed'
rc=0
LEANFRAN_ZIG_CLI="$zig/test-out/leanfran-zig" status >out 2>err || rc=$?
[[ $rc == 1 ]] && grep -Fxq 'src/range_check: stale' out || fail 'status with LEANFRAN_ZIG_CLI'
cp "$zig/test-out/leanfran-zig" "$app/tools/leanfran-zig"
cp leanfran.toml.saved "$app/leanfran.toml"
printf 'cli = "tools/leanfran-zig"\n' >>"$app/leanfran.toml"
rc=0
status >out 2>err || rc=$?
[[ $rc == 1 ]] && grep -Fxq 'src/range_check: stale' out || fail 'status with [embed.zig] cli'
cp leanfran.toml.saved "$app/leanfran.toml"
rm -r "$app/tools"

# Without a setting, the project builds the program, although its generated code is missing.
[[ ! -e $app/.leanfran/zig/bin ]] || fail 'a build without a need'
(cd "$app/src/deep" && "$compiler" --lang zig sync) >out 2>err || fail 'sync of a new project'
[[ $(grep -Fxc 'leanfran: building leanfran-zig...' err) == 1 ]] || fail 'expected one build of leanfran-zig'
[[ -x $app/.leanfran/zig/bin/leanfran-zig && -s $app/src/_lean/range_check.zig ]] || fail 'sync without a result'
status >out 2>err || fail 'status after a sync'
if grep -Fq 'building leanfran-zig' err; then fail 'leanfran-zig is built again'; fi
# An installed program of another release is replaced.
cp "wrong version" replacement
mv replacement "$app/.leanfran/zig/bin/leanfran-zig"
status >out 2>err || fail 'status after an upgrade'
grep -Fxq 'leanfran: building leanfran-zig...' err || fail 'leanfran-zig of another release is used'

# A build that fails names the settings.
mv "$app/build.zig" build.zig.saved
printf 'pub fn build(_: *@import("std").Build) void {}\n' >"$app/build.zig"
mv "$app/.leanfran/zig/bin" bin.saved
rc=0
status >out 2>err || rc=$?
[[ $rc == 255 ]] || fail 'status without the step leanfran-cli'
for text in 'zig build leanfran-cli' LEANFRAN_ZIG_CLI '[embed.zig] cli'; do
    grep -Fq "$text" err || fail "the message of a failed build has no $text"
done
mv build.zig.saved "$app/build.zig"
mv bin.saved "$app/.leanfran/zig/bin"

# A build checks the blocks, and the program runs without its source.
cd "$app"
zig build --prefix "$work/installed" >"$work/out" 2>"$work/err" || { cd "$work"; fail 'zig build'; }
"$work/installed/bin/embed-range" | grep -Fx 'range passed'
sed -i.bak 's/n <= 20/20 >= n/' src/main.zig
rm src/main.zig.bak
cd "$work"
if (cd "$app" && zig build run) >out 2>err; then fail 'a build with an edited block'; fi
grep -Fq "leanfran: the Lean block src/range_check is out of date; run 'leanfran --lang zig sync'" err ||
    fail 'the message of an edited block'
cat >"test compiler" <<'SCRIPT'
#!/usr/bin/env bash
set -eu
[[ $LEANFRAN_SYNC_MODELS == 0 && $LEANFRAN_AUTO_SYNC == 0 ]]
[[ $# == 5 && $1 == --lang && $2 == zig && $3 == sync && $4 == --dir && $5 -ef "$EXPECTED_DIR" ]]
echo sync >>"$EXPECTED_DIR/calls"
exec "$REAL_COMPILER" "$@"
SCRIPT
chmod +x "test compiler"
(cd "$app" && EXPECTED_DIR=$app REAL_COMPILER=$compiler LEANFRAN_AUTO_SYNC=1 LEANFRAN_CLI="$work/test compiler" \
    zig build run) >out 2>err || fail 'a build with LEANFRAN_AUTO_SYNC=1'
grep -Fxq 'range passed' out || fail 'the program after an automatic sync'
[[ $(cat "$app/calls") == sync ]] || fail 'expected one automatic sync'

# The generated code imports the source by its name, so a source with another name makes it stale.
cd "$app"
sed -i.bak 's|src/main\.zig|src/renamed.zig|' build.zig
rm build.zig.bak
mv src/main.zig src/renamed.zig
cd "$work"
if (cd "$app" && zig build run) >out 2>err; then fail 'a build with a renamed source'; fi
grep -Fq "leanfran: the Lean block src/range_check is out of date; run 'leanfran --lang zig sync'" err ||
    fail 'the message of a renamed source'
(cd "$app" && EXPECTED_DIR=$app REAL_COMPILER=$compiler LEANFRAN_AUTO_SYNC=1 LEANFRAN_CLI="$work/test compiler" \
    zig build run) >out 2>err || fail 'a build of a renamed source with LEANFRAN_AUTO_SYNC=1'
grep -Fxq 'range passed' out || fail 'the program of a renamed source'
[[ $(grep -c sync "$app/calls") == 2 ]] || fail 'expected another automatic sync'
echo 'test-launch.sh: passed'
