#!/usr/bin/env bash
# Check maint/check-all.sh without a build and without a network: the table of the units, the options, the worktrees,
# the cores, the two locks, the outputs, a failure and an interruption. The runs use a new repository, where stand-ins
# for `nix` and `make` record how they are called.
set -euo pipefail

here=$(cd "$(dirname "$0")" && pwd)
if ((BASH_VERSINFO[0] * 100 + BASH_VERSINFO[1] < 501)) || ! command -v flock >/dev/null; then
    echo 'test-check-all.sh: Bash 5.1 and flock are required' >&2
    exit 1
fi
work=$(mktemp -d)
trap 'chmod -R u+w "$work"; rm -rf "$work"' EXIT
cd "$work"

fail() {
    echo "test-check-all.sh: $*" >&2
    cat out err >&2
    exit 1
}
# expect <status> <argument>...
run=$here/check-all.sh
expect() {
    local expected=$1 status=0
    shift
    bash "$run" "$@" >out 2>err || status=$?
    [[ $status == "$expected" ]] || fail "$*: expected status $expected, found $status"
}
units() { cut -d ' ' -f 1 out | paste -sd ' ' -; }

# The options
expect 2 --unknown
expect 2 --jobs
expect 2 --jobs 0
expect 2 --jobs=x
expect 2 --only
expect 2 --only ''
expect 2 --only elisp,no-such-unit
grep -Fq "no unit 'no-such-unit'" err || fail 'no message for an unknown unit'
expect 0 --list --only ruby,elisp --only=go
[[ $(units) == 'go ruby elisp' ]] || fail 'the units are not in the order of the table'
expect 0 --dry-run --jobs=2 --only ruby,elisp,go
[[ $(units) == 'check-all.sh: go ruby elisp' ]] || fail 'the longest unit is not the first one'
grep -Eq '^go +2 cores ' out || fail 'a unit takes more cores than --jobs'

# The table has every directory and every shell of maint/targets, and the flag `timing` where a script measures time.
expect 0 --list
[[ -z $(units | tr ' ' '\n' | sort | uniq -d) ]] || fail 'two units have the same name'
for file in "$here"/targets/[!_]*.toml; do
    id=$(sed -n 's/^id = "\(.*\)"$/\1/p' "$file")
    dir=$(sed -n 's/^dir = "\(.*\)"$/\1/p' "$file")
    if grep -Eq "make check BACKENDS=$dir\$|make test-$id(-browser)?( |\$)" out; then continue; fi
    grep -q " -C langs/$dir " out || fail "no unit checks $dir"
    for shell in $(sed -n 's/^shells = \[\(.*\)\]$/\1/p' "$file" | tr -d '",'); do
        grep -Eq "nix develop \\.#$shell -c make -C langs/$dir " out || fail "no unit checks $dir in the shell $shell"
    done
done
for script in "$here"/*/test-complexity.sh "$here"/*/test-*cost.sh "$here/C/test-random.sh"; do
    [[ -f $script ]] || continue
    dir=$(basename "$(dirname "$script")")
    grep -E "BACKENDS=$dir\$|make -C langs/$dir check(-secondary|-integration test-generate)?\$" out >rows || fail "no unit runs $script"
    if grep -v ' timing ' rows; then fail "a unit that runs $script has no flag timing"; fi
done

# A repository with the script, a change that is not committed, and a new file
repo=$work/repo
mkdir -p "$repo/maint/Go" "$repo/.lake/build" "$repo/.lake/check" bin state
cp "$run" "$repo/maint/"
run=$repo/maint/check-all.sh
echo compiler >"$repo/.lake/build/leanfran"
echo /.lake/ >"$repo/.gitignore"
echo committed >"$repo/file"
echo removed >"$repo/removed"
# A script that measures time: `complexity <unit>` in the record means that it runs.
cat >"$repo/maint/Go/test-complexity.sh" <<'EOF'
#!/usr/bin/env bash
mkdir "$STATE/timing" || { echo overlap >>"$STATE/failures"; exit 1; }
sleep 0.3
rmdir "$STATE/timing"
echo timing >>"$STATE/timings"
EOF
chmod +x "$repo/maint/Go/test-complexity.sh"
git -C "$repo" init -q
git -C "$repo" add -A
git -C "$repo" -c user.name=test -c user.email=test@localhost -c commit.gpgsign=false -c core.hooksPath=/dev/null commit -qm test
echo changed >"$repo/file"
echo new >"$repo/new file"
rm "$repo/removed"

# `nix develop <shell> -c <command>` runs the command, and `make` is a unit. STATE has the records.
cat >bin/nix <<'EOF'
#!/usr/bin/env bash
[[ $1 == develop && $3 == -c ]] || exit 9
echo "$2 ${*:4}" >>"$STATE/nix"
exec "${@:4}"
EOF
cat >bin/lake <<'EOF'
#!/usr/bin/env bash
echo "$PWD" >>"$STATE/lake"
if [[ -n ${EDIT:-} ]]; then echo edited >>file; fi
[[ -z ${BREAK_BUILD:-} ]]
EOF
cat >bin/make <<'EOF'
#!/usr/bin/env bash
[[ $* =~ (BACKENDS=|langs/)([A-Za-z]+) ]]
unit=${BASH_REMATCH[2]}
echo "$unit JOBS=$JOBS built=${LEANFRAN_COMPILER_BUILT:-} cache=$LEANFRAN_CACHE_DIR flags=${MAKEFLAGS:-}" >>"$STATE/make"
{ echo "$PWD"; git rev-parse HEAD; git status --porcelain; cat file 'new file' .lake/build/leanfran; ls removed 2>&1; } >"$STATE/tree.$$"
mkdir "$STATE/running.$$"
cat <(for d in "$STATE"/running.*; do echo; done) | wc -l >>"$STATE/counts"
case $unit in
    PHP | Clojure*) mkdir "$STATE/heavy" || echo overlap >>"$STATE/failures" ;;
esac
if [[ -n ${TIMING:-} ]]; then maint/Go/test-complexity.sh || exit 1; fi
if [[ -n ${HANG:-} ]]; then
    sleep 60 &
    echo $! >"$STATE/child.$$"
    wait
fi
sleep 0.4
# A directory that nobody can write, and an output of the unit
mkdir -p test-out/locked/inner
chmod a-w test-out/locked
echo "output of $unit"
rmdir "$STATE/heavy" 2>/dev/null
rmdir "$STATE/running.$$"
[[ $unit != "${FAIL:-}" ]] || exit 7
EOF
chmod +x bin/*
export PATH="$work/bin:$PATH" STATE=$work/state
export LEANFRAN_HEAVY_LOCK=$work/heavy.lock LEANFRAN_TIMING_LOCK=$work/timing.lock
unset LEANFRAN_CACHE_DIR EDIT BREAK_BUILD HANG TIMING FAIL
reset() { rm -rf "$STATE"; mkdir "$STATE"; }
# clean: the run has left no worktree and no change in the repository.
clean() {
    [[ $(git -C "$repo" worktree list | wc -l) == 1 ]] || fail "$1 left a worktree"
    [[ -z $(find "$repo/.lake" -maxdepth 1 -name 'check-all.*') ]] || fail "$1 left files"
    [[ $(git -C "$repo" status --porcelain) == $' M file\n D removed\n?? "new file"' ]] || fail "$1 changed the repository"
}

# --list and --dry-run run nothing.
reset
expect 0 --dry-run
[[ -z $(ls "$STATE") ]] || fail '--dry-run ran a command'
clean --dry-run

# The state of a worktree, the environment, the order of the outputs and a failure
reset
status=0
FAIL=Ruby MAKEFLAGS=-j9 JOBS=9 bash "$run" --jobs 8 --only dart,rust,ruby >out 2>err || status=$?
[[ $status == 1 ]] || fail "a failed unit: expected status 1, found $status"
[[ $(grep '^output of' out | paste -sd ' ' -) == 'output of Rust output of Ruby output of Dart' ]] ||
    fail 'the outputs are not in the order of the table'
grep -Eq '^failed +[0-9]+s  ruby \(status 7\)$' out || fail 'no status of the failed unit'
[[ $(grep -c '^passed ' out) == 2 ]] || fail 'a failure stopped another unit'
[[ $(wc -l <"$STATE/lake") == 1 ]] || fail 'the compiler was not built once'
grep -Fxq "Ruby JOBS=2 built=1 cache=$repo/.lake/leanfran-cache flags=" "$STATE/make" || fail 'the environment of a unit'
grep -q '^Rust JOBS=4 ' "$STATE/make" || fail 'JOBS is not the number of cores of the unit'
for file in "$STATE"/tree.*; do
    [[ $(head -n 1 "$file") == "$repo/.lake/check-all."*/* ]] || fail 'a unit ran outside a worktree'
    [[ $(sed -n '3,$p' "$file") == $'changed\nnew\ncompiler\nls: '*removed* ]] ||
        { cat "$file" >&2; fail 'a worktree has another state than the working tree'; }
done
[[ $(cut -d / -f 1- "$STATE"/tree.* | grep -c "^$repo/") == 3 && $(head -qn 1 "$STATE"/tree.* | sort -u | wc -l) == 3 ]] ||
    fail 'two units share a worktree'
clean 'a failed run'

# The number of cores: two units of four cores do not fit in six.
reset
expect 0 --jobs 6 --only rust,typescript,python
[[ $(sort -n "$STATE/counts" | tail -n 1 | tr -d ' ') == 1 ]] || fail 'the units took more cores than --jobs'
reset
expect 0 --jobs 8 --only rust,typescript
[[ $(sort -n "$STATE/counts" | tail -n 1 | tr -d ' ') == 2 ]] || fail 'the units did not run at the same time'

# The locks: more memory gives more slots, so this check needs a computer with one.
memory=$(sed -n 's/^MemTotal: *\([0-9]*\) kB$/\1/p' /proc/meminfo 2>/dev/null || true)
reset
TIMING=1 expect 0 --jobs 64 --only go,java,swift
[[ ! -e $STATE/failures && $(wc -l <"$STATE/timings") == 3 ]] || fail 'two scripts measured time at once'
if ((${memory:-0} < 64000000)); then
    reset
    expect 0 --jobs 64 --only clojure,clojure21,php
    [[ ! -e $STATE/failures ]] || fail 'two units with the flag heavy ran at once'
    # Another run holds the lock.
    reset
    flock "$LEANFRAN_HEAVY_LOCK.1" sleep 2 &
    sleep 0.3
    expect 0 --jobs 8 --only php,rust
    grep -B 9 '^check-all.sh: started php' err | grep -q '^check-all.sh: finished rust' || fail 'php did not wait for the lock'
    wait
fi

# A build that fails or a file that changes during it starts no unit.
reset
BREAK_BUILD=1 expect 1 --only rust
grep -Fq 'the build of the compiler failed' err || fail 'no message for a failed build'
[[ ! -e $STATE/make ]] || fail 'a unit ran after a failed build'
clean 'a failed build'
EDIT=1 expect 1 --only rust
grep -Fq 'the working tree changed' err || fail 'no message for a change during the build'
echo changed >"$repo/file"
clean 'a change during the build'

# An interruption stops the units and their children, and removes the worktrees.
reset
HANG=1 bash "$run" --jobs 8 --only rust,php >out 2>err &
pid=$!
for _ in $(seq 100); do
    if [[ $(cat "$STATE"/child.* 2>/dev/null | wc -l) == 2 ]]; then break; fi
    sleep 0.1
done
mapfile -t children < <(cat "$STATE"/child.*)
[[ ${#children[@]} == 2 ]] || fail 'the units did not start'
kill -TERM "$pid"
status=0
wait "$pid" || status=$?
[[ $status == 143 ]] || fail "expected status 143 after TERM, found $status"
for child in "${children[@]}"; do
    for _ in $(seq 50); do
        if [[ $(ps -p "$child" -o state= 2>/dev/null || true) == [!Z]* ]]; then sleep 0.05; else continue 2; fi
    done
    fail 'a child of a unit still runs'
done
clean 'an interruption'
flock --nonblock "$LEANFRAN_HEAVY_LOCK.1" true || fail 'an interruption left a lock'

echo 'test-check-all.sh: options, table, worktrees, cores, locks, failures and interruption passed'
