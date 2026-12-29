#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../../langs/Clojure"
ulimit -s 65536
compiler=${LEANFRAN_CLI:-$(realpath ../../.lake/build/bin/leanfran)}
cli=("$compiler" --lang clojure)
stdbuf -oL lake build -v oracle LeanCljTest
out=test-out/portable-modules
mkdir -p "$out/leanfran_test"
(cd ../../tests/generate && lean -o "../../langs/Clojure/$out/Contract.olean" Contract.lean)

generate() {
    local module=$1 name=$2
    shift 2
    "${cli[@]}" module generate --target cljc --module-name "$module" --clojure-namespace "leanfran-test.$name" \
        --roots "$@" --search-path "$out" .lake/build/lib/lean ../../.lake/build/lib/lean \
        --output-file "$out/leanfran_test/$name.cljc" --output text
}
(cd cljs-test && lean -o "../$out/Portable.olean" Portable.lean)
generate Portable portable Portable.{callHost,wideNat,wideInt,wideWord,signedWord,wideSize,signedSize}
generate LeanCljTest.Vectors vectors LeanCljTest.Vectors.report
generate Contract contract Contract.{record,variant,containers,widths,finite,refined,checked,binary,basic}
.lake/build/bin/oracle >"$out/oracle.txt"
clojure -M:cljs -e "(require 'leanfran-test.vectors 'leanfran-test.portable) (assert (= 43 (leanfran-test.portable/call-host 21))) (println (leanfran-test.vectors/report nil)) (shutdown-agents)" >"$out/jvm.txt"
diff -u "$out/oracle.txt" "$out/jvm.txt"
for optimization in none advanced; do
    clojure -J-XX:TieredStopAtLevel=4 -J-Xmx3g -M:cljs -m cljs.main -O "$optimization" -t nodejs \
        -d "$out/$optimization" -o "$out/$optimization.js" -c leanfran-test.runner
    node "$out/$optimization.js" >"$out/$optimization.txt"
    diff -u "$out/jvm.txt" "$out/$optimization.txt"
done
# The exception text survives minification whenever the unused lean_sorry is reachable.
grep -q "executed 'sorry'" "$out/none/leanfran/runtime.js"
if grep -qE "executed 'sorry'|lean_nat_add|lean_sorry" "$out/advanced.js"; then
    echo "Closure retained unused runtime code or the extern name table" >&2
    exit 1
fi

make -C samples/portable test
bad=$(mktemp -d)
trap 'rm -rf "$bad"' EXIT
mkdir -p "$bad/src"
printf '{:paths ["src"] :deps {io.github.conao3/leanfran {:local/root "%s"}}}\n' "$PWD" >"$bad/deps.edn"
cp samples/portable/leanfran.toml "$bad"
for body in '(typed/defn f [n Nat] Nat #?(:clj n :cljs 0))' \
            '(defn f [n] #?(:clj n :cljs 0)) (typed/verify f {:sig [[Nat] Nat]})'; do
    printf '%s\n%s\n' '(ns bad (:require [leanfran.typed :as typed]))' "$body" >"$bad/src/bad.cljc"
    status=0
    "${cli[@]}" sync --dir "$bad" 2>"$bad/errors" || status=$?
    cat "$bad/errors"
    test "$status" = 254
    grep -Eq 'src/bad.cljc:2:[0-9]+: error: reader conditionals' "$bad/errors"
done
