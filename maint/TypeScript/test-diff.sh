#!/usr/bin/env bash
# Diff-test: generate the LeanTsTest modules with leanfran --lang typescript and compare the
# generated TypeScript (run by node) against the same Lean code compiled by the
# native C backend (the oracle-* executables): function values, stdout, stderr
# and exit codes. The oracle is the real production backend with compiled TCO,
# bignum and libm semantics, not the `lean --run` interpreter.
set -euo pipefail
cd "$(dirname "$0")/../../langs/TypeScript"
ulimit -s 65536
export LEAN_BACKTRACE=0
lake --dir ../.. build leanfran
lake build LeanTsTest oracle-vectors oracle-io oracle-stdin oracle-err oracle-panic oracle-init oracle-stress oracle-stress2 oracle-stress3 oracle-stress4 oracle-verify oracle-join-points
mkdir -p test-out
ORACLE=.lake/build/bin
generate() {
  local out=$1
  shift
  ../../.lake/build/bin/leanfran --lang typescript module generate \
    --search-path .lake/build/lib/lean ../../.lake/build/lib/lean --runtime-path ../src/runtime/index.ts \
    --output-file "test-out/$out" --output text --internal-only "$@"
}
generate vectors.ts --module-name LeanTsTest.Vectors
generate higher-order.ts --module-name LeanTsTest.HigherOrder
generate fuzz.ts --module-name LeanTsTest.Fuzz
generate io.ts --module-name LeanTsTest.Io --main LeanTsTest.Io.main
generate stdin.ts --module-name LeanTsTest.Io --main LeanTsTest.Io.stdinEcho
generate err.ts --module-name LeanTsTest.Io --main LeanTsTest.Io.errMain
generate panic.ts --module-name LeanTsTest.Io --main LeanTsTest.Io.panicMain
generate init.ts --module-name LeanTsTest.Init --main LeanTsTest.Init.main
generate stress.ts --module-name LeanTsTest.Stress --main LeanTsTest.Stress.stressMain
generate stress2.ts --module-name LeanTsTest.Stress2 --main LeanTsTest.Stress2.stress2Main
generate stress3.ts --module-name LeanTsTest.Stress3 --main LeanTsTest.Stress3.stress3Main
generate stress4.ts --module-name LeanTsTest.Stress4 --main LeanTsTest.Stress4.stress4Main
generate verify.ts --module-name LeanTsTest.Verify --main LeanTsTest.Verify.verifyMain
# Join points that several branches jump to are emitted once: twice as many of them give at
# most about twice the lines. Copies of their bodies would multiply the lines by 3^4.
# Checked before the other join point functions are generated, which would take very long then.
generate join-sizes.ts --module-name LeanTsTest.JoinPoints --roots LeanTsTest.JoinPoints.chain4 LeanTsTest.JoinPoints.chain8
function_lines() {
  awk -v start="export function l_LeanTsTest_JoinPoints_$1(" \
    'index($0, start) == 1 { p = 1 } p { n++ } /^}/ { p = 0 } END { print n + 0 }' test-out/join-sizes.ts
}
chain4=$(function_lines chain4)
chain8=$(function_lines chain8)
if [ "$chain4" = 0 ] || [ "$chain8" -gt $((chain4 * 5 / 2)) ]; then
  echo "join points: chain8 has $chain8 lines, chain4 has $chain4"
  exit 1
fi
echo "join points: chain4 $chain4 lines, chain8 $chain8 lines"
generate join-points.ts --module-name LeanTsTest.JoinPoints --main LeanTsTest.JoinPoints.main

# compare <name> <oracle> <node args...>: stdout, stderr and the exit code must match.
compare() {
  local name=$1 oracle=$2
  shift 2
  local in=/dev/null
  [ -f "test-out/$name.in" ] && in="test-out/$name.in"
  local lean_ec=0 node_ec=0
  "$ORACLE/$oracle" < "$in" > "test-out/$name.oracle.out" 2> "test-out/$name.oracle.err" || lean_ec=$?
  node "$@" < "$in" > "test-out/$name.node.out" 2> "test-out/$name.node.err" || node_ec=$?
  diff -u "test-out/$name.oracle.out" "test-out/$name.node.out"
  diff -u "test-out/$name.oracle.err" "test-out/$name.node.err"
  if [ "$lean_ec" != "$node_ec" ]; then
    echo "$name: exit code $lean_ec (oracle) != $node_ec (node)"
    exit 1
  fi
  echo "$name: $(wc -l < "test-out/$name.oracle.out") lines, exit $lean_ec match"
}

# Function-level values: the oracle prints every function result, the harness
# calls the generated functions with the same inputs.
compare vectors oracle-vectors test/difftest/vectors.mjs
# Programs: IO, stdin echo, an uncaught error (exit 1), panics (continue, exit
# 0), the @[init] chain, realistic programs (parser, containers, monads,
# ByteArray/UTF-8, HashMap order, FloatArray, dbgTrace) and a verifier-authored one.
compare io oracle-io test-out/io.ts
printf 'alpha\nbeta\ngamma\n' > test-out/stdin.in
compare stdin oracle-stdin test-out/stdin.ts
compare err oracle-err test-out/err.ts
compare panic oracle-panic test-out/panic.ts
compare init oracle-init test-out/init.ts
compare stress oracle-stress test-out/stress.ts
compare stress2 oracle-stress2 test-out/stress2.ts
compare stress3 oracle-stress3 test-out/stress3.ts
compare stress4 oracle-stress4 test-out/stress4.ts
compare verify oracle-verify test-out/verify.ts
compare join-points oracle-join-points test-out/join-points.ts

# The kinds of functions with a dispatch loop: plain, scalars, self-tail calls, tail calls of
# functions and closures, and a constant.
for f in 'update(' 'scalars(' 'loop__tc(' 'ping__tc(' 'cps__tc(' 'constant:'; do
  if ! awk -v name="l_LeanTsTest_JoinPoints_$f" \
    '/^[a-z]/ { p = index($0, "function " name) == 1 || index($0, "const " name) == 1 } p && /let __blk/ { ok = 1 } END { exit !ok }' \
    test-out/join-points.ts; then
    echo "join points: no dispatch loop in $f"
    exit 1
  fi
done

# Deep mutual/cross-function TCO: node-side no-stack-overflow check at large N
# (the native backend overflows on closure-boundary tail calls at these N).
node test/difftest/tco.mjs
# 32-bit USize profile: WORD_BITS=32 in a copy of the runtime, checked against
# hand-computed literals (a 64-bit host cannot produce a 32-bit native reference).
node test/difftest/usize32.mjs

# Extern link check: an extern the runtime does not provide is a hard error
# (exit 254 naming the symbol), not a dangling call; a mapped root generates.
link_ec=0
../../.lake/build/bin/leanfran --lang typescript module generate --module-name Init --roots IO.getRandomBytes --internal-only > /dev/null 2> test-out/link.err || link_ec=$?
if [ "$link_ec" != 254 ] || ! grep -q lean_io_get_random_bytes test-out/link.err; then
  echo "extern link check: expected exit 254 naming lean_io_get_random_bytes, got $link_ec"
  cat test-out/link.err
  exit 1
fi
../../.lake/build/bin/leanfran --lang typescript module generate --module-name Init --roots String.splitOn --internal-only > /dev/null 2>&1
echo "extern link check: unmapped extern rejected, mapped root generated"

echo "DIFF-TEST PASS"
