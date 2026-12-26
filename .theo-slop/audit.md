# Stage 1 audit

Five findings for independent verification. No fixes or test removals.
A5 is also the single CI win. The source-map performance experiment is
separate from the correctness finding.

## Reproduction and boundaries

**A1. Python diagnostic positions.** From the repository root run
`PYTHONPATH=langs/Python/src python3 -B` with this input.

```python
from pathlib import Path
from tempfile import TemporaryDirectory
from types import SimpleNamespace
from leanfran import scan

with TemporaryDirectory() as d:
    p = Path(d) / "case.py"
    p.write_text('# x\u2028abc\nx = lean("abc")\n')
    block = SimpleNamespace(file=p, line=2, source="abc")
    print(scan.source_map(p.parent, block))
```

Observed column 4 and [[0, 2, 4]]. The call starts at column 5 and
the string content at 11. The separator splits a comment for splitlines()
but leaves physical line numbering intact for Python. The token lookup
then falls back to the incorrect call position.

**A2. Interruption check.** In this container the final assertion failed
in all five original runs without a child subreaper. Inspecting the exact
child with ps immediately before failure showed state Z. With a subreaper
one of five original runs still failed, consistent with a race. Keep the
victim and the termination coverage. A bounded check for an actually live
process needs a portable implementation.

**A3. TypeScript constants.** The repeated primitive assertion checks
value stability. It cannot detect a missing cache. Preserve the value
test and independently observe evaluation count. The differential suite
already checks identity for two object constants.

**A4. Wasm help.** The CLI snapshot reproduces the repeated variadic
marker directly from the running Wasm help handler.

**A5. Worker counting.** Only the marker hold is a timing candidate.
See ci-wins.md for raw results and the caveat about scheduler load.

## Scope

The API snapshot evaluates the root and 19 backend Program values after
lake build +Main, plus Wasm build help. It also lists project keys, MCP
schemas in brief and the Python exports relevant to the scan. It does
not inventory every host package symbol. The baseline exercises the root
LeanfranTest suite. The separate shell probes are excluded from its
flake count. Some early runs overlapped the Main build and CI probes.

Review covered shared CLI and test code, Python scanning and runtime,
workflow scripts and a repository scan for adjacent repeated assertions
and single-use private Lean definitions. No further deletion supported.
Python test_public.py:84-85 reuses a handle and checks it afterwards.
The C++ repeated builds exercise incremental behavior. Go's private
secret is an export fixture. No victim sleeps counted. The Nix backend
matrix was outside the measured suite.
