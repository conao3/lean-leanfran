#!/usr/bin/env bash
# Check that every backend's Makefile has the shared targets, lakefile.toml covers every
# include_str target with needs, and Lean toolchain version constants stay synchronized.
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
targets=(build test test-generate check-samples check-verify check-cli check format format-check gen-externs)
failed=0
for backend in Rust Python TypeScript Clojure PHP Go C Java Ruby Swift CSharp Elixir Kotlin Dart Zig Cpp Elisp Verilog SQL DynamoDB; do
    for target in "${targets[@]}"; do
        if ! make -C "$root/langs/$backend" -n "$target" >/dev/null 2>&1; then
            printf 'test-make-targets.sh: langs/%s/Makefile has no target %s\n' "$backend" "$target" >&2
            failed=1
        fi
    done
    for target in test verify; do
        if ! make -C "$root/langs/$backend/samples" -n "$target" >/dev/null 2>&1; then
            printf 'test-make-targets.sh: langs/%s/samples/Makefile has no target %s\n' "$backend" "$target" >&2
            failed=1
        fi
    done
done

# The edit loop of the host backends, and the scripts that run at the same time as others: those that measure time
# and the samples, which write in the repository, run on their own.
for backend in Rust Python TypeScript Clojure PHP Go C Java Ruby Swift CSharp Elixir Kotlin Dart Zig Cpp; do
    for target in externs-check check-fast; do
        if ! make -C "$root/langs/$backend" -n "$target" >/dev/null 2>&1; then
            printf 'test-make-targets.sh: langs/%s/Makefile has no target %s\n' "$backend" "$target" >&2
            failed=1
        fi
    done
    parallel=$(make -C "$root/langs/$backend" -n check check-verify 2>/dev/null |
        awk '/run-parallel\.sh/ { inside = 1 } inside { print } !/\\$/ { inside = 0 }')
    if [[ $parallel != *test-theorems.sh* ]]; then
        printf 'test-make-targets.sh: langs/%s does not run test-theorems.sh with run-parallel.sh\n' "$backend" >&2
        failed=1
    fi
    if grep -E 'test-(complexity|[a-z-]*cost|[a-z-]*samples)|-C samples' <<<"$parallel" >&2; then
        printf 'test-make-targets.sh: langs/%s runs these commands with run-parallel.sh\n' "$backend" >&2
        failed=1
    fi
done

secondary_backends=(Python TypeScript Clojure PHP Go Java Ruby Elixir Kotlin Cpp)
for backend in "${secondary_backends[@]}"; do
    if ! make -C "$root/langs/$backend" -n check-secondary >/dev/null 2>&1; then
        printf 'test-make-targets.sh: langs/%s/Makefile has no target check-secondary\n' "$backend" >&2
        failed=1
    fi
done

# replacement <backend> <directory> <command> [<script> <command>]: `make check-secondary` runs a sample whose lock has
# a proved function in the place of its specification. The commands are regular expressions for a line of `make -n`
# and for one of the script that the line runs.
replaced=()
replacement() {
    local backend=$1 sample=langs/$1/$2 command=$3 script=${4:-} text=${5:-}
    replaced+=("$backend")
    if [[ $backend != PHP ]] && ! git -C "$root" grep -q '"csimp"' -- "$sample/leanfran.lock"; then
        printf 'test-make-targets.sh: %s/leanfran.lock has no replaced function\n' "$sample" >&2
        failed=1
    fi
    if ! grep -Eq -- "$command" <<<"$(make -C "$root/langs/$backend" -n check-secondary 2>/dev/null)" ||
        { [[ -n $script ]] && ! grep -Eq -- "$text" "$root/$script"; }; then
        printf 'test-make-targets.sh: check-secondary of langs/%s does not run %s\n' "$backend" "$sample" >&2
        failed=1
    fi
}
replacement Python samples/verified-python 'maint/Python/test-samples\.sh' \
    maint/Python/test-samples.sh '^    LEANFRAN_CLI=\$cli samples/run\.sh "\$s"$'
replacement TypeScript samples/verified-typescript '^for s in .* verified-typescript.*; do \./run\.sh \$s '
replacement Clojure samples/verified-clojure 'make -C verified-clojure test$' \
    langs/Clojure/samples/verified-clojure/test.sh 'clojure .*verified\.main'
# The lock of the PHP fixture is written by the script.
replacement PHP tests/fixtures/replaced 'maint/PHP/test-replaced\.sh' \
    maint/PHP/test-replaced.sh '^diff -u before\.txt <\(php main\.php\)$'
replacement Go samples/verified-nibble 'maint/Go/test-verify-samples\.sh' \
    maint/Go/test-verify-samples.sh '^for sample in .*verified-nibble'
replacement Java samples/verified-clamp 'maint/Java/test-samples\.sh' \
    maint/Java/test-samples.sh '^compile_java samples/verified-clamp/src$'
replacement Ruby samples/verified-clamp '^cd verified-clamp && .* && ruby .*main\.rb$'
replacement Elixir samples/verified-clamp '/verified-clamp" && .* && mix test'
replacement Kotlin samples/verified-clamp '^java .*/verified-clamp/classes.*\.MainKt'
replacement Cpp samples/verified-clamp 'maint/Cpp/test-samples\.sh' \
    maint/Cpp/test-samples.sh '&::pricing::clamp\);'
if [[ ${replaced[*]} != "${secondary_backends[*]}" ]]; then
    printf 'test-make-targets.sh: the replaced samples of [%s] are not those of [%s]\n' \
        "${replaced[*]}" "${secondary_backends[*]}" >&2
    failed=1
fi

# `make check-secondary` of C++ leaves out the scripts that start no compiler of GCC, and only when clang-identity.sh has
# found the Clang of `make check`. The Makefile reads the result of that script, so this check uses a copy of links with
# a result of its own.
clang_scripts=(test-cli.sh test-flags.sh test-lex.sh test-scan.sh test-verify.sh)
cpp=$(mktemp -d)
trap 'rm -rf "$cpp"' EXIT
mkdir -p "$cpp/langs/Cpp/test-out"
ln -s "$root/maint" "$cpp/maint"
for file in "$root/langs/Cpp/"*; do
    if [[ $file != */test-out ]]; then ln -s "$file" "$cpp/langs/Cpp/"; fi
done
# cpp_scripts <same|different>: the scripts of maint/Cpp/ in `check-secondary-verify` after that result.
cpp_scripts() {
    echo "$1" >"$cpp/langs/Cpp/test-out/clang-identity"
    LEANFRAN_CPP_SECONDARY=1 make -C "$cpp/langs/Cpp" -n check-secondary-verify 2>/dev/null |
        grep -Eo 'maint/Cpp/test-[a-z-]+\.sh' | sed 's|.*/||' | LC_ALL=C sort -u
}
different=$(cpp_scripts different)
same=$(cpp_scripts same)
if [[ -z $same || $(LC_ALL=C comm -23 <(echo "$different") <(echo "$same")) != "$(printf '%s\n' "${clang_scripts[@]}")" ||
    -n $(LC_ALL=C comm -13 <(echo "$different") <(echo "$same")) ]]; then
    printf 'test-make-targets.sh: check-secondary-verify of langs/Cpp runs [%s] with another Clang and [%s] with the same one; the difference is not [%s]\n' \
        "${different//$'\n'/ }" "${same//$'\n'/ }" "${clang_scripts[*]}" >&2
    failed=1
fi

# Ensure root Makefile secondary-shell backends match secondary_backends above.
while IFS= read -r mf_backend; do
    [[ -n "$mf_backend" ]] || continue
    found=0
    for listed in "${secondary_backends[@]}"; do
        if [[ "$listed" == "$mf_backend" ]]; then found=1; break; fi
    done
    if [[ $found == 0 ]]; then
        printf 'test-make-targets.sh: Makefile checks secondary shell for %s, missing from test-make-targets.sh\n' "$mf_backend" >&2
        failed=1
    fi
done < <(sed -En 's/.*"\$\$backend:\$@" = ([A-Za-z0-9]+):check.*/\1/p' "$root/Makefile")

if ! python3 - "$root" <<'PY'; then
import pathlib
import re
import subprocess
import sys
import tomllib

root = pathlib.Path(sys.argv[1]).resolve()
errors: list[str] = []


def fail(msg: str) -> None:
    errors.append(f"test-make-targets.sh: {msg}")


# 1. Verify every `include_str` in tracked `.lean` files is covered by `needs` in root `lakefile.toml`
#    and in `langs/<Backend>/lakefile.toml` or the package that it requires by path.
def load_lakefile(path: pathlib.Path):
    pkg_dir = path.parent.resolve()
    data = tomllib.loads(path.read_text(encoding="utf-8"))
    inputs: dict[str, tuple[str, pathlib.Path]] = {}
    for entry in data.get("input_file", []):
        name = entry["name"]
        rel = entry.get("path", name)
        inputs[name] = ("file", (pkg_dir / rel).resolve())
    for entry in data.get("input_dir", []):
        name = entry["name"]
        rel = entry.get("path", name)
        inputs[name] = ("dir", (pkg_dir / rel).resolve())
    libs = []
    for lib in data.get("lean_lib", []):
        src_dir = (pkg_dir / lib.get("srcDir", ".")).resolve()
        libs.append((lib["name"], src_dir, list(lib.get("needs", []))))
    requires = [
        (pkg_dir / req["path"]).resolve() / "lakefile.toml" for req in data.get("require", []) if "path" in req
    ]
    return inputs, libs, requires


def covers_target(
    inputs: dict[str, tuple[str, pathlib.Path]],
    needs: list[str],
    target: pathlib.Path,
) -> bool:
    for need_name in needs:
        entry = inputs.get(need_name)
        if not entry:
            continue
        kind, input_path = entry
        if kind == "file" and input_path == target:
            return True
        if kind == "dir" and (target == input_path or input_path in target.parents):
            return True
    return False


def check_coverage_in_lakefile(
    lakefile: pathlib.Path,
    lean_file: pathlib.Path,
    target: pathlib.Path,
) -> None:
    inputs, libs, requires = load_lakefile(lakefile)
    rel_lake = lakefile.relative_to(root)
    rel_lean = lean_file.relative_to(root)
    rel_target = target.relative_to(root)
    owner = None
    for lib_name, src_dir, needs in libs:
        lib_root_file = src_dir / f"{lib_name}.lean"
        lib_root_dir = src_dir / lib_name
        if lean_file == lib_root_file or lib_root_dir in lean_file.parents:
            owner = (lib_name, needs)
            break
    if owner is None:
        required = [path for path in requires if path.is_file() and path.is_relative_to(root)]
        if required:
            for path in required:
                check_coverage_in_lakefile(path, lean_file, target)
            return
        fail(f"{rel_lake} has no [[lean_lib]] owning {rel_lean}")
        return
    lib_name, needs = owner
    if not covers_target(inputs, needs, target):
        fail(
            f"{rel_lake} [[lean_lib]] {lib_name!r} needs={needs} does not cover "
            f"include_str {rel_target} in {rel_lean}"
        )


tracked = subprocess.check_output(
    ["git", "-C", str(root), "ls-files", "*.lean"],
    text=True,
).splitlines()

include_re = re.compile(r'\binclude_str\s+"([^"]+)"')
include_count = 0
for rel in tracked:
    lean_path = (root / rel).resolve()
    if not lean_path.is_file():
        continue
    text = lean_path.read_text(encoding="utf-8")
    for m in include_re.finditer(text):
        include_count += 1
        inc_rel = m.group(1)
        target = (lean_path.parent / inc_rel).resolve()
        if not target.is_file():
            fail(f"{rel}: include_str target does not exist: {inc_rel}")
            continue
        check_coverage_in_lakefile(root / "lakefile.toml", lean_path, target)
        parts = pathlib.Path(rel).parts
        if len(parts) >= 2 and parts[0] == "langs":
            backend_lakefile = root / "langs" / parts[1] / "lakefile.toml"
            if backend_lakefile.is_file():
                check_coverage_in_lakefile(backend_lakefile, lean_path, target)

if include_count == 0:
    fail("found zero include_str occurrences across tracked .lean files")

# 2. Verify Lean toolchain version synchronization across toolchain, Nix, installer, Wasm, and runtimes.
tc_raw = (root / "lean-toolchain").read_text(encoding="utf-8").strip()
m_tc = re.fullmatch(r"leanprover/lean4:v(\d+\.\d+\.\d+)", tc_raw)
if not m_tc:
    fail(f"lean-toolchain has unexpected format: {tc_raw!r}")
else:
    lean_ver = m_tc.group(1)
    version_checks: list[tuple[str, str]] = [
        ("maint/install.sh", r'^LEAN_TOOLCHAIN="leanprover/lean4:v([^"]+)"$'),
        ("flake.nix", r'codeload\.github\.com/leanprover/lean4/tar\.gz/refs/tags/v([0-9.]+)"'),
        ("langs/C/LeanC/Wasm.lean", r'^private def version : String := "([^"]+)"$'),
        ("langs/C/support/wasm/lean_c.py", r'^VERSION = "([^"]+)"$'),
        ("langs/TypeScript/src/bootstrap.ts", r'^const EXPECTED_LEAN_VERSION = "([^"]+)"$'),
        ("langs/TypeScript/src/embed.ts", r'^export const LEAN_VERSION: string = "([^"]+)"$'),
        ("langs/Python/src/leanfran/embed.py", r'^LEAN_VERSION = "([^"]+)"$'),
        ("langs/Rust/crates/cargo-leanfran/src/project.rs", r'^pub const LEAN_VERSION: &str = "([^"]+)";$'),
        ("langs/PHP/src/Lean.php", r"^\s*public const LEAN_VERSION = '([^']+)';$"),
        ("langs/Go/internal/embed/project.go", r'^const LeanVersion = "([^"]+)"$'),
        ("langs/Java/src/main/java/io/github/conao3/leanfran/Lean.java", r'^\s*public static final String LEAN_VERSION = "([^"]+)";$'),
        ("langs/Ruby/lib/leanfran/version.rb", r"^\s*LEAN_VERSION = '([^']+)'$"),
        ("langs/Swift/Sources/Leanfran/Version.swift", r'^\s*public static let lean = "([^"]+)"$'),
        ("langs/CSharp/src/Leanfran/LeanfranVersion.cs", r'^\s*public const string LeanVersion = "([^"]+)";$'),
        ("langs/Elixir/lib/leanfran/version.ex", r'^\s*def lean_version, do: "([^"]+)"$'),
        ("langs/Kotlin/src/main/kotlin/io/github/conao3/leanfran/kotlin/Lean.kt", r'^\s*public const val LEAN_VERSION: String = "([^"]+)"$'),
        ("langs/Dart/lib/src/version.dart", r"^const String leanVersion = '([^']+)';$"),
        ("langs/Zig/src/version.zig", r'^pub const lean_version = "([^"]+)";$'),
    ]
    for rel_file, pattern in version_checks:
        fpath = root / rel_file
        if not fpath.is_file():
            fail(f"missing version file {rel_file}")
            continue
        ftext = fpath.read_text(encoding="utf-8")
        m_v = re.search(pattern, ftext, re.MULTILINE)
        if not m_v:
            fail(f"could not extract Lean version from {rel_file}")
        elif m_v.group(1) != lean_ver:
            fail(f"{rel_file} has Lean {m_v.group(1)!r}, expected {lean_ver!r} from lean-toolchain")

    for tc_rel in subprocess.check_output(
        ["git", "-C", str(root), "ls-files", "*lean-toolchain"],
        text=True,
    ).splitlines():
        tc_path = root / tc_rel
        if tc_path.is_file() and tc_path.read_text(encoding="utf-8").strip() != tc_raw:
            fail(f"{tc_rel} differs from root lean-toolchain ({tc_raw})")

if errors:
    for err in errors:
        print(err, file=sys.stderr)
    sys.exit(1)
PY
    failed=1
fi

if [[ $failed != 0 ]]; then exit 1; fi
echo "test-make-targets.sh: ${#targets[@]} shared backend targets, 2 sample targets, the edit loop and the parallel scripts of the hosts, ${#secondary_backends[@]} secondary targets with a replaced sample, the scripts of C++ with another Clang, lakefile needs, and Lean toolchain sync passed"
