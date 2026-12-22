#!/usr/bin/env bash
# Compare the translation of C# operations with .NET: the same functions run in both, for the same boundary values.
set -euo pipefail
source "$(dirname "$0")/env.sh"
root=$(cd ../.. && pwd)
work=$(cd "$(mktemp -d)" && pwd -P)
trap 'rm -rf "$work"' EXIT
export LEANFRAN_VERSION=$(dotnet test-out/cli/Leanfran.Cli.dll --version)
export LEANFRAN_GENERATOR_VERSION=$("$root/.lake/build/bin/leanfran" --lang csharp --generator-version)
export LEANFRAN_LEAN_VERSION=$(sed 's/.*:v//' "$root/lean-toolchain")
cp NuGet.config "$work/"
python3 - "$PWD" "$work" <<'PY'
import json, pathlib, subprocess, sys

here, work = map(pathlib.Path, sys.argv[1:])
LEAN = {"sbyte": "Int8", "short": "Int16", "int": "Int32", "long": "Int64",
        "byte": "UInt8", "ushort": "UInt16", "uint": "UInt32", "ulong": "UInt64"}
BITS = {t: int(l.split("nt")[1]) for t, l in LEAN.items()}
SMALL = ("sbyte", "short", "byte", "ushort")

def edges(t):
    low = 0 if LEAN[t][0] == "U" else -(1 << BITS[t] - 1)
    high = low + (1 << BITS[t]) - 1
    return sorted({n for n in (low, low + 1, high - 1, high, -7, -1, 0, 1, 2, 7) if low <= n <= high})

functions = []  # (name, parameters, result, expression)
def define(name, parameters, result, expression):
    functions.append((name, parameters, result, expression))

OPS = {"add": "+", "sub": "-", "mul": "*", "div": "/", "rem": "%"}
for t in LEAN:
    wide = "int" if t in SMALL else t
    for context in ("checked", "unchecked"):
        for name, op in OPS.items():
            define(f"{name}_{t}_{context}", [t, t], wide, f"{context}(a {op} b)")
        define(f"step_{t}_{context}", [t], t, f"{context} {{ a++; a += 1; a--; a -= 2; a *= 3; return a; }}")
        if t != "ulong":
            define(f"neg_{t}_{context}", [t], "long" if t == "uint" else wide, f"{context}(-a)")
        for u in LEAN:
            define(f"to_{t}_{u}_{context}", [t], u, f"{context}(({u})a)")
    for name, op in {"and": "&", "or": "|", "xor": "^"}.items():
        define(f"{name}_{t}", [t, t], wide, f"a {op} b")
    for name, op in {"lt": "<", "le": "<=", "gt": ">", "ge": ">=", "eq": "==", "ne": "!="}.items():
        define(f"{name}_{t}", [t, t], "bool", f"a {op} b")
    for name, op in {"shl": "<<", "shr": ">>", "ushr": ">>>"}.items():
        define(f"{name}_{t}", [t, "int"], wide, f"a {op} b")
        define(f"{name}_assign_{t}", [t, "int"], t, f"unchecked {{ a {op}= b; return a; }}")
    define(f"not_{t}", [t], wide, "~a")
    define(f"min_{t}", [t, t], t, "Math.Min(a, b)")
    define(f"max_{t}", [t, t], t, "Math.Max(a, b)")
    if LEAN[t][0] == "I":
        define(f"abs_{t}", [t], t, "Math.Abs(a)")
    define(f"big_{t}", [t, t], "BigInteger", "(BigInteger)a * b - a / (b + BigInteger.One)")
    define(f"from_big_{t}", [t, t], t, f"unchecked(({t})((BigInteger)a + b))")
# The type of an operation on two types, and the settings of the project, which has no overflow checks.
define("mixed", ["int", "uint"], "long", "a + b")
define("mixed_small", ["byte", "ushort"], "int", "a * b")
define("project", ["int", "int"], "int", "a + b * a - b")
define("nested", ["int", "int"], "int", "checked(a + unchecked(b * a))")
define("bools", ["int", "int"], "bool", "a > 0 && 10 / b > 1 || (a == 0 ^ b == 0) | a / 7 == b")
define("choice", ["int", "int"], "int", "a switch { > 5 and not 7 => 1, 7 => b / a, < 0 when b / a == 0 => 3, 0 or 1 => 4, _ => throw new InvalidOperationException() }")
define("euclid", ["int", "int"], "int", "{ while (b != 0) { int r = a % b; a = b; b = r; } return a; }")
define("counted", ["int", "int"], "int", """{
    int total = 0;
    for (int i = 0; ; i++) {
        if (i == 3) continue;
        if (i > 20) break;
        if (i == b) return -i;
        int k = 0;
        do { k++; total += k; if (total == a) return 99; } while (k < i);
    }
    foreach (int x in new int[] { a, b, 4 }) { if (x == 2) continue; if (x == 7) break; total ^= x; }
    switch (total & 3) { case 0: case 1: total++; break; case 2: return total; default: { total = -total; break; } }
    return total; }""")
define("ending", ["int", "int"], "int", "{ switch (a) { case < 0: return b; case 7: { if (b > 1) return 5; throw new InvalidOperationException(); } default: while (true) { b++; if (b > 3 || b < 0) return b; } } }")
STRINGS = ["", "a", "é😀", "\U0010ffff\"\\\n", "𝔸b"]
define("length", ["string"], "int", "a.Length")
define("join", ["string"], "string", 'a + "é\\0\\"\\\\\\n😀" + a')
define("same", ["string"], "bool", 'a == "a" || a != "é😀"')
define("runes", ["string"], "int", "{ int n = 0; foreach (Rune r in a.EnumerateRunes()) n = n * 31 + r.Value; return n; }")
ARRAYS = [[], [5], [3, -1, 7]]
define("item", ["int[]", "int"], "int", "a[b] + a.Length")
define("option", ["int[]"], "int", "{ LeanOption<int> x = a.Length > 1 ? LeanOption.Some(a[0]) : default; return x.HasValue ? x.Value : -1; }")
define("missing", ["int[]"], "int", "{ LeanOption<int> x = LeanOption<int>.None; return x.Value; }")
REALS = [0.0, 1.5, -2.25, 1e300, 5e-324]
define("real", ["double"], "double", "a * 0.1 + 3 - a / 7")
define("single", ["double"], "float", "(float)a * 0.1f")
define("less", ["double"], "bool", "a < 1 || a == 1.5")

def body(e): return "=> " + e + ";" if not e.rstrip().endswith("}") or " switch {" in e else e if e.startswith("{") else "{ " + e + " }"
source = "using System;\nusing System.Numerics;\nusing System.Text;\nusing Leanfran;\n\npublic static class Ops\n{\n" + "".join(
    f'    [LeanModel(Refines = "facts.none")] public static {r} {n}({", ".join(f"{t} {x}" for t, x in zip(p, "ab"))}) {body(e)}\n'
    for n, p, r, e in functions) + "}\n"
(work / "Ops.cs").write_text(source)

def quote(s): return '"' + "".join(c if 32 <= ord(c) < 127 and c not in '"\\' else f"\\u{ord(c):04x}" if ord(c) < 0x10000 else f"\\U{ord(c):08x}" for c in s) + '"'
def lean_quote(s): return '"' + s.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n") + '"'
def arrays(p, lean):
    if p == "string": return [(lean_quote if lean else quote)(s) for s in STRINGS]
    if p == "int[]": return [("#" if lean else "") + str(x) for x in ARRAYS]
    if p == "double": return [f"(Float.ofBits {__import__('struct').unpack('<Q', __import__('struct').pack('<d', x))[0]})" if lean else repr(x) for x in REALS]
    if lean: return [f"({n})" for n in edges(p)]
    return [f"unchecked(({p})({n}{'UL' if n > 2**63 - 1 else ''}))" if n != -2**63 else "long.MinValue" for n in edges(p)]
INDICES = [-1, 0, 2, 3]
def values(parameters, lean):
    lists = [arrays(p, lean) for p in parameters]
    if parameters == ["int[]", "int"]: lists[1] = [f"({n})" for n in INDICES]
    if len(parameters) == 2 and parameters[1] == "int" and parameters[0] != "int[]":
        lists[1] += [f"({n})" for n in (31, 32, 33, 63, 64)]
    return lists

TYPES = {**LEAN, "string": "String", "int[]": "(Array Int32)", "double": "Float"}
SHOW = {"BigInteger": "big", "bool": "truth", "string": "text", "double": "real", "float": "single"}
calls, lean = [], []
for n, p, r, e in functions:
    show = SHOW.get(r, "word")
    pairs = values(p, False), values(p, True)
    for i, (target, lists) in enumerate(zip((calls, lean), pairs)):
        names = "ab"[:len(p)]
        if i == 0:
            target.append("".join(f"foreach ({t} {x} in new {t}[] {{ {', '.join(v)} }}) " if t != "int[]" else
                f"foreach (int[] {x} in new int[][] {{ {', '.join(v)} }}) " for t, x, v in zip(p, names, lists))
                + f'Show("{n}", () => Ops.{n}({", ".join(names)}));')
        else:
            target.append("  " + "".join(f"for {x} in [{', '.join(v)}] do " for x, v in zip(names, lists)).replace(
                "[", "([", 1).replace("] do", f"] : List {TYPES[p[0]]}) do", 1).replace(
                "for b in [", "for b in ([").replace("] do ", f"] : List {TYPES[p[-1]]}) do ") +
                f'show_ "{n}" {show} (LeanCSharpModel.Ops.{n} {" ".join(names)})')
(work / "Program.cs").write_text("""using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Text;

StreamWriter output = new(Console.OpenStandardOutput(), new UTF8Encoding(false));
void Show(string name, Func<object> run)
{
    string text;
    try
    {
        text = run() switch
        {
            bool b => b ? "true" : "false",
            string s => string.Join(' ', s.EnumerateRunes().Select(r => r.Value)),
            double d => BitConverter.DoubleToUInt64Bits(d).ToString(),
            float f => BitConverter.SingleToUInt32Bits(f).ToString(),
            var x => x.ToString(),
        };
    }
    catch (DivideByZeroException) { text = "divideByZero"; }
    catch (OverflowException) { text = "overflow"; }
    catch (IndexOutOfRangeException) { text = "indexOutOfRange"; }
    catch (InvalidOperationException) { text = "invalid"; }
    output.Write($"{name}: {text}\\n");
}
""" + "\n".join(calls) + "\noutput.Flush();\n")
(work / "Model.csproj").write_text(f"""<Project Sdk="Microsoft.NET.Sdk">
  <PropertyGroup>
    <OutputType>Exe</OutputType>
    <TargetFramework>net10.0</TargetFramework>
    <InvariantGlobalization>true</InvariantGlobalization>
  </PropertyGroup>
  <ItemGroup>
    <ProjectReference Include="{here}/src/Leanfran/Leanfran.csproj" />
  </ItemGroup>
</Project>
""")
result = json.loads(subprocess.run(["dotnet", here / "test-out/cli/Leanfran.Cli.dll", "translate"], check=True, capture_output=True, text=True,
    input=json.dumps({"root": str(work), "blocks": {}})).stdout)
errors = [f["error"] for f in result["functions"] if "error" in f]
assert not errors and len(result["functions"]) == len(functions), errors
definitions = [p["text"].split("def LeanCSharpModel")[1] for p in result["modules"][0]["parts"]]
library = (here / "src/Leanfran/lean/LeanCSharpLib/CSharp.lean").read_text()
chunks = [lean[i:i + 40] for i in range(0, len(lean), 40)]
(work / "Main.lean").write_text("set_option linter.unusedVariables false\n" + library + "\n" + "".join("def LeanCSharpModel" + d for d in definitions) + """
def show_ (name : String) (text : α → String) (value : CSharp.M α) : IO Unit :=
  IO.println s!"{name}: {match value with
    | .ok x => text x
    | .error .divideByZero => "divideByZero"
    | .error .overflow => "overflow"
    | .error .indexOutOfRange => "indexOutOfRange"
    | .error .invalidOperation | .error .thrown => "invalid"
    | .error _ => "unexpected"}"
def word [CSharp.Fixed α] (x : α) : String := toString (CSharp.Fixed.read x)
def big (x : Int) : String := toString x
def truth (x : Bool) : String := toString x
def text (x : String) : String := " ".intercalate (x.toList.map (toString ·.toNat))
def real (x : Float) : String := toString x.toBits
def single (x : Float32) : String := toString x.toBits

""" + "".join(f"def part{i} : IO Unit := do\n" + "\n".join(c) + "\n\n" for i, c in enumerate(chunks))
    + "def main : IO Unit := do\n" + "".join(f"  part{i}\n" for i in range(len(chunks))))
PY
cd "$work"
dotnet build Model.csproj -c Release --artifacts-path "$work/artifacts" --disable-build-servers -v quiet >build.log || { cat build.log >&2; exit 1; } &
build=$!
status=0
lean --run Main.lean >lean.out || status=$?
wait "$build"
[[ $status == 0 ]] || { grep -v ': [-0-9a-zA-Z ]*$' lean.out | head -40 >&2; exit 1; }
dotnet artifacts/bin/Model/release/Model.dll >csharp.out
diff -u csharp.out lean.out | head -60
cmp csharp.out lean.out
grep -Fxq 'div_int_unchecked: overflow' csharp.out && grep -Fxq 'rem_long_unchecked: overflow' csharp.out
echo "test-model.sh: $(wc -l <lean.out) results are the same"
