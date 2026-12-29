#!/usr/bin/env bash
# Run the checks of CI on one computer, several at a time:
# check-all.sh [--jobs <cores>] [--only <unit>[,<unit>...]] [--list] [--dry-run]
#   --jobs     the number of cores to use (all of them by default)
#   --only     run these units, instead of all of them
#   --list     print the units and stop
#   --dry-run  print the order of the starts and the commands and stop
#
# A unit is one row of the table below. It runs in a Git worktree of its own below .lake/, at a commit that no branch
# has and that holds the working tree with its changes and new files, so the checkout is free for other work. The
# compiler is built once in .lake/build of the checkout, and each worktree starts from a copy. The worktrees are
# removed when their unit ends, and when the script stops.
#
# A unit takes as many cores as the table says, which it reads in JOBS, and starts when so many are free. The longest
# units start first. Two locks, whose paths a variable can replace, hold for all runs of the script on the computer:
#   LEANFRAN_HEAVY_LOCK   the units with the flag `heavy`, which need much memory: one at a time for each 32 GB of memory
#   LEANFRAN_TIMING_LOCK  the scripts that measure time, in the units with the flag `timing`: one at a time
# The outputs follow at the end, in the order of the table. The status is 1 when a unit fails.
set -euo pipefail

# <unit>|<cores>|<seconds on a runner of CI>|<flags>|<command>
# The flag `source` marks the units that do not read .lake/build. maint/test-check-all.sh compares the table with
# maint/targets.
units=(
    'maint|1|25|source|bash maint/test-ci-backends.sh && python3 maint/targets.py check && bash maint/test-make-targets.sh && bash maint/test-run-parallel.sh && bash maint/test-check-all.sh && bash maint/check-version.sh && bash maint/test-push-release.sh && python3 maint/check-docs.py && python3 maint/check-actions.py && bash maint/test-release-run.sh'
    'nix-package|4|843|source|maint/check-compiler-integration.sh --skip-embed'
    'c-nix-install|4|329|source|nix develop .#c -c maint/C/test-publish.sh --via nix'
    'embed|4|300||nix develop .#compiler -c bash maint/test-embed.sh'
    'rust|4|462||make check BACKENDS=Rust'
    'python|4|456||make check BACKENDS=Python'
    'typescript|4|389||make check BACKENDS=TypeScript'
    'clojure|4|311|heavy|nix develop .#clojure -c make -C langs/Clojure check-core'
    'clojure-verification|4|538|heavy|nix develop .#clojure -c make -C langs/Clojure check-verify'
    'clojure21|4|397|heavy|nix develop .#clojure21 -c make -C langs/Clojure check-secondary-core'
    'clojure21-verification|4|336|heavy|nix develop .#clojure21 -c make -C langs/Clojure check-secondary-verify'
    'php|4|533|heavy timing|make check BACKENDS=PHP'
    'go|4|569|timing|make check BACKENDS=Go'
    'c-models|4|262||nix develop .#c -c make -C langs/C check-models && nix develop .#c -c env LEANFRAN_PUBLISH_SEED=.lake/build maint/C/test-publish.sh --via lake'
    'c-verification|4|267||nix develop .#c -c make -C langs/C check-verify'
    'c-integration|4|330|timing|nix develop .#c -c make -C langs/C check-integration test-generate'
    'wasm|2|125||nix develop .#wasm -c make test-wasm-browser CHROMIUM="${CHROMIUM:-google-chrome}"'
    'java|4|370|timing|make check BACKENDS=Java'
    'ruby|2|166|timing|make check BACKENDS=Ruby'
    'swift|4|448|timing|make check BACKENDS=Swift'
    'csharp|4|426|timing|make check BACKENDS=CSharp'
    'verilog|2|228||make test-verilog'
    'elixir|4|268|timing|nix develop .#elixir -c make -C langs/Elixir check'
    'elixir120|4|204|timing|nix develop .#elixir120 -c make -C langs/Elixir check-secondary'
    'kotlin|3|642|timing|nix develop .#kotlin -c make -C langs/Kotlin check'
    'kotlin25|3|380|timing|nix develop .#kotlin25 -c make -C langs/Kotlin check-secondary'
    'sql|2|190||make test-sql'
    'dart|4|334|timing|make check BACKENDS=Dart'
    'zig|4|374|timing|make check BACKENDS=Zig'
    'cpp|4|351||nix develop .#cpp -c make -C langs/Cpp check-runtime'
    'cpp-verification|4|580||nix develop .#cpp -c make -C langs/Cpp check-verify-suite'
    'cpp14|4|249||nix develop .#cpp14 -c make -C langs/Cpp check-secondary-runtime'
    'cpp14-verification|4|440||nix develop .#cpp14 -c make -C langs/Cpp check-secondary-verify'
    'elisp|1|57||nix develop .#elisp -c make -C langs/Elisp check'
    'dynamodb|2|120||make test-dynamodb'
)

usage() {
    echo 'usage: maint/check-all.sh [--jobs <cores>] [--only <unit>[,<unit>...]] [--list] [--dry-run]' >&2
    exit 2
}
stop() {
    echo "check-all.sh: $*" >&2
    exit "${status:-2}"
}
if ((BASH_VERSINFO[0] * 100 + BASH_VERSINFO[1] < 501)); then stop 'Bash 5.1 or later is required'; fi

jobs=$(nproc)
mode=run
only=
while [[ $# -gt 0 ]]; do
    case $1 in
        --jobs) [[ $# -gt 1 ]] || usage; jobs=$2; shift ;;
        --jobs=*) jobs=${1#--jobs=} ;;
        --only) [[ $# -gt 1 ]] || usage; only+=,$2; shift ;;
        --only=*) only+=,${1#--only=} ;;
        --list) mode=list ;;
        --dry-run) mode=dry-run ;;
        *) usage ;;
    esac
    shift
done
[[ $jobs =~ ^[1-9][0-9]*$ ]] || stop "the number of cores must be a positive integer, found '$jobs'"

declare -A cores=() seconds=() flags=() command=()
names=()
for row in "${units[@]}"; do
    IFS='|' read -r name unit_cores unit_seconds unit_flags unit_command <<<"$row"
    names+=("$name")
    cores[$name]=$((unit_cores < jobs ? unit_cores : jobs))
    seconds[$name]=$unit_seconds
    flags[$name]=" $unit_flags "
    command[$name]=$unit_command
done

# selected: the units of --only in the order of the table. pending: the same units, the longest first.
selected=()
if [[ -n $only ]]; then
    IFS=, read -ra wanted <<<"${only#,}"
    for name in ${wanted[@]+"${wanted[@]}"}; do
        [[ -n $name && -n ${command[$name]:-} ]] || stop "no unit '$name'; --list prints the units"
    done
    for name in "${names[@]}"; do
        if [[ ",$only," == *",$name,"* ]]; then selected+=("$name"); fi
    done
    [[ ${#selected[@]} -gt 0 ]] || usage
else
    selected=("${names[@]}")
fi
mapfile -t pending < <(for name in "${selected[@]}"; do echo "${seconds[$name]} $name"; done | sort -s -k1,1nr | cut -d ' ' -f 2)

show() {
    local name
    for name; do
        printf '%-24s %2d cores  ~%4ds %-14s %s\n' "$name" "${cores[$name]}" "${seconds[$name]}" "${flags[$name]}" "${command[$name]}"
    done
}
case $mode in
    list) show "${selected[@]}"; exit ;;
    dry-run)
        echo "check-all.sh: ${#pending[@]} units on $jobs cores, in the order of their starts:"
        show "${pending[@]}"
        exit
        ;;
esac

status=1
flock=$(command -v flock) || stop 'flock is not on PATH'
root=$(cd "$(dirname "$0")/.." && pwd -P)
cd "$root"
export LEANFRAN_HEAVY_LOCK=${LEANFRAN_HEAVY_LOCK:-/tmp/leanfran-$UID-heavy.lock}
export LEANFRAN_TIMING_LOCK=${LEANFRAN_TIMING_LOCK:-/tmp/leanfran-$UID-timing.lock}
export LEANFRAN_CACHE_DIR=${LEANFRAN_CACHE_DIR:-$root/.lake/leanfran-cache}
[[ $LEANFRAN_CACHE_DIR == /* ]] || LEANFRAN_CACHE_DIR=$root/$LEANFRAN_CACHE_DIR
# The units start `make` and scripts that must not see the values of a caller.
unset JOBS MAKEFLAGS MFLAGS MAKELEVEL LEANFRAN_COMPILER_BUILT
memory=$(sed -n 's/^MemTotal: *\([0-9]*\) kB$/\1/p' /proc/meminfo 2>/dev/null || true)
heavy_slots=$((${memory:-0} / 32000000))
((heavy_slots > 0)) || heavy_slots=1

mkdir -p .lake
work=$(mktemp -d "$root/.lake/check-all.XXXXXX")
declare -A unit_of=() result=()

# remove_tree <unit>: remove its worktree. A test can leave directories that nobody can write.
remove_tree() {
    local tree=$work/$1
    [[ -e $tree ]] || return 0
    chmod -R u+w "$tree" 2>/dev/null || true
    "$flock" "$work/worktree.lock" git worktree remove --force --force "$tree" 2>/dev/null || {
        rm -rf "$tree"
        "$flock" "$work/worktree.lock" git worktree remove --force --force "$tree" 2>/dev/null || true
    }
}
# Each unit leads a process group. The scripts in it stop their own children after TERM.
cleanup() {
    local pid name
    trap '' HUP INT TERM
    for pid in "${!unit_of[@]}"; do kill -TERM -- "-$pid" 2>/dev/null || true; done
    for _ in {1..50}; do
        for pid in "${!unit_of[@]}"; do
            if kill -0 -- "-$pid" 2>/dev/null; then sleep 0.1; continue 2; fi
        done
        break
    done
    for pid in "${!unit_of[@]}"; do kill -KILL -- "-$pid" 2>/dev/null || true; done
    wait
    for name in "${selected[@]}"; do remove_tree "$name"; done
    chmod -R u+w "$work" 2>/dev/null || true
    rm -rf "$work"
}
trap cleanup EXIT
trap 'exit 129' HUP
trap 'exit 130' INT
trap 'exit 143' TERM

# snapshot: print the tree object of the working tree, with its changes and new files. The index of the checkout stays
# as it is.
snapshot() {
    local index=$work/index
    cp "$(git rev-parse --git-path index)" "$index"
    GIT_INDEX_FILE=$index git add -A
    GIT_INDEX_FILE=$index git write-tree
}
tree=$(snapshot)
commit=$(
    export GIT_AUTHOR_NAME=check-all GIT_AUTHOR_EMAIL=check-all@localhost
    export GIT_COMMITTER_NAME=check-all GIT_COMMITTER_EMAIL=check-all@localhost
    git -c commit.gpgsign=false commit-tree "$tree" -p HEAD -m 'The working tree of maint/check-all.sh'
)

build=false
for name in "${selected[@]}"; do
    if [[ ${flags[$name]} != *' source '* ]]; then build=true; fi
done
if $build; then
    nix develop .#compiler -c lake build leanfran leanfran-embed-test LeanfranTest || stop 'the build of the compiler failed'
    [[ $(snapshot) == "$tree" ]] || stop 'the working tree changed during the build of the compiler'
    # The units copy this one, so another build in the checkout does not reach them.
    cp -a --reflink=auto .lake/build "$work/lake-build"
fi

# Bash reads this file before a script of a `timing` unit. A script that measures time takes the lock until it ends. The
# names are those that maint/test-make-targets.sh keeps out of run-parallel.sh, and maint/C/test-random.sh.
cat >"$work/timing.bash" <<EOF
case \$0 in
    */test-complexity.sh | */test-*cost.sh | */C/test-random.sh)
        if [[ -z \${LEANFRAN_TIMING_HELD:-} ]]; then
            export LEANFRAN_TIMING_HELD=1
            exec {leanfran_timing_lock}>>"\$LEANFRAN_TIMING_LOCK"
            $(printf %q "$flock") "\$leanfran_timing_lock"
        fi
        ;;
esac
EOF

# run_unit <unit> [<descriptor of the lock>]: the lock ends with this process. The commands do not inherit it, since a
# server that outlives them would keep it.
run_unit() {
    local name=$1 lock=${2:-} tree=$work/$1
    "$flock" "$work/worktree.lock" git -c core.hooksPath=/dev/null worktree add --quiet --detach "$tree" "$commit" || return
    if [[ ${flags[$name]} != *' source '* ]]; then
        mkdir "$tree/.lake" && cp -a --reflink=auto "$work/lake-build" "$tree/.lake/build" || return
        export LEANFRAN_COMPILER_BUILT=1
    fi
    if [[ ${flags[$name]} == *' timing '* ]]; then export BASH_ENV=$work/timing.bash; fi
    cd "$tree" || return
    if [[ -n $lock ]]; then
        JOBS=${cores[$name]} bash -c "${command[$name]}" {lock}>&-
    else
        JOBS=${cores[$name]} bash -c "${command[$name]}"
    fi
}

# take_heavy: open a free lock of the `heavy` units in the descriptor $lock, or return 1.
take_heavy() {
    local slot
    for ((slot = 1; slot <= heavy_slots; slot++)); do
        exec {lock}>>"$LEANFRAN_HEAVY_LOCK.$slot"
        if "$flock" --nonblock "$lock"; then return; fi
        exec {lock}>&-
    done
    lock=
    return 1
}

free=$jobs
# start_units: start each pending unit that finds enough free cores, and a free lock if it needs one.
start_units() {
    local name lock waiting=()
    for name in "${pending[@]}"; do
        lock=
        if ((cores[$name] > free)) || { [[ ${flags[$name]} == *' heavy '* ]] && ! take_heavy; }; then
            waiting+=("$name")
            continue
        fi
        set -m
        (
            trap - EXIT HUP INT TERM
            start=$SECONDS code=0
            run_unit "$name" "$lock" || code=$?
            echo "$code $((SECONDS - start))" >"$work/$name.result"
        ) >"$work/$name.log" 2>&1 </dev/null &
        set +m
        unit_of[$!]=$name
        if [[ -n $lock ]]; then exec {lock}>&-; fi
        free=$((free - cores[$name]))
        echo "check-all.sh: started $name" >&2
    done
    pending=(${waiting[@]+"${waiting[@]}"})
}

begin=$SECONDS
while true; do
    start_units
    if [[ ${#unit_of[@]} == 0 ]]; then
        [[ ${#pending[@]} -gt 0 ]] || break
        # Another run of the script has the locks.
        sleep 1
        continue
    fi
    wait -n -p pid "${!unit_of[@]}" || true
    name=${unit_of[$pid]}
    # What the unit has left behind would read a worktree that is gone.
    kill -KILL -- "-$pid" 2>/dev/null || true
    unset "unit_of[$pid]"
    free=$((free + cores[$name]))
    result[$name]=$(cat "$work/$name.result" 2>/dev/null || echo 'unknown 0')
    remove_tree "$name"
    echo "check-all.sh: finished $name with status ${result[$name]% *} after ${result[$name]#* }s" >&2
done

failed=0
for name in "${selected[@]}"; do
    echo "===== $name: ${command[$name]}"
    cat "$work/$name.log"
done
echo "===== check-all.sh: ${#selected[@]} units on $jobs cores in $((SECONDS - begin))s"
for name in "${selected[@]}"; do
    if [[ ${result[$name]% *} == 0 ]]; then
        printf 'passed  %5ds  %s\n' "${result[$name]#* }" "$name"
    else
        printf 'failed  %5ds  %s (status %s)\n' "${result[$name]#* }" "$name" "${result[$name]% *}"
        failed=$((failed + 1))
    fi
done
if [[ $failed -gt 0 ]]; then
    echo "check-all.sh: $failed of ${#selected[@]} units failed" >&2
    exit 1
fi
