#!/usr/bin/env bash
# Compare the command line of leanfran with maint/cli-expect: test-cli.sh <path to leanfran>
# maint/cli-expect/leanfran.txt holds the lines without --lang and maint/cli-expect/<language>.txt the lines of
# `leanfran --lang <language>`; every language supported by --lang must have an expectation file.
set -euo pipefail

leanfran=${1:?usage: maint/test-cli.sh <path to leanfran>}
leanfran=$(cd "$(dirname "$leanfran")" && pwd)/$(basename "$leanfran")
here=$(cd "$(dirname "$0")" && pwd)
cli_expect_name=test-cli.sh
# shellcheck source=cli-expect/lib.sh
source "$here/cli-expect/lib.sh"

# The output of --lang <language> <flag> and <flag> --lang <language> must be the same.
same() {
    local lang=$1 flag=$2 first second first_status=0 second_status=0
    first=$("$leanfran" --lang "$lang" "$flag" 2>&1) || first_status=$?
    second=$("$leanfran" "$flag" --lang "$lang" 2>&1) || second_status=$?
    cli_expect_count=$((cli_expect_count + 1))
    if [[ $first != "$second" || $first_status != "$second_status" ]]; then
        cli_expect_fail "--lang $lang $flag: '$first' ($first_status) before the flag, '$second' ($second_status) after it"
    elif [[ $first_status != 0 ]]; then
        cli_expect_fail "--lang $lang $flag: expected status 0, found $first_status"
    fi
}

for lang in rust python typescript clojure php go c java wasm ruby swift csharp verilog elixir kotlin sql dart zig cpp; do
    same "$lang" --version
done
for lang in rust python typescript clojure php go c java wasm ruby swift csharp verilog elixir kotlin sql dart zig cpp; do
    printed=$("$leanfran" --lang "$lang" --generator-version)
    [[ $printed =~ ^[0-9]+$ ]] || cli_expect_fail "--lang $lang --generator-version printed '$printed'"
    same "$lang" --generator-version
done

config_check() (
    local work config status=0
    work=$(mktemp -d)
    trap 'rm -rf "$work"' EXIT
    cd "$work"
    mkdir -p app/src
    config=app/leanfran.toml
    # These paths intentionally do not exist. Config validation must not invoke Lake or host tools.
    export LAKE="$work/no-lake"
    cat > "$config" <<'EOF'
[embed.typescript]
paths = ["missing"]
option = "undefined"
[embed.python]
[embed.c]
[[generate]]
lang = "go"
lake-dir = "missing"
output-dir = "out"
path = "example.org/generated"
modules = ["Example.*"]
[[generate]]
lang = "typescript"
lake-dir = "missing"
output-dir = "out/ts"
modules = [{ name = "Example", as = "public" }]
[[generate]]
lang = "java"
lake-dir = "missing"
output-dir = "out/java"
path = "org.example"
modules = [{ name = "Shop.Cart", as = "cart" }]
EOF
    "$leanfran" config check --dir app/src --output json > success.out 2> errors || return 1
    [[ $(cat success.out) == '{"embed":["typescript","python","c"],"generate":["go","typescript","java"]}' ]] || return 1
    [[ ! -s errors && ! -e app/out && ! -e app/.leanfran && ! -e app/.lake ]] || return 1
    "$leanfran" config check --dir app > success.out 2> errors || return 1
    [[ $(cat success.out) == 'leanfran: '*'/leanfran.toml is valid (3 embed, 3 generate)' ]] || return 1

    for invalid in 'modules = ["Shop.Cart"]' \
        'modules = ["Shop.Cart"]\npath = "org.class"' \
        'modules = [{ name = "Shop.Cart", as = "shop.cart" }]\npath = "org.example"' \
        'modules = ["Shop.Cart"]\npath = "org.example"\nbind = { "Shop" = "invalid/pkg" }' \
        'modules = ["Shop.Cart"]\npath = "org.example"\ntag-key = "type"'; do
        status=0
        printf '[[generate]]\nlang = "java"\nlake-dir = "missing"\noutput-dir = "out"\n%b\n' "$invalid" > "$config"
        "$leanfran" config check --dir app > failed.out 2> errors || status=$?
        [[ $status == 254 && ! -s failed.out && -s errors && ! -e app/out ]] || return 1
    done
    status=0
    printf '[embed.typescript]\noption = "maybe"\n' > "$config"
    "$leanfran" config check --dir app --output json > failed.out 2> errors || status=$?
    [[ $status == 254 && ! -s failed.out ]] || return 1
    [[ $(cat errors) == *"leanfran.toml:2:10: error: 'option' must be \"null\" or \"undefined\"" ]] || return 1
    status=0
    "$leanfran" status --dir app > failed.out 2> errors || status=$?
    [[ $status == 254 && ! -s failed.out ]] || return 1
    [[ $(cat errors) == *"leanfran.toml:2:10: error: 'option' must be \"null\" or \"undefined\"" ]] || return 1
    status=0
    "$leanfran" --lang typescript sync --dir app > failed.out 2> errors || status=$?
    [[ $status == 254 && ! -s failed.out ]] || return 1
    [[ $(cat errors) == *"leanfran.toml:2:10: error: 'option' must be \"null\" or \"undefined\"" ]] || return 1

    printf '[[generate]]\nlang = "go"\n' > "$config"
    status=0
    "$leanfran" config check --dir app --output json > failed.out 2> errors || status=$?
    [[ $status == 254 && ! -s failed.out ]] || return 1
    [[ $(cat errors) == *"leanfran.toml:1:1: error: 'lake-dir' is required" ]] || return 1

    printf '# empty project\n' > "$config"
    "$leanfran" config check --dir app --output json > success.out 2> errors || return 1
    [[ $(cat success.out) == '{"embed":[],"generate":[]}' && ! -s errors ]] || return 1

    rm "$config"
    status=0
    "$leanfran" config check --dir app > failed.out 2> errors || status=$?
    [[ $status == 252 && ! -s failed.out ]] || return 1
    [[ $(cat errors) == "leanfran: no leanfran.toml in "*"/app or a directory above it" ]]
)
cli_expect_count=$((cli_expect_count + 1))
config_check || cli_expect_fail "config check: expected a read-only validation summary or a file diagnostic"

cli_expect_run "$here/cli-expect/leanfran.txt" leanfran "$leanfran"
help_langs=$("$leanfran" --help | sed -En '1s/^usage: leanfran --lang <([^>]+)>.*/\1/p' | tr '|' ' ')
if [[ -z $help_langs ]]; then
    cli_expect_fail "could not parse --lang list from 'leanfran --help'"
    help_langs="rust python typescript clojure php go c java wasm ruby swift csharp verilog elixir kotlin sql dart zig cpp"
fi
skipped=()
for lang in $help_langs; do
    if [[ -f $here/cli-expect/$lang.txt ]]; then
        cli_expect_run "$here/cli-expect/$lang.txt" leanfran "$leanfran" --lang "$lang"
    else
        skipped+=("$lang")
    fi
done
if [[ ${#skipped[@]} -gt 0 ]]; then
    cli_expect_fail "missing expectation file(s) in maint/cli-expect: ${skipped[*]}"
fi

if [[ $cli_expect_failures -gt 0 ]]; then
    echo "test-cli.sh: $cli_expect_failures of $cli_expect_count checks failed" >&2
    exit 1
fi
echo "test-cli.sh: $cli_expect_count checks passed"
