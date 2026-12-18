#!/usr/bin/env bash
set -euo pipefail
root=$(cd -- "$(dirname -- "$0")/../.." && pwd)
sample=$(cd -- "${1:-$root/../sample}" && pwd)
revision=07bbaa6079cfdf640c5997a22e8248afd415908c
mkdir -p -- "$root/.claude-dev/wasm"
work=$(mktemp -d "$root/.claude-dev/wasm/sample.XXXXXXXX")
paths=(wasm/Reference.lean wasm/check.mjs)
for demo in leandantic schemafits; do
  for file in DemoBridge.lean lakefile.toml lake-manifest.json lean-toolchain; do
    paths+=("demos/$demo/$file")
  done
done
git -C "$sample" archive "$revision" "${paths[@]}" | tar -x -C "$work"
echo "Sample test workspace: $work"

python3 - "$work/wasm/check.mjs" <<'PY'
import sys
from pathlib import Path

path = Path(sys.argv[1])
source = path.read_text()
old = "assert.equal(engine.ccall('run', 'string', ['string'], [input]), expected[i], input)"
new = "assert.deepEqual(Buffer.from(engine.run(input)), Buffer.from(expected[i]), input)"
if source.count(old) != 1:
    raise SystemExit("unexpected sample harness at pinned revision")
path.write_text(source.replace(old, new))
PY

for demo in leandantic schemafits; do
  (
    cd "$work/demos/$demo"
    lake env "$root/.lake/build/bin/leanfran" --lang wasm build \
      --module-name DemoBridge --roots runDemo --output-dir "$work/$demo" --allow-lean-import
  )
  (cd "$work" && node wasm/check.mjs "$demo" "$work/$demo")
done
