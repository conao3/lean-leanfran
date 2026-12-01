cli=${LEANFRAN_CLI:-leanfran}

block_text() {
    (cd "$root" && find . \( -name .git -o -name .lake -o -name .leanfran -o -path "$skipped" \) -prune -o -type f -print) |
        sed 's,^\./,,' | LC_ALL=C sort |
        LC_ALL=C root="$root" blocks="$blocks" whole="$whole" awk '
            function out(line) {
                if (!named) print "== " path
                named = 1
                print line
            }
            {
                path = $0
                full = path ~ ENVIRON["whole"]
                if (!full && path !~ ENVIRON["blocks"]) next
                file = ENVIRON["root"] "/" path
                named = 0
                inside = 0
                while ((getline line < file) > 0) {
                    sub(/\r$/, "", line)
                    if (full) {
                        out(line)
                        continue
                    }
                    if (index(line, "LF_STRUCT")) out(line)
                    while (1) {
                        if (!inside) {
                            if (!match(line, /\/\*[ \t]*leanfran:lean/)) break
                            inside = 1
                            line = substr(line, RSTART + 2)
                        }
                        at = index(line, "*/")
                        if (!at) {
                            out(line)
                            break
                        }
                        out(substr(line, 1, at - 1))
                        line = substr(line, at + 2)
                        inside = 0
                    }
                }
                close(file)
            }'
}

# Without the compiler: the blocks are those of the last sync if their text is.
compare_text() {
    printf '%s\n' "$files" | while IFS= read -r file; do
        if [ ! -f "$root/$out/$file" ]; then
            echo "leanfran: $out/$file is missing; run 'leanfran --lang c sync'" >&2
            exit 1
        fi
    done || exit 1
    if command -v sha256sum >/dev/null 2>&1; then
        found=$(block_text | sha256sum)
    else
        found=$(block_text | shasum -a 256)
    fi
    if [ "${found%% *}" != "$digest" ]; then
        echo "leanfran: the text of the Lean blocks is not that of the last sync, and comparing the blocks needs $1; run 'leanfran --lang c sync'" >&2
        exit 1
    fi
    exit 0
}

if ! command -v "$cli" >/dev/null 2>&1; then
    compare_text "the compiler \`leanfran\` on PATH (or set LEANFRAN_CLI)"
fi
if [ "$needs_clang" = 1 ] && ! command -v clang >/dev/null 2>&1; then
    compare_text "clang on PATH"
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
