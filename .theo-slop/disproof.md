# Independent disproof at c99b48b163fb683e55ddf713749a4419faa330c3

Four findings survived, none were disproved and one was vetoed. A5 is also the sole CI candidate. The separate performance experiment is outside the five audit IDs.

The Stage 1 baseline covers LeanfranTest only. Its ten clean runs cannot rule out the shell failure or backend defects. This review used targeted probes and source inspection. No compiler, API, fixture, workflow or runtime files changed.

## A1 Python diagnostic columns (survived)

A comment containing U+2028, U+2029 or form feed shifts physical line indexing. Both origin and token offsets are wrong.

With LF and CRLF, a comment consisting of "# x", the separator and "abc" before `x = lean("abc")` produced column 4 and [[0,2,4]]. Removing the separator gave column 5 and [[0,2,11]]. With `"a" "bc"` the second entry [1,2,15] also disappeared. The AST counts physical lines while splitlines treats the separator as a new line. Even _source_line returned "abc" for line 2.

Use LF boundaries after universal newline conversion in all three lookups (scan.py lines 120, 202 and 294). Preserve byte offsets and character columns. The block loop at 477 passes these positions to Leanfran/Embed/Diagnostics.lean locate. The fake maps in maint/test-embed.sh exercise the consumer but bypass Python tokenization. Keep source_map and all eight package exports intact.

## A2 Interruption false positive (survived)

The assertion treats an exited zombie as a running child. Keep the 30 s victim and status 143 check.

Replayed the interruption section of maint/test-run-parallel.sh with ps around TERM. PID 909 was S before TERM and Z under PID 1 at failure. With a Linux subreaper PID 929 went from S to Z under the subreaper. Both passed the status check and failed kill -0 at line 60. The S observations are live controls. run-parallel.sh finish signals each process group and waits for worker PIDs only. Grandchildren can await reaping independently.

Bound the observation period and distinguish gone or Z from live. Fail for a persistent live child or an indeterminate observation. Preserve process-group termination, the readiness loop and the entire victim sleep. Check portability on macOS before adopting a process-state probe.

## A3 Single evaluation test (survived)

The test passes with caching disabled. Preserve both public calls and add an observable evaluation count.

LeanTsTest/Public.lean:37 defines answer as 42. Generate.lean:118-122 wraps a nullary target in L.lazy and converts the result. The runtime index re-exports marshal.ts:1140. With Node 24 the exported lazy returned 42n twice for one counted invocation. Isolating the same function with identity marking for the primitive and changing ??= to = in memory produced two invocations. Both value comparisons still passed.

This is a test coverage defect only. The second call in public.test.ts:258-259 can catch unstable returns, so deleting it would lose coverage. Keep big and the grid/cell identity checks in test/difftest/vectors.mjs:370. Those test objects, not the primitive evaluation count. Exercise a counted thunk without changing the public fixture or runtime exports.

## A4 Wasm help (survived)

The variadic marker appears twice. Only the Wasm metavar needs correction.

The pinned help snapshot contains `--roots <name> ... ... (required)`. Wasm.lean:158 supplies the first marker and Leanfran/Cli/Usage.lean:6-17 adds the second for .many. Module/Run.lean:39 supplies just <Name>. Parse.lean:29 consumes .many independently of metavar. maint/C/test-wasm.sh:20 checks only the flag name and later exercises missing, duplicate and multiple roots.

Limit the correction to <name> in that option so help reads `--roots <name> ... (required)`. Preserve arity, required status, parseRoots and export order. This was a source and snapshot check. Lean was unavailable for a fresh help run.

## A5 Worker-count delay (vetoed)

The faster probes can miss a wrong worker limit. Retain the fixture until a replacement preserves both bounds.

ci.yml:34 runs this test. Isolated the four count cases in maint/test-run-parallel.sh:35-45. The original took 5.123 s. Delaying starts of commands 2 through 4 by 200 ms made the 100 ms hold observe one worker instead of two at the default limit.

In memory, each worker kept its marker until the expected count was visible or a shared release file appeared. The observer recorded the count and touched release. Polling was bounded at 200 rounds of 10 ms with a fresh release file per case. This took 0.098 s unloaded and passed in 0.637, 0.680 and 0.656 s with six busy loops sharing one CPU. It passed staggered starts and rejected forced limits of one and three under load for expected two. But repeating just the default case with three forced workers unloaded yielded seven false passes in eight trials. The first two can release before the third registers.

The time saving is real but the upper-bound check is unreliable. Reject both tested substitutions. Leave ordering, failure and cancellation sleeps untouched. No workflow or actions.lock change.

## Separate source-map benchmark (survived)

Reran the 10wh.md prototype on CPython 3.12.14 with 12 cold pairs of 120 blocks. All 1,440 output pairs matched. The geometric mean was 12.7448x with a lower 95% paired t endpoint of 12.5542x. Rewriting the same file between calls also matched for a non-ASCII prefix, nested calls, adjacent keyword literals, dynamic arguments, syntax errors and valid input after an error.

Accept combined parse, walk and token reuse only for unchanged text within one scan. Preserve walk order, fallback behavior and A1 corrections. Avoid global monkeypatches in production. Token-only reuse has no qualifying result. This measures source_map alone. Peak memory and whole CLI gains remain unverified.
