#!/usr/bin/env bash
# Run status on a committed sample of Python, TypeScript and PHP: test-status.sh <leanfran>
set -euo pipefail
compiler=$(realpath "$1")
root=$(cd "$(dirname "$0")/.." && pwd)
(cd "$root/langs/Python/samples/roman-numerals" && uv run --project ../.. "$compiler" --lang python status --package roman)
(cd "$root/langs/TypeScript" && pnpm install --frozen-lockfile && node node_modules/vite-plus/bin/vp pack)
(cd "$root/langs/TypeScript/samples/word-count" && "$compiler" --lang typescript status --package .)
(cd "$root/langs/PHP/samples/embed-range" && COMPOSER_DISABLE_NETWORK=1 composer install --no-interaction &&
    "$compiler" --lang php status)
echo "test-status.sh: status of the Python, TypeScript and PHP samples passed"
