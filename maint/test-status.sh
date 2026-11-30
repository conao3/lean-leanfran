#!/usr/bin/env bash
# Run status on a committed sample of Python, TypeScript and PHP: test-status.sh <leanfran>
set -euo pipefail
compiler=$(realpath "$1")
root=$(cd "$(dirname "$0")/.." && pwd)
fresh() {
    local printed
    "$@"
    printed=$("$@" --output json)
    [[ $printed == '{"blocks":[],"functions":[],"theorems":[]}' ]] || { echo "test-status.sh: $*: $printed" >&2; return 1; }
}
(cd "$root/langs/Python/samples/roman-numerals" && fresh uv run --project ../.. "$compiler" --lang python status)
(cd "$root/langs/TypeScript" && pnpm install --frozen-lockfile && node node_modules/vite-plus/bin/vp pack)
(cd "$root/langs/TypeScript/samples/word-count" && fresh "$compiler" --lang typescript status)
(cd "$root/langs/PHP/samples/embed-range" && COMPOSER_DISABLE_NETWORK=1 composer install --no-interaction &&
    fresh "$compiler" --lang php status)
echo "test-status.sh: status of the Python, TypeScript and PHP samples passed"
