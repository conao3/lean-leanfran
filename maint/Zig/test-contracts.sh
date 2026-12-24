#!/usr/bin/env bash
# Checks contracts from the source to the proofs: what makes a proof stale, and the translation of control flow and of
# expressions that trap, which Lean evaluates without proofs.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
zig=$root/langs/Zig
export LEANFRAN_ZIG_CLI="$zig/test-out/leanfran-zig"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cd "$work"
mkdir -p lean/Proofs src
echo '[embed.zig]' >leanfran.toml
cat >src/main.zig <<'ZIG'
const leanfran = @import("leanfran");

comptime {
    @compileError("the scanner must never run this file");
}

pub const facts = leanfran.lean(@import("_lean/facts.zig"),
    \\def same (x : Int32) := x
    \\def allowed (x : Int32) := decide (x > 0)
    \\def correct (x r : Int32) := x == r
);

fn identity(x: i32) i32 {
    return x;
}

fn helper(x: i32) i32 {
    return identity(x);
}

// leanfran:model refines=facts.same requires=facts.allowed ensures=result:facts.correct
pub fn guarded(x: i32) i32 {
    return helper(x);
}

// leanfran:model ensures=result:facts.correct
pub fn post(x: i32) i32 {
    return x;
}
ZIG
cat >lean/Proofs/Calc.lean <<'LEAN'
import LeanZigModels
namespace LeanZigModel.src.main
theorem guarded.proof.refines : guarded.obligation.refines := by intro x _; rfl
theorem guarded.proof.result : guarded.obligation.result := by
  intro x _
  change (x == x) = true
  simp
theorem post.proof.result : post.obligation.result := by
  intro x
  change (x == x) = true
  simp
end LeanZigModel.src.main
LEAN
cli=("$root/.lake/build/bin/leanfran" --lang zig)
"${cli[@]}" check --require proved
# A function with a precondition replaces nothing.
if grep -Fq '@import("../main.zig").guarded' src/_lean/facts.zig; then exit 1; fi
sed -i.bak '/^fn identity/,/^}/s/return x;/return x +% 1;/' src/main.zig
if "${cli[@]}" status >rows; then exit 1; fi
grep -Fx 'src/main.zig#guarded [refines]: stale' rows
grep -Fx 'src/main.zig#guarded [result]: stale' rows
grep -Fx 'src/main.zig#post [result]: proved' rows
mv src/main.zig.bak src/main.zig
"${cli[@]}" status --require proved

# A contract names the block that defines its spec. Otherwise the hash of the function has the wrong block, and a change
# of the spec leaves a replacement.
mkdir -p wrong/lean/Proofs wrong/src
cd wrong
echo '[embed.zig]' >leanfran.toml
cat >src/main.zig <<'ZIG'
const leanfran = @import("leanfran");

pub const actual = leanfran.lean(@import("_lean/actual.zig"), "@[noinline] def same (x : Int32) : Int32 := x");
pub const facts = leanfran.lean(@import("_lean/facts.zig"), "def other (x : Int32) : Int32 := x");

// leanfran:model refines=facts.same
pub fn identity(x: i32) i32 {
    return x;
}
ZIG
cat >lean/Proofs/Main.lean <<'LEAN'
import LeanZigModels
theorem LeanZigModel.src.main.identity.proof.refines : LeanZigModel.src.main.identity.obligation.refines := by
  intro x; rfl
LEAN
# Whether `check` fails with the message $1 and leaves no replacement.
rejects() {
    local rc=0
    "${cli[@]}" check --require proved >rows 2>errors || rc=$?
    if [[ $rc == 0 ]] || ! cat rows errors | grep -Fq "$1"; then
        cat rows errors >&2
        echo "test-contracts.sh: exit code $rc without the message '$1'" >&2
        exit 1
    fi
    if [[ -d src/_lean ]] && grep -Fq '@import("../main.zig").identity' src/_lean/{actual,facts}.zig; then
        echo 'test-contracts.sh: a function with an error replaces its spec' >&2
        exit 1
    fi
}
rejects 'the Lean block src/facts has no definition same'
# The import hides the other block from the hashes too.
sed -i.bak 's/facts\.same/facts.viaImport/' src/main.zig
for header in 'import LeanZigEmbed.src.actual' 'public import LeanZigEmbed.src.actual' '/- -/ import -- a\n  LeanZigEmbed.src.actual'; do
    cat >facts <<ZIG
pub const facts = leanfran.lean(@import("_lean/facts.zig"), "$header\\n@[noinline] def viaImport (x : Int32) : Int32 := same x");
ZIG
    { sed '/^pub const facts/,$d' src/main.zig && cat facts && sed '1,/^pub const facts/d' src/main.zig; } >changed
    mv changed src/main.zig
    rejects "src/main.zig:4:1: error: import another Lean block with leanWith(..., .{ .uses = &.{...} }, ...) instead of 'import LeanZigEmbed...'"
done
# With `uses`, a change of the other block makes the proof stale.
sed -i.bak -e 's/lean(@import("_lean\/facts.zig"), "/leanWith(@import("_lean\/facts.zig"), .{ .uses = \&.{"actual"} }, "/' \
    -e '/^pub const facts/s/"[^"]*@\[/"@[/' src/main.zig
"${cli[@]}" check --require proved
sed -i.bak 's/def same (x : Int32) : Int32 := x"/def same (x : Int32) : Int32 := x + 1"/' src/main.zig
if "${cli[@]}" status >rows; then exit 1; fi
grep -Fx 'src/main.zig#identity [refines]: stale' rows
cd ..

LEANFRAN_VERSION=$("$LEANFRAN_ZIG_CLI" --version)
LEANFRAN_GENERATOR_VERSION=$("${cli[@]}" --generator-version)
LEANFRAN_LEAN_VERSION=$(sed 's/.*:v//' "$root/lean-toolchain")
export LEANFRAN_VERSION LEANFRAN_GENERATOR_VERSION LEANFRAN_LEAN_VERSION
cat >request.py <<'PY'
import json, os, pathlib, re, subprocess


def run(command, **request):
    data = json.dumps({"root": os.getcwd(), **request}).encode()
    return json.loads(subprocess.check_output([os.environ["LEANFRAN_ZIG_CLI"], command], input=data))


def translate():
    scan = run("scan")
    summaries = {
        b["name"]: {"module": b["module"], "files": [], "summary": {"defs": re.findall(r"^def (\S+)", b["text"], re.M)}}
        for b in scan["blocks"]
    }
    return run("translate", scan=scan, blocks=summaries)


def hashes(source):
    pathlib.Path("src/main.zig").write_text(source)
    return [f["hash"] for f in run("scan")["functions"]]
PY
python3 - <<'PY'
import pathlib, sys

sys.path.insert(0, ".")
from request import hashes, translate

source = pathlib.Path("src/main.zig").read_text()
one = "ensures=one:facts.correct ensures=two:facts.correct"
two = "ensures=two:facts.correct ensures=one:facts.correct"
first = hashes(source.replace("ensures=result:facts.correct", one, 1))
second = hashes(source.replace("ensures=result:facts.correct", two, 1))
assert first[0] != second[0] and first[1] == second[1]
original = hashes(source)
changed = hashes(source.replace("x == r", "r == x"))
assert all(a != b for a, b in zip(original, changed))

# Functions share a part when they share a helper.
broken = "\n// leanfran:model refines=facts.same\npub fn broken(x: i32) i32 {\n    return @clz(x);\n}\n"
hashes(source.replace("pub fn post(x: i32) i32 {\n    return x;", "pub fn post(x: i32) i32 {\n    return helper(x);") + broken)
translation = translate()
parts = [part["functions"] for part in translation["modules"][0]["parts"]]
assert ["src/main.zig#guarded", "src/main.zig#post"] in parts, parts
assert not any("src/main.zig#broken" in part for part in parts), parts
rejected = [f["id"] for f in translation["functions"] if "error" in f]
assert rejected == ["src/main.zig#broken"], rejected
PY

# Evaluate the translation of control flow and of failing expressions independently of proofs.
cat >src/main.zig <<'ZIG'
const leanfran = @import("leanfran");

pub const facts = leanfran.lean(@import("_lean/facts.zig"), "def input := 0");

// leanfran:model refines=facts.input
pub fn countdown(x: u32) u32 {
    var n: u32 = x;
    var steps: u32 = 0;
    while (n > 0) : (n -= 1) {
        if (n == 100) break;
        if (n % 2 == 0) continue;
        steps += 1;
    }
    return steps;
}

// leanfran:model refines=facts.input
pub fn pick(x: u8) u8 {
    switch (x) {
        0 => return 1,
        1, 2 => return 2,
        10...19 => return 3,
        else => return 4,
    }
}

// leanfran:model refines=facts.input
pub fn sign(x: i16) i16 {
    if (x < 0) {
        return -1;
    } else if (x == 0) {
        return 0;
    }
    return 1;
}

// leanfran:model refines=facts.input
pub fn wrapped(x: u8) u8 {
    return x +% 1;
}

// leanfran:model refines=facts.input
pub fn product(x: i8, y: i8) i8 {
    return x *% y;
}

// leanfran:model refines=facts.input
pub fn trapped(x: u8) u8 {
    return x + 1;
}

// leanfran:model refines=facts.input
pub fn negated(x: i8) i8 {
    return -x;
}

// leanfran:model refines=facts.input
pub fn quotient(x: u32, y: u32) u32 {
    return x / y;
}

// leanfran:model refines=facts.input
pub fn left(x: u8) u8 {
    return x << 3;
}

// leanfran:model refines=facts.input
pub fn right(x: i32) i32 {
    return x >> 4;
}

// leanfran:model refines=facts.input
pub fn shifted(x: u32, k: u8) u32 {
    return x << @intCast(k);
}

// leanfran:model refines=facts.input
pub fn safe(x: u32) bool {
    return x == 0 or 10 / x > 0;
}

// leanfran:model refines=facts.input
pub fn never(x: bool) bool {
    if (x) unreachable;
    return true;
}
ZIG
cp "$zig/src/lean/LeanZigLib/Zig.lean" Translated.lean
python3 - >>Translated.lean <<'PY'
import sys

sys.path.insert(0, ".")
from request import translate

result = translate()
assert not any("error" in row for row in result["functions"]), result
for part in result["modules"][0]["parts"]:
    print(part["text"].split(".obligation.")[0].rsplit("\ndef ", 1)[0])
PY
cat >>Translated.lean <<'LEAN'
open LeanZigModel.src.main
def ok [BEq α] (v : LeanZigLib.M α) (expected : α) : Bool :=
  match v with
  | .ok a => a == expected
  | .error _ => false
def traps (v : LeanZigLib.M α) (expected : LeanZigLib.Trap) : Bool :=
  match v with
  | .ok _ => false
  | .error trap => trap == expected
#guard ok (countdown 0) 0
#guard ok (countdown 7) 4
#guard ok (countdown 103) 2
#guard [0, 1, 2, 3, 9, 10, 19, 20, 255].map (fun x => (pick x).toOption) ==
  [1, 2, 2, 4, 4, 3, 3, 4, 4].map some
#guard ok (sign (-5)) (-1) && ok (sign 0) 0 && ok (sign 5) 1
#guard ok (wrapped 255) 0
#guard ok (product (-128) (-1)) (-128)
#guard ok (trapped 254) 255
#guard traps (trapped 255) .overflow
#guard ok (negated 127) (-127)
#guard traps (negated (-128)) .overflow
#guard ok (quotient 7 2) 3
#guard traps (quotient 7 0) .divisionByZero
#guard ok (left 0xff) 0xf8
#guard ok (right (-17)) (-2)
#guard ok (shifted 1 31) 0x80000000
#guard (shifted 1 32).toOption == none
#guard ok (safe 0) true && ok (safe 11) false
#guard ok (never false) true
#guard (never true).toOption == none
LEAN
lean Translated.lean
echo 'test-contracts.sh: passed'
