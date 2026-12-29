#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../../langs/Elisp"
compiler=../../.lake/build/bin/leanfran
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

generate() {
    lake env "$compiler" --lang elisp module generate "$@"
}

generate --module-name Example --output-file "$work/example.el"
generate --module-name Bridge --roots Bridge.run Bridge.validate --output-file "$work/bridge.el"
"$compiler" generate
cmp "$work/example.el" .lake/generated/example.el

.lake/build/bin/elisp-oracle > "$work/expected"
emacs -Q --batch --eval '(setq byte-compile-error-on-warn t)' \
    -f batch-byte-compile "$work/example.el" "$work/bridge.el"
for suffix in el elc; do
    emacs -Q --batch -l "$work/example.$suffix" -l "$work/bridge.$suffix" \
        -l Test.el > "$work/actual"
    diff -u "$work/expected" "$work/actual"
done

reject() {
    local status=0
    generate --module-name Bridge --roots "Bridge.$1" --output-file "$work/bad.el" \
        > "$work/error" 2>&1 || status=$?
    [[ $status == 254 && ! -e $work/bad.el ]]
    grep -F "$2" "$work/error"
}

reject invalid 'invalid Elisp extern'
reject unknown 'unsupported Elisp extern'
