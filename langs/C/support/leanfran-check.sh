cli=${LEANFRAN_CLI:-leanfran}
if ! command -v "$cli" >/dev/null 2>&1; then
    echo "leanfran: comparing the Lean blocks needs the compiler \`leanfran\` on PATH (or set LEANFRAN_CLI)" >&2
    exit 1
fi
code=0
rows=$("$cli" --lang c status --dir "$root" --output json 2>/dev/null) || code=$?
if [ "$code" -gt 1 ]; then
    "$cli" --lang c status --dir "$root" --output json >/dev/null
    exit 1
fi
row=$(printf '%s\n' "$rows" | sed 's/],"functions":.*//' | tr '{' '\n' |
    sed -n -e 's/^"changed":true,"name":"\([^"]*\)".*/\1/p' \
        -e 's/^"file":"[^"]*","name":"\([^"]*\)","status":"missing".*/\1/p' | head -n 1)
if [ -z "$row" ]; then
    exit 0
fi
if [ "$LEANFRAN_AUTO_SYNC" != 1 ]; then
    echo "leanfran: the Lean block $row is out of date; run 'leanfran --lang c sync'" >&2
    exit 1
fi
code=0
LEANFRAN_AUTO_SYNC=0 "$cli" --lang c sync --dir "$root" >&2 || code=$?
if [ "$code" -ne 0 ]; then
    echo "leanfran: \`leanfran --lang c sync --dir $root\` failed (exit $code)" >&2
    exit 1
fi
echo "leanfran: regenerated the Lean block $row of $root" >&2
