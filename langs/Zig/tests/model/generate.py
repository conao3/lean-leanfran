"""Writes the programs in Zig and in Lean that maint/Zig/test-model.sh runs on the same cases, and compares their results.

generate.py <leanfran-zig> <project> <out>
generate.py --compare <out>
"""

import json
import pathlib
import random
import re
import shutil
import subprocess
import sys

TYPES = {
    **{f"u{w}": (f"UInt{w}", 0, 2**w - 1, w) for w in (8, 16, 32, 64)},
    **{
        f"i{w}": (f"Int{w}", -(2 ** (w - 1)), 2 ** (w - 1) - 1, w)
        for w in (8, 16, 32, 64)
    },
    "bool": ("Bool", 0, 1, 1),
}
INTEGERS = [t for t in TYPES if t != "bool"]
BINARY = {
    "add": "a + b", "sub": "a - b", "mul": "a * b",
    "wrapAdd": "a +% b", "wrapSub": "a -% b", "wrapMul": "a *% b",
    "satAdd": "a +| b", "satSub": "a -| b", "satMul": "a *| b",
    "divTrunc": "@divTrunc(a, b)", "rem": "@rem(a, b)", "divFloor": "@divFloor(a, b)", "mod": "@mod(a, b)",
    "bitAnd": "a & b", "bitOr": "a | b", "bitXor": "a ^ b",
    "min": "@min(a, b)", "max": "@max(a, b)",
}  # fmt: skip
PURE = {
    "wrapAdd",
    "wrapSub",
    "wrapMul",
    "satAdd",
    "satSub",
    "satMul",
    "bitAnd",
    "bitOr",
    "bitXor",
    "min",
    "max",
}


def boundaries(t):
    _, low, high, width = TYPES[t]
    if t == "bool":
        return [0, 1]
    near = {
        low,
        low + 1,
        low + 2,
        high,
        high - 1,
        high - 2,
        low // 2,
        high // 2,
        high // 2 + 1,
        width - 1,
        width,
        width + 1,
    }
    near |= {2**k + d for k in (7, 8, 15, 16, 31, 32, 63) for d in (-1, 0)} | {
        -(2**k) - d for k in (7, 15, 31) for d in (0, 1)
    }
    near |= set(range(-3, 4)) | {-7, 7, 10}
    return sorted(n for n in near if low <= n <= high)


def values(rng, t, count):
    _, low, high, width = TYPES[t]
    if t == "bool":
        return [0, 1]
    # Values of every magnitude, not only large ones.
    return [
        max(
            low, min(high, rng.choice([1, -1]) * rng.getrandbits(rng.randint(1, width)))
        )
        for _ in range(count)
    ]


class Cases:
    def __init__(self):
        self.rng = random.Random(18247)
        self.names, self.zig, self.lean, self.params, self.cases = [], [], [], [], []

    def function(
        self, name, params, result, zig, lean, pure=False, cases=None, count=150
    ):
        index = len(self.names)
        self.names.append(name)
        self.params.append(params)
        arguments = ", ".join(f"arg({t}, x[{i}])" for i, t in enumerate(params))
        self.zig.append(f"        {index} => out({zig}({arguments})),")
        typed = " ".join(f"(arg {TYPES[t][0]} x[{i}]!)" for i, t in enumerate(params))
        self.lean.append(f"  fun x => {'pured' if pure else 'shown'} ({lean} {typed}),")
        if cases is None:
            cases = [[]]
            for t in params:
                cases = [c + [v] for c in cases for v in boundaries(t)]
            # Every pair of boundaries fits, and only three parameters need a sample.
            if len(cases) > 2000:
                cases = self.rng.sample(cases, 2000)
            if params:
                cases += [
                    [self.rng.choice(values(self.rng, t, 2)) for t in params]
                    for _ in range(count)
                ]
        self.cases += [(index, *c) for c in cases]


def operations(all):
    """One function in Zig for each operation and type."""
    text = []

    def add(name, params, result, expression, lean, pure=False, cases=None):
        text.append(
            f"fn {name}({', '.join(f'{n}: {t}' for n, t in zip('ab', params))}) {result} {{\n    {expression}\n}}\n"
        )
        all.function(name, params, result, name, lean, pure, cases)

    for t in INTEGERS:
        signed = t[0] == "i"
        lean = TYPES[t][0]
        for op, expression in BINARY.items():
            add(
                f"{op}_{t}",
                [t, t],
                t,
                f"return {expression};",
                f"LeanZigLib.{op}",
                op in PURE,
            )
        for op, sign in ("uDiv", "/"), ("uMod", "%"):
            if not signed:
                add(f"{op}_{t}", [t, t], t, f"return a {sign} b;", f"LeanZigLib.{op}")
        if signed:
            add(f"neg_{t}", [t], t, "return -a;", "LeanZigLib.neg")
        add(f"wrapNeg_{t}", [t], t, "return -%a;", "LeanZigLib.wrapNeg", True)
        add(f"bitNot_{t}", [t], t, "return ~a;", "LeanZigLib.bitNot", True)
        for op, sign in ("shl", "<<"), ("shr", ">>"):
            for k in "u8", "i32", "u64":
                add(
                    f"{op}_{t}_{k}",
                    [t, k],
                    t,
                    f"return a {sign} @intCast(b);",
                    f"LeanZigLib.{op}",
                )
        for other in INTEGERS:
            add(
                f"intCast_{t}_{other}",
                [t],
                other,
                "return @intCast(a);",
                f"LeanZigLib.intCast {TYPES[other][0]}",
            )
            if other[0] == t[0] and TYPES[other][3] <= TYPES[t][3]:
                add(
                    f"truncate_{t}_{other}",
                    [t],
                    other,
                    "return @truncate(a);",
                    f"LeanZigLib.truncate {TYPES[other][0]}",
                    True,
                )
        loop = f"var s: {t} = 0;\n    var i: {t} = 0;\n    while (i < a) : (i += 3) {{\n        if (i == b) break;\n        s += i;\n    }}\n    return s;"
        body = (
            f"(fun (a b : {lean}) => do return (← LeanZigLib.loop LeanZigLib.loopFuel ((0 : {lean}), (0 : {lean})) fun (s, i) => do"
            " if i < a then (if i == b then return .done (s, i) else return .yield (← LeanZigLib.add s i, ← LeanZigLib.add i 3))"
            " else return .done (s, i)).1)"
        )
        limits = [
            n
            for n in (-1, 0, 1, 2, 3, 4, 30, 33, 100, 126, 127, 255, 700)
            if TYPES[t][1] <= n <= TYPES[t][2]
        ]
        add(
            f"loop_{t}",
            [t, t],
            t,
            loop,
            body,
            cases=[[a, b] for a in limits for b in limits],
        )
    return text


def translated(all, scan):
    for f in scan["functions"]:
        data = f["data"]
        assert data["testable"], f
        name = data["ident"]
        params = [p["type"] for p in data["params"]]
        cases = (
            [
                [n]
                for n in (
                    0,
                    1,
                    2,
                    3,
                    10,
                    999,
                    1000,
                    5000,
                    92680,
                    92681,
                    92682,
                    2**32 - 1,
                )
            ]
            if name == "sum_to"
            else None
        )
        all.function(
            name,
            params,
            data["result"],
            f"calc.{name}",
            f"LeanZigModel.src.calc.{name}",
            cases=cases,
        )


DRIVER = """const std = @import("std");
const linux = std.os.linux;
const calc = @import("calc");

pub const std_options: std.Options = .{ .enable_segfault_handler = false };
pub const panic = std.debug.FullPanic(trap);

fn trap(_: []const u8, _: ?usize) noreturn {
    linux.exit_group(86);
}

const Case = struct { function: usize, args: [3]i128 };

fn arg(T: type, x: i128) T {
    return if (T == bool) x != 0 else @intCast(x);
}

fn out(x: anytype) i128 {
    return if (@TypeOf(x) == bool) @intFromBool(x) else x;
}

fn call(function: usize, x: [3]i128) i128 {
    return switch (function) {
FUNCTIONS
        else => unreachable,
    };
}

pub fn main(init: std.process.Init) !void {
    // `fork` copies the page tables of private memory only, so everything large is shared or free before it.
    const cases = blk: {
        var arena: std.heap.ArenaAllocator = .init(std.heap.page_allocator);
        defer arena.deinit();
        var buffer: [65536]u8 = undefined;
        var stdin = std.Io.File.stdin().reader(init.io, &buffer);
        const input = try stdin.interface.allocRemaining(arena.allocator(), .unlimited);
        const cases = try shared(Case, std.mem.countScalar(u8, input, '\\n'));
        var lines = std.mem.tokenizeScalar(u8, input, '\\n');
        for (cases) |*case| {
            var words = std.mem.tokenizeScalar(u8, lines.next().?, ' ');
            case.function = try std.fmt.parseInt(usize, words.next().?, 10);
            for (0..3) |i| case.args[i] = try std.fmt.parseInt(i128, words.next() orelse break, 10);
        }
        break :blk cases;
    };
    const Result = struct { done: bool, value: i128 };
    // The parent and its children share the results.
    const results = try shared(Result, cases.len);
    const next = try shared(usize, 1);
    while (next[0] < cases.len) {
        const child = linux.fork();
        if (linux.errno(child) != .SUCCESS) return error.Fork;
        if (child == 0) {
            while (next[0] < cases.len) : (next[0] += 1) {
                const case = cases[next[0]];
                const value = call(case.function, case.args);
                results[next[0]] = .{ .done = true, .value = value };
            }
            linux.exit_group(0);
        }
        var status: i32 = 0;
        if (linux.errno(linux.waitpid(@intCast(child), &status, 0)) != .SUCCESS) return error.Wait;
        // A panic, or the signal of a division that the processor rejects.
        if (status == 86 << 8 or status & 0x7f == 8) next[0] += 1 else if (status != 0) return error.UnexpectedStatus;
    }
    var stdout_buffer: [65536]u8 = undefined;
    var stdout = std.Io.File.stdout().writer(init.io, &stdout_buffer);
    for (results) |result| {
        if (result.done) try stdout.interface.print("{d}\\n", .{result.value}) else try stdout.interface.writeAll("trap\\n");
    }
    try stdout.interface.flush();
}

fn shared(T: type, count: usize) ![]volatile T {
    const memory = linux.mmap(null, count * @sizeOf(T), .{ .READ = true, .WRITE = true }, .{ .TYPE = .SHARED, .ANONYMOUS = true }, -1, 0);
    if (linux.errno(memory) != .SUCCESS) return error.OutOfMemory;
    return @as([*]volatile T, @ptrFromInt(memory))[0..count];
}
"""

MAIN = """import LeanZigModel.Project

class Value (α : Type) where
  arg : Int → α
  out : α → Int

instance : Value Bool := ⟨(· != 0), fun b => if b then 1 else 0⟩
instance {α : Type} [f : LeanZigLib.Fixed α] : Value α := ⟨f.ofInt, f.toInt⟩

def arg (α : Type) [Value α] (n : Int) : α := Value.arg n

def pured {α : Type} [Value α] (x : α) : String := toString (Value.out x)

def shown {α : Type} [Value α] : LeanZigLib.M α → String
  | .ok x => pured x
  | .error .fuelExhausted => "fuel"
  | .error _ => "trap"

-- Without fuel, a loop that does not end stops with a trap of its own.
#guard shown (LeanZigLib.loop 5 (0 : UInt8) (fun s => .ok (.yield (s + 1)))) == "fuel"
#guard shown (LeanZigLib.loop 6 (0 : UInt8) (fun s => .ok (if s < 5 then .yield (s + 1) else .done s))) == "5"
#guard shown (LeanZigLib.loop 5 (0 : UInt8) (fun s => .ok (if s < 5 then .yield (s + 1) else .done s))) == "fuel"

set_option linter.unusedVariables false

DEFINITIONS

def main (args : List String) : IO Unit := do
  let out ← IO.getStdout
  for line in ← IO.FS.lines args.head! do
    let words := (line.splitOn " ").toArray.map String.toInt!
    out.putStrLn (functions[words[0]!.toNat]! (words.extract 1 words.size))
"""


def generate(cli, project, out):
    out = pathlib.Path(out)

    def run(command, request):
        result = subprocess.run(
            [cli, command],
            input=json.dumps(request),
            text=True,
            check=False,
            capture_output=True,
        )
        assert result.returncode == 0, result.stderr
        return json.loads(result.stdout)

    scan = run("scan", {"format": 1, "root": project})
    blocks = {
        b["name"]: {
            "module": b["module"],
            "files": [],
            "summary": {"defs": re.findall(r"^def (\S+)", b["text"], re.MULTILINE)},
        }
        for b in scan["blocks"]
    }
    translation = run(
        "translate", {"format": 1, "root": project, "scan": scan, "blocks": blocks}
    )
    errors = [f for f in translation["functions"] if "error" in f]
    assert not errors, errors
    modules = []

    def write(path, text):
        path = out / path
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)

    for block in scan["blocks"]:
        write(
            f"lean/{block['path']}",
            block["prelude"] + block["text"] + block["postlude"],
        )
        modules.append(block["path"])
    for module in translation["modules"]:
        write(
            f"lean/{module['path']}",
            module["text"] + "".join(p["text"] for p in module["parts"]),
        )
        modules.append(module["path"])
    write("modules.txt", "\n".join(modules) + "\n")

    shutil.copytree(pathlib.Path(project) / "src", out / "zig/src")
    # Nothing here calls a function of Lean.
    write("zig/leanfran.zig", "")
    write("zig/src/_lean/facts.zig", "")
    all = Cases()
    text = operations(all)
    translated(all, scan)
    write(
        "zig/driver.zig",
        DRIVER.replace("FUNCTIONS", "\n".join(all.zig)) + "\n" + "\n".join(text),
    )
    # The elaborator is slow for a long array literal.
    size = 40
    chunks = [all.lean[i : i + size] for i in range(0, len(all.lean), size)]
    definitions = "\n".join(
        f"def functions{i} : Array (Array Int → String) := #[\n"
        + "\n".join(chunk).rstrip(",")
        + "]\n"
        for i, chunk in enumerate(chunks)
    )
    definitions += "\ndef functions : Array (Array Int → String) := " + " ++ ".join(
        f"functions{i}" for i in range(len(chunks))
    )
    write("lean/Main.lean", MAIN.replace("DEFINITIONS", definitions))
    write("cases.txt", "".join(" ".join(map(str, case)) + "\n" for case in all.cases))
    write("names.json", json.dumps(all.names))


def compare(out):
    out = pathlib.Path(out)
    names = json.loads((out / "names.json").read_text())
    cases = (out / "cases.txt").read_text().splitlines()
    results = {
        name: (out / f"{name}.out").read_text().splitlines()
        for name in ("lean", "Debug", "ReleaseSafe")
    }
    assert all(len(r) == len(cases) for r in results.values()), {
        k: len(v) for k, v in results.items()
    }
    wrong = traps = 0
    seen = {}
    for case, *found in zip(cases, *results.values()):
        index, *args = case.split()
        traps += found[0] == "trap"
        seen.setdefault(names[int(index)], set()).add(found[0] == "trap")
        if len(set(found)) != 1:
            wrong += 1
            if wrong <= 20:
                print(
                    f"{names[int(index)]}({', '.join(args)}): "
                    + ", ".join(f"{k} {v}" for k, v in zip(results, found)),
                    file=sys.stderr,
                )
    # A comparison of traps only would say nothing.
    empty = [name for name in names if False not in seen[name]]
    assert not empty, empty
    if wrong:
        sys.exit(f"{wrong} of {len(cases)} cases differ")
    print(
        f"{len(cases)} cases of {len(names)} functions agree in Lean, Debug and ReleaseSafe ({traps} traps)"
    )


if sys.argv[1] == "--compare":
    compare(sys.argv[2])
else:
    generate(*sys.argv[1:])
