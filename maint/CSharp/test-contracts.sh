#!/usr/bin/env bash
# Check which changes make a proof stale, how the settings of a project change the translation, and which methods are rejected.
set -euo pipefail
source "$(dirname "$0")/env.sh"
root=$(cd ../.. && pwd)
export LEANFRAN_CSHARP_CLI="$PWD/test-out/cli/Leanfran.Cli.dll"
export LEANFRAN_VERSION=$(dotnet "$LEANFRAN_CSHARP_CLI" --version)
export LEANFRAN_GENERATOR_VERSION=$("$root/.lake/build/bin/leanfran" --lang csharp --generator-version)
export LEANFRAN_LEAN_VERSION=$(sed 's/.*:v//' "$root/lean-toolchain")
work=$(cd "$(mktemp -d)" && pwd -P)
trap 'rm -rf "$work"' EXIT
cd "$work"
mkdir -p project/lean/Proofs
cd project
printf '[embed.csharp]\n' >leanfran.toml
cat >App.csproj <<'XML'
<Project Sdk="Microsoft.NET.Sdk">
  <PropertyGroup>
    <TargetFramework>net10.0</TargetFramework>
    <CheckForOverflowUnderflow>false</CheckForOverflowUnderflow>
  </PropertyGroup>
</Project>
XML
cat >Calc.cs <<'CS'
using Leanfran;

namespace App;

public static partial class Calc
{
    private static readonly string Facts = Lean.Block("facts", """
        def next (x : Int32) : Int32 := x + 1
        def allowed (x : Int32) : Bool := x > 0
        def correct (x r : Int32) : Bool := x == r
        """);

    private static int Identity(int x) => x;

    private static int Helper(int x) { return Identity(x); }

    [LeanModel(Refines = "facts.next", Requires = "facts.allowed")]
    [LeanEnsure("result", "facts.correct")]
    public static int Guarded(int x) => Helper(x);

    [LeanModel(Refines = "facts.next")]
    public static int Next(int x) => x + 1;

    [LeanEnsure("result", "facts.correct")]
    public static int Post(int x) => x;
}
CS
cat >lean/Proofs/Calc.lean <<'LEAN'
import LeanCSharpModels
namespace LeanCSharpModel.App.Calc
theorem Guarded.proof.result : Guarded.obligation.result := by
  intro x _
  change (x == x) = true
  simp
theorem Next.proof.refines : Next.obligation.refines := by intro x; rfl
theorem Post.proof.result : Post.obligation.result := by
  intro x
  change (x == x) = true
  simp
end LeanCSharpModel.App.Calc
LEAN
cli=("$root/.lake/build/bin/leanfran" --lang csharp)
"${cli[@]}" check >rows
diff -u - rows <<'ROWS'
App.Calc.Guarded [refines]: missing
App.Calc.Guarded [result]: proved
App.Calc.Next [refines]: proved
App.Calc.Post [result]: proved
ROWS
# A method with a precondition does not replace its spec.
grep -Fq 'global::App.Calc.Next;' _Lean/Facts.g.cs
if grep -Fq 'global::App.Calc.Guarded;' _Lean/Facts.g.cs; then exit 1; fi
grep -Fxq 'internal static class LeanfranModelTests {' _Lean/LeanfranModelTests.g.cs

cp -R . ../original
# stale <name>...: the obligations that status prints as stale after an edit of the project, and undoes the edit.
stale() {
    "${cli[@]}" status >rows || true
    diff -u <([[ $# == 0 ]] || printf 'App.Calc.%s: stale\n' "$@") <(grep '^App.*: stale$' rows)
    cp ../original/{App.csproj,Calc.cs} .
    rm -f Other.cs Directory.Build.props
}
all=('Guarded [refines]' 'Guarded [result]' 'Next [refines]' 'Post [result]')
stale
sed -i.bak 's/<Check\(.*\)false/<Check\1true/' App.csproj && stale "${all[@]}"
sed -i.bak '/<Check/d' App.csproj && stale
sed -i.bak 's/<Check.*/<DefineConstants>$(DefineConstants);SLOW<\/DefineConstants>/' App.csproj && stale "${all[@]}"
sed -i.bak '/<Check/d' App.csproj
printf '<Project><PropertyGroup><CheckForOverflowUnderflow>true</CheckForOverflowUnderflow></PropertyGroup></Project>\n' >Directory.Build.props
stale "${all[@]}"
printf 'namespace App;\n\npublic static partial class Calc\n{\n    public static int Next(short x) => 0;\n}\n' >Other.cs
stale 'Next [refines]'
printf 'namespace App;\n\npublic static partial class Calc\n{\n    private static int Helper(long x) => 0;\n}\n' >Other.cs
stale "${all[@]:0:2}"
sed -i.bak 's/int Identity(int x) => x;/int Identity(int x) => x + 0;/' Calc.cs && stale "${all[@]:0:2}"
sed -i.bak 's/x == r/r == x/' Calc.cs && stale "${all[@]}"
sed -i.bak 's/=> Helper(x);/=> \/* moved *\/\n        Helper( x );/' Calc.cs && stale
rm -f ./*.bak
# A copy of the project in another directory has the same proofs.
(cd ../original && "${cli[@]}" status) >rows || true
if grep ': stale$' rows; then exit 1; fi

mkdir "$work/cases"
cd "$work/cases"
python3 - "$LEANFRAN_CSHARP_CLI" <<'PY'
import json, pathlib, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

PROJECT = "<Project><PropertyGroup>{}</PropertyGroup>{}</Project>"

def translate(methods, properties="", items="", files={}, project=True, code=0):
    root = pathlib.Path(tempfile.mkdtemp(dir="."))
    if project: (root / "App.csproj").write_text(PROJECT.format(properties, items))
    (root / "Calc.cs").write_text("using Leanfran;\npublic static partial class Calc\n{\n" + methods + "\n}\n")
    for path, text in files.items():
        (root / path).parent.mkdir(parents=True, exist_ok=True)
        (root / path).write_text(text)
    p = subprocess.run(["dotnet", sys.argv[1], "translate"], input=json.dumps({"root": str(root.resolve()), "blocks": {}}), capture_output=True, text=True)
    assert p.returncode == code, p
    if code: return p.stderr
    result = json.loads(p.stdout)
    texts = {part["text"].split()[1]: part["text"] for m in result["modules"] for part in m["parts"]}
    return {f["id"]: f["error"] if "error" in f else texts[f["model"]] for f in result["functions"]}

M = '[LeanModel(Refines = "facts.f")] public static '
def one(method, **options): return translate(M + method, **options)["Calc." + re.search(r"(\w+)(?:<T>)?\(", method)[1]]
pool, cases = ThreadPoolExecutor(4), []
def rejects(*args, **options): cases.append(pool.submit(check_error, *args, **options))
def accepts(*args, **options): cases.append(pool.submit(check_model, *args, **options))
def check_error(method, reason, **options):
    error = one(method, **options)
    assert isinstance(error, dict) and error["file"] == "Calc.cs" and reason in error["message"], (method, error)
def check_model(method, text, **options):
    model = one(method, **options)
    assert isinstance(model, str) and text in model, (method, model)

# The overflow context comes from the source or from the project, and an unknown one matters only for some operations.
ADD, checked = "int F(int x) => x + 1;", "<CheckForOverflowUnderflow>True</CheckForOverflowUnderflow>"
accepts(ADD, "(v_x + (1 : Int32))")
accepts(ADD, "(← CSharp.add v_x (1 : Int32))", properties=checked)
accepts("int F(int x) => unchecked(x + 1);", "(v_x + (1 : Int32))", properties=checked)
UNKNOWN = "depends on CheckForOverflowUnderflow"
conditional = "<CheckForOverflowUnderflow Condition=\"'$(X)' == ''\">true</CheckForOverflowUnderflow>"
imported = '<Import Project="$(Shared)/Common.props" />'
for options in (dict(properties=conditional), dict(properties="<CheckForOverflowUnderflow>$(X)</CheckForOverflowUnderflow>"),
                dict(items=imported), dict(items='<Import Project="missing.props" />'), dict(project=False)):
    rejects(ADD, UNKNOWN, **options)
    accepts("int F(int x) => checked(x + 1);", "CSharp.add", **options)
    accepts("int F(int x, int y) => x < y ? x / 2 : y;", "CSharp.div", **options)
    rejects("byte F(int x) => (byte)x;", UNKNOWN, **options)
    rejects("int F(int x) => G(x); static int G(int x) => -x;", "calls Calc.G, which is unextracted", **options)
accepts(ADD, "CSharp.add", items='<Import Project="Common.props" />', files={"Common.props": f"<Project><PropertyGroup>{checked}</PropertyGroup></Project>"})
rejects(ADD, "several project files", files={"Other.csproj": "<Project />"})

# Conditions, usings and files.
SYMBOL = "int F(int x)\n#if FAST\n=> x;\n#else\n=> 0;\n#endif\n"
accepts(SYMBOL, "return (0 : Int32)")
accepts(SYMBOL, "return v_x", properties="<DefineConstants>$(DefineConstants);FAST</DefineConstants>")
rejects(SYMBOL, "the condition FAST", properties="<DefineConstants Condition=\"'$(X)' == ''\">FAST</DefineConstants>")
rejects("int F(int x) => Math.Max(x, 1);", "CS0103")
accepts("int F(int x) => Math.Max(x, 1);", "CSharp.max", properties="<ImplicitUsings>enable</ImplicitUsings>")
accepts("int F(int x) => Max(x, 1);", "CSharp.max", items='<ItemGroup><Using Include="System.Math" Static="true" /></ItemGroup>')
part = "public static partial class Calc { static int G(int x) => 7; }"
CALL = "int F(int x) => G(x); static int G(long x) => 8;"
model = one(CALL, files={"sub/Part.cs": part})
assert "LeanCSharpModel.Calc.«G(int)» v_x" in model, model
model = one(CALL, files={"sub/Part.cs": part}, items='<ItemGroup><Compile Remove="sub/**/*.cs" /></ItemGroup>')
assert "LeanCSharpModel.Calc.G (CSharp.convert" in model, model
rejects(CALL, "Compile items", items='<ItemGroup><Compile Remove="$(X)" /></ItemGroup>')
rejects(CALL, "overload with an unknown type", files={"Part.cs": "public static partial class Calc { static int G(Missing x) => 7; }"})

# Operations with effects or with a meaning that the model lacks. The other functions are translated.
for method, reason in [
        ("int F(int x) => x + (x = 3);", "SimpleAssignment"), ("int F(int x) => x++ + x;", "Increment"),
        ("decimal F(int x) => x;", "unsupported type decimal"), ("int F(int? x) => 1;", "unsupported type int?"),
        ("int F(string? x) => 1;", "unsupported type string?"), ("int F(ref int x) => x;", "is a reference"),
        ("int F(int x) { try { return x; } finally { } }", "Try"), ("int F(int x) => G(b: x, a: x); static int G(int a, int b) => a;", "unsupported argument"),
        ("int F(int x) => S; static int S = 3;", "FieldReference"), ("int F(int x) => (int)(double)x;", "Conversion"),
        ("int F(int[] x) { x[0] = 1; return 0; }", "ArrayElementReference"), ("bool F(int[] x, int[] y) => x == y;", "unsupported type object"),
        ("int F(int x) => new System.Random().Next();", "unsupported call"), ("int F(int x) => F(x);", "recursive call"),
        ("int F(int x) { System.Func<int> f = () => x; return f(); }", "unsupported type"), ("char F(string x) => x[0];", "unsupported type char"),
        ("async System.Threading.Tasks.Task<int> F(int x) => x;", "an async method"), ("T F<T>(T x) => x;", "a generic method"),
        ("int F(int x) => x; static Calc() { }", "static constructor"), ("int F(int x) => missing;", "CS0103")]:
    rejects(method, reason)
rows = translate(M + "int F(int x) => x.GetHashCode();\n" + M + "int G(int x) => F(x);\n" + M + "int H(int x) => x;")
assert rows["Calc.G"]["message"] == "calls Calc.F, which is unextracted" and isinstance(rows["Calc.H"], str), rows
for error, method in [("public static method", "[LeanModel] static int F(int x) => x;"), ("public static method", "[LeanModel] public int F(int x) => x;"),
                      ("the name of another model", M + "int F(int x) => x;\n" + M + "int F(long x) => 0;"), ("CS1", M + "int F(int x => x;")]:
    message = translate(method, code=254)
    assert message.startswith("Calc.cs:") and error in message, message
for contract in ("LeanModel", 'LeanModel(Refines = "f")', 'LeanModel(Refines = "../facts.f")', 'LeanEnsure("Bad", "facts.f")',
                 'LeanEnsure("refines", "facts.f")', 'LeanEnsure("a", "facts.f"), LeanEnsure("a", "facts.g")'):
    rows = translate(f"[{contract}] public static int F(int x) => x;")
    assert rows["Calc.F"]["message"] == "the contract is invalid", rows
failures = [str(case.exception()) for case in cases if case.exception()]
assert not failures, "\n".join(failures)
PY
echo 'test-contracts.sh: passed'
