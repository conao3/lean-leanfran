#!/usr/bin/env bash
# Compare the texts that the generated Dart computes, on the VM and compiled ahead of time, with those of Lean's C
# backend, byte by byte. The vectors reach the functions of the runtime.
set -euo pipefail
source "$(dirname "$0")/env.sh"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
export LEANFRAN_TEST_VALUE='value é$'
unset LEANFRAN_TEST_ABSENT

dart_generate Vectors "$work"
grep -Fq '/// Include automatic cases.' "$work/Vectors.dart"
cat >"$work/diff.dart" <<'DART'
import 'dart:io';
import 'package:leanfran/rt.dart' as rt;
import 'Vectors_names.dart';

void main() {
  final count = l_count() as int;
  for (var i = 0; i < count; i++) {
    final text = l_vector(i, 0);
    stdout.add((text as rt.LeanString).bytes.sublist(0));
    rt.dec(text);
  }
}
DART
mkdir "$work/native"
(cd "$work/native" && "$package/.lake/build/bin/dart-oracle") >"$work/expected"
status=0
dart_both "$work/diff.dart" || status=1
for mode in jit aot; do
    if ! cmp "$work/expected" "$work/diff.$mode"; then
        echo "test-diff.sh: the output of $mode differs from that of C:"
        diff --text "$work/expected" "$work/diff.$mode" | cut -c1-400 | head -40 || true
        status=1
    fi
done
[[ $status == 0 ]] || exit 1
# Each extern that the vectors do not reach is listed, so that a new one does not stay without a comparison unnoticed.
python3 - "$work" "$package/LeanDart/RuntimeExterns.lean" <<'PY'
import json
import re
import sys
from pathlib import Path

[summary] = json.loads(Path(sys.argv[1], "Vectors.json").read_text("utf-8"))
known = re.findall(r'⟨"(\w+)"', Path(sys.argv[2]).read_text("utf-8"))
rest = sorted(set(known) - set(summary["externs"]))
print(f"{len(known) - len(rest)} of {len(known)} externs reached; not reached: {', '.join(rest) or 'none'}")
PY
echo "test-diff.sh: $(wc -l <"$work/expected") lines, $(wc -c <"$work/expected") bytes agree on the VM and compiled"
