#!/usr/bin/env bash
# Tests leanfran_testing with the functions of maint/test-property-parity.sh, and `setup` of build.zig in a project of
# its own.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
zig=$root/langs/Zig
out=$zig/test-out/testing
work=$(cd "$(mktemp -d)" && pwd -P)
trap 'rm -rf "$work"' EXIT
export ZIG_GLOBAL_CACHE_DIR=${ZIG_GLOBAL_CACHE_DIR:-$zig/test-out/zig-global-cache}
unset LEANFRAN_AUTO_SYNC LEANFRAN_CLI LEANFRAN_ZIG_CLI LEANFRAN_RUNS LEANFRAN_SEED
mkdir -p "$ZIG_GLOBAL_CACHE_DIR" "$out"

# The first path from the second one, without symbolic links. `realpath` of macOS has no --relative-to.
relpath() { python3 -c 'import os, sys; print(os.path.relpath(*map(os.path.realpath, sys.argv[1:])))' "$1" "$2"; }

fail() {
    printf 'test-testing.sh: %s\n' "$1" >&2
    if [[ -n ${2:-} ]]; then cat "$2" >&2; fi
    exit 1
}

# Reports of failures

cd "$zig"
pids=()
zig build leanfran-cli --prefix "$out/cli" &
pids+=($!)
for mode in Debug ReleaseSafe; do
    zig build testing-parity "-Doptimize=$mode" --prefix "$out/$mode" &
    pids+=($!)
done
# The other system, without running it.
zig build testing-parity -Dtarget=aarch64-macos --prefix "$out/macos" &
pids+=($!)
for pid in "${pids[@]}"; do wait "$pid"; done
cli=$out/cli/bin/leanfran-zig
for mode in Debug ReleaseSafe; do
    mkdir -p "$work/$mode"
    cd "$work/$mode"
    for attempt in 1 2; do
        : >calls
        if LEANFRAN_SEED=1 LEANFRAN_RUNS=200 "$out/$mode/bin/testing-parity" >stdout 2>"output.$attempt"; then
            fail 'expected counterexamples' "output.$attempt"
        fi
        if [[ -s stdout ]]; then fail 'the reports are not on the standard error output' stdout; fi
        if [[ $(wc -l <calls) -ne 200 ]]; then fail "expected 200 boolean inputs, got $(wc -l <calls)"; fi
        sed -nE '/\(seed 1, run [0-9]+\)$/ {p; n; p; n; p;}' "output.$attempt" >"examples.$attempt"
    done
    diff -u output.1 output.2
    diff -u examples.1 output.1
    cat output.1
    if [[ $(grep -cE 'input: x=102n?$' examples.1) != 3 ]] ||
        ! grep -Eq 'wrong \[refines\]: mismatch \(seed 1, run [0-9]+\)$' examples.1 ||
        ! grep -Eq '^  expected: 103n?, got: 102n?$' examples.1 ||
        ! grep -Eq 'host[-_]?([Pp])anic \[refines\]: mismatch \(seed 1, run [0-9]+\)$' examples.1 ||
        ! grep -Eq '^  expected: 103n?, got: failed: .+$' examples.1 ||
        ! grep -Eq 'spec[-_]?([Pp])anic \[refines\]: the spec failed \(seed 1, run [0-9]+\)$' examples.1 ||
        ! grep -Fxq '  error: panic: bad specification' examples.1 ||
        ! grep -Eq 'ordered \[z_last\]: zLast does not hold \(seed 1, run 0\)$' examples.1; then
        fail "unexpected reports in $mode" output.1
    fi
    if LEANFRAN_RUNS=0 "$out/$mode/bin/testing-parity" 2>output; then fail 'LEANFRAN_RUNS=0 is accepted'; fi
    grep -Fxq 'leanfran: LEANFRAN_RUNS must be a decimal number between 1 and 2147483647 (got "0")' output ||
        fail 'unexpected message for LEANFRAN_RUNS=0' output
    cd "$zig"
done

# Modes without safety checks

for mode in ReleaseFast ReleaseSmall; do
    if zig build testing-parity "-Doptimize=$mode" --prefix "$out/$mode" >"$work/output" 2>&1; then
        fail "leanfran_testing compiles with $mode"
    fi
    grep -Fq 'error: leanfran_testing requires Debug or ReleaseSafe so Zig safety checks remain active' "$work/output" ||
        fail "unexpected error with $mode" "$work/output"
done

# A project that calls `setup`

app=$work/app
mkdir -p "$app/src/_lean"
cd "$app"
cat >build.zig.zon <<ZON
.{
    .name = .app,
    .version = "0.0.0",
    .fingerprint = 0x$(python3 -c 'import zlib; print(f"{zlib.crc32(b"app"):08x}")')00000001,
    .dependencies = .{ .leanfran = .{ .path = "$(relpath "$zig" "$app")" } },
    .paths = .{""},
}
ZON
cat >build.zig <<'ZIG'
const std = @import("std");
const leanfran = @import("leanfran");

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});
    const dep = b.dependency("leanfran", .{ .target = target, .optimize = optimize });
    const exe = b.addExecutable(.{ .name = "app", .root_module = b.createModule(.{
        .root_source_file = b.path("src/main.zig"),
        .target = target,
        .optimize = optimize,
        .imports = &.{.{ .name = "leanfran", .module = dep.module("leanfran") }},
    }) });
    const tests = b.addTest(.{ .root_module = b.createModule(.{
        .root_source_file = b.path("src/main.zig"),
        .target = target,
        .optimize = optimize,
    }) });
    leanfran.setup(b, dep, .{
        .compile = &.{ exe, tests },
        .modules = &.{ exe.root_module, tests.root_module },
    });
    b.installArtifact(exe);
    b.step("run", "Run the program").dependOn(&b.addRunArtifact(exe).step);
    b.step("test", "Run the tests").dependOn(&b.addRunArtifact(tests).step);
}
ZIG
write() {
    cat >src/main.zig <<ZIG
const std = @import("std");
const lf = @import("leanfran");

pub const facts = lf.lean(@import("_lean/facts.zig"), "def answer := $1");

pub fn main() void {
    std.debug.print("answer={d}\n", .{facts.answer});
}

test "a model" {
    const lt = @import("leanfran_testing");
    var t: lt.Tester = .{ .gpa = std.testing.allocator };
    _ = t.checkFn("same", &.{"x"}, same, .{ .refines = spec });
    try t.finish();
}

fn same(x: u8) u8 {
    return x;
}

fn spec(_: lf.Call, x: u8) lf.Error!u8 {
    return x;
}
ZIG
}

# Stands for the compiler: it writes the module of the block that `leanfran-zig scan` finds.
cat >"$work/leanfran" <<'SH'
#!/usr/bin/env bash
set -euo pipefail
echo "$*" >>"$SYNC_LOG"
[[ $1 == --lang && $2 == zig && $3 == sync && $4 == --dir ]]
cd "$5"
key=$(printf '{"root": "."}' | "$LEANFRAN_ZIG_CLI" scan | python3 -c 'import json, sys; print(json.load(sys.stdin)["blocks"][0]["hash"])')
text=$(sed -n 's/.*"\(def answer := [0-9]*\)".*/\1/p' src/main.zig)
cat >src/_lean/facts.zig <<ZIG
// Code generated by leanfran. DO NOT EDIT.
// Lean
// leanfran:key $key
pub const leanfran_block: @import("leanfran").Block = .{ .name = "facts", .source = "$text" };
pub const answer = ${text##* };
ZIG
SH
chmod +x "$work/leanfran"
export SYNC_LOG=$work/sync.log
LEANFRAN_VERSION=$("$cli" --version)
LEANFRAN_GENERATOR_VERSION=$(sed -n 's/^pub const generator_version[^=]*= \([0-9]*\);/\1/p' "$zig/src/version.zig")
LEANFRAN_LEAN_VERSION=$(sed 's/.*:v//' "$root/lean-toolchain")
export LEANFRAN_VERSION LEANFRAN_GENERATOR_VERSION LEANFRAN_LEAN_VERSION
: >"$SYNC_LOG"
stale="leanfran: the Lean block src/facts is out of date; run 'leanfran --lang zig sync'"

# The guard stops a build before the compiler sees the sources.
expect_stale() {
    if zig build "$@" >"$work/output" 2>&1; then fail "zig build $* accepts a stale block" "$work/output"; fi
    grep -Fxq "$stale" "$work/output" || fail "zig build $* does not report the stale block" "$work/output"
    if grep -Eq '\.zig:[0-9]+:[0-9]+: error:' "$work/output"; then
        fail "zig build $* compiles before the check" "$work/output"
    fi
}

expect_answer() {
    zig build run >"$work/output" 2>&1 || fail 'zig build run failed' "$work/output"
    grep -Fxq "answer=$1" "$work/output" || fail "expected answer=$1" "$work/output"
}

# The CLI needs neither generated code nor sources that compile. This builds leanfran-zig for the guard too.
printf 'this is not Zig\n' >src/main.zig
zig build leanfran-cli --prefix .leanfran/zig
[[ $(.leanfran/zig/bin/leanfran-zig --version) == "$("$cli" --version)" ]] || fail 'wrong leanfran-zig'

write 41
expect_stale
expect_stale run
expect_stale test
[[ ! -s $SYNC_LOG ]] || fail 'sync ran without LEANFRAN_AUTO_SYNC' "$SYNC_LOG"

# The configuration of the build is the same as before, but not the variable.
cat >"$work/marked" <<SH
#!/usr/bin/env bash
echo "\$*" >>"$work/marked.log"
exec "$cli" "\$@"
SH
chmod +x "$work/marked"
LEANFRAN_ZIG_CLI=$work/marked expect_stale
[[ $(cat "$work/marked.log") == "guard --root $app/." ]] || fail 'LEANFRAN_ZIG_CLI is not used' "$work/marked.log"
expect_stale
[[ $(wc -l <"$work/marked.log") -eq 1 ]] || fail 'LEANFRAN_ZIG_CLI is still used' "$work/marked.log"

# One build runs sync and compiles its result.
export LEANFRAN_ZIG_CLI=$cli LEANFRAN_CLI=$work/leanfran
LEANFRAN_AUTO_SYNC=1 expect_answer 41
expect_answer 41
write 42
expect_stale run
LEANFRAN_AUTO_SYNC=1 expect_answer 42
[[ $(cat "$SYNC_LOG") == "$(printf -- '--lang zig sync --dir %s\n' "$app/." "$app/.")" ]] ||
    fail 'expected two runs of sync' "$SYNC_LOG"
zig build test
# The guard runs again in a build without changes.
sed -i.bak 's/^\/\/ leanfran:key ./&0/' src/_lean/facts.zig
expect_stale run

echo 'test-testing.sh: passed'
