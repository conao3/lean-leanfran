# Sourced by the test scripts of maint/Cpp: the compilers of a run, background jobs, and the compiled runtime.

cpp_maint=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
cpp_backend=$(cd "$cpp_maint/../../langs/Cpp" && pwd)

# macOS has no g++. `make check-secondary` leaves out the builds of Clang when clang-identity.sh finds the Clang of
# `make check` in the shell. <single> is the compiler of a check that names one compiler.
os=$(uname -s)
compilers=(clang++)
single=clang++
if [[ $os == Linux ]]; then
    single=g++
    compilers=(g++ clang++)
    if [[ ${LEANFRAN_CPP_SECONDARY:-} == 1 && $(cat "$cpp_backend/test-out/clang-identity" 2>/dev/null) == same ]]; then
        compilers=(g++)
    fi
fi
# has <compiler>: whether the run has the builds of the compiler
has() { [[ " ${compilers[*]} " == *" $1 "* ]]; }

# JOBS is the number of compiler processes of a script, and CPP_BUILDS that of the programs that it builds at a time.
builds=${CPP_BUILDS:-2}
compile_jobs=$((${JOBS:-4} / builds))
if ((compile_jobs < 1)); then compile_jobs=1; fi

pids=()
start() { "$@" & pids+=($!); }
finish() {
    local failed=0 pid
    for pid in "${pids[@]}"; do wait "$pid" || failed=1; done
    pids=()
    return "$failed"
}
# start_build <command>...: starts a command when fewer than <builds> are running
start_build() {
    while (($(jobs -rp | wc -l) >= builds)); do sleep 0.05; done
    start "$@"
}

# runtime_objects <compiler> <flag>...: sets <runtime> to the objects of the runtime without rt_json, and <json> to
# that of rt_json. A program linked with the objects has all of them, unlike one linked with the archive.
runtime_objects() {
    local archive
    archive=$("$cpp_maint/rt-archive.sh" "$@") || return 1
    local dir=${archive%/*} name
    runtime=()
    for name in version core object string array float io extern bignum; do runtime+=("$dir/rt_$name.o"); done
    json=$dir/rt_json.o
}

# core_main <file>: writes the generated C++ of LeanCppTest.Core.Main, which test-core.sh and test-emit.sh compile. Run
# it after `lake build LeanCppTest.Core.Main LeanCppTest.Core.Emit`. Lake's hashes of the two modules cover their
# imports and the version of Lean, so the scripts generate the file once for each state of the emitter.
core_main() {
    local cache=$cpp_backend/test-out/core-main traces=$cpp_backend/.lake/build/lib/lean/LeanCppTest/Core key
    key=$(sed -n 's/^.*"depHash": *"\([0-9a-f]*\)".*$/\1/p' "$traces/Main.trace" "$traces/Emit.trace")
    key=${key//$'\n'/-}
    [[ $key =~ ^[0-9a-f]+-[0-9a-f]+$ ]] || { echo "lib.sh: no hashes of LeanCppTest.Core in $traces" >&2; return 1; }
    mkdir -p "$cache"
    with_lock "$cache.lock" core_main_once "$cache" "$key" || return 1
    cp "$cache/main.gen.cpp" "$1"
}
core_main_once() { # <directory> <key>
    if [[ $(cat "$1/key" 2>/dev/null) == "$2" ]]; then return; fi
    rm -f "$1/key"
    (cd "$cpp_backend" &&
        lake env lean --run LeanCppTest/Core/Emit.lean LeanCppTest.Core.Main "$1/main.gen.cpp" run=main) || return 1
    # The last file marks a complete output.
    printf '%s\n' "$2" >"$1/key"
}

# with_lock <directory> <command>...: runs a command while the directory exists, which one process creates. It takes
# the lock of a process that has ended.
with_lock() (
    lock=$1
    shift
    waited=0
    until mkdir "$lock" 2>/dev/null; do
        owner=$(cat "$lock/pid" 2>/dev/null || true)
        # A process writes its number right after it creates the directory.
        if [[ -n $owner ]] && ! kill -0 "$owner" 2>/dev/null || [[ -z $owner && $waited -ge 50 ]]; then
            rm -rf "$lock"
            waited=0
            continue
        fi
        if [[ -z $owner ]]; then waited=$((waited + 1)); fi
        sleep 0.2
    done
    trap 'rm -rf "$lock"' EXIT
    trap 'exit 1' HUP INT TERM
    echo "$BASHPID" >"$lock/pid"
    "$@"
)
