#!/usr/bin/env bash
# Compares the flags that LeanCpp/Clang.lean rejects with those of langs/C/LeanC/Verify/Flags.lean, and checks the
# messages for the flags that hide other flags or load a plugin.
set -euo pipefail

root="$(cd "$(dirname "$0")/../.." && pwd)"
backend="$root/langs/Cpp"
mkdir -p "$backend/test-out"
scratch=$(mktemp -d "$backend/test-out/flags.XXXXXXXX")
trap 'rm -rf "$scratch"' EXIT
# shellcheck source=maint/Cpp/no-gcc.sh
source "$root/maint/Cpp/no-gcc.sh"
no_gcc "$scratch/no-gcc"

# The string literals of the definition $2 of the file $1, up to its message.
strings() {
    awk -v name="$2" '
        $0 ~ "def " name "[ :]" { inside = 1; found = 1; next }
        inside && /^$/ { exit }
        inside && !/compiled with/ { print }
        END { if (!found) exit 1 }' "$1" | grep -oE '"[^"]+"' | tr -d '"' | sort -u
}
for name in stoppingSanitizers layoutProblem; do
    strings "$root/langs/C/LeanC/Verify/Flags.lean" "$name" >"$scratch/$name.c"
    strings "$backend/LeanCpp/Clang.lean" "$name" >"$scratch/$name.cpp"
    test -s "$scratch/$name.c"
    missing=$(comm -23 "$scratch/$name.c" "$scratch/$name.cpp")
    if [[ -n $missing ]]; then
        printf 'LeanCpp/Clang.lean: %s lacks these flags of LeanC:\n%s\n' "$name" "$missing" >&2
        exit 1
    fi
done
grep -Fxq unsigned-shift-base "$scratch/stoppingSanitizers.c"
grep -Fxq -- -fshort-enums "$scratch/layoutProblem.c"
if grep -rnE '^import +(all +)?LeanC(\.|$)' "$backend/LeanCpp" "$backend/LeanCpp.lean" "$backend/LeanCppTest" "$backend/lean"; then
    echo "the C++ backend must not import LeanC" >&2
    exit 1
fi

{
    while read -r sanitizer; do
        printf '%s\t%s\n' "-fsanitize=undefined,$sanitizer -fno-sanitize-recover=all" \
            "compiled with -fsanitize=$sanitizer, which stops operations that the translation computes"
        printf '%s\t%s\n' "-fsanitize=$sanitizer" accepted
    done <"$scratch/stoppingSanitizers.c"
    while read -r flag; do
        if [[ $flag == *= ]]; then flag+=2; fi
        printf '%s\t%s\n' "$flag" "compiled with $flag, which changes the size of the type"
    done <"$scratch/layoutProblem.c"
    for flag in -fsanitize-trap=integer -fsanitize-undefined-trap-on-error; do
        printf '%s\t%s\n' "-fsanitize=integer $flag" \
            "compiled with -fsanitize=integer, which stops operations that the translation computes"
    done
    for flag in @flags.rsp --config --config=more.cfg --config-system-dir=/etc --config-user-dir=/etc; do
        printf '%s\t%s\n' "-O2 $flag" "the translation cannot read the flags of $flag; write them in the compile command"
    done
    for flag in -fplugin=plugin.so -fpass-plugin=plugin.so '-Xclang -load' '-Xclang -add-plugin' '-Xclang -plugin'; do
        printf '%s\t%s\n' "-O2 $flag -Xclang name" \
            "compiled with $flag, which loads a compiler plugin; the translation does not support plugins"
    done
    printf '%s\t%s\n' '-Xclang -fpass-plugin=plugin.so' \
        'compiled with -fpass-plugin=plugin.so, which loads a compiler plugin; the translation does not support plugins'
    printf '%s\t%s\n' -trigraphs '-trigraphs is not supported'
    printf '%s\t%s\n' '-x c' 'compiled with -x c, the translation needs C++20'
    for flags in -fwrapv -fno-strict-overflow -fno-wrapv '-fsanitize=undefined -fno-sanitize-recover=all' '-x c++' -Werror \
        '-Xclang -fno-pch-timestamp' '-O2 -Xclang'; do
        printf '%s\t%s\n' "$flags" accepted
    done
} >"$scratch/cases.txt"
cd "$backend"
lake build LeanCppTest.Verify.Flags
cut -f 1 "$scratch/cases.txt" | lake env lean --run LeanCppTest/Verify/Flags.lean >"$scratch/actual.txt"
diff -u <(cut -f 2 "$scratch/cases.txt") "$scratch/actual.txt"
if no_gcc_started; then exit 1; fi
echo "flags: $(wc -l <"$scratch/stoppingSanitizers.c") sanitizers and $(wc -l <"$scratch/layoutProblem.c") layout flags of LeanC are rejected, $(wc -l <"$scratch/cases.txt") cases"
