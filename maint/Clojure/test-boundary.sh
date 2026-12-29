#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../../langs/Clojure"
compiler=${LEANFRAN_CLI:-$(realpath ../../.lake/build/bin/leanfran)}
project=test-out/boundary
mkdir -p "$project"
cp ../../tests/generate/Contract.lean "$project"
(
    cd "$project"
    cat > lakefile.toml <<'LAKE'
name = "boundary"

[[lean_lib]]
name = "Contract"

[[lean_lib]]
name = "Api"
LAKE
    cat > Api.lean <<'LEAN'
import Contract
def Api.limit (_ : Unit) : Nat := 9223372036854775807
def Api.wide (_ : Unit) : Nat := 9223372036854775808
def Api.readRow (x : Contract.Row) : Nat := x.count
LEAN
    cat > leanfran.toml <<'TOML'
[[generate]]
lang = "clojure"
lake-dir = "."
output-dir = "src"
path = "provider"
modules = ["Contract"]

[[generate]]
lang = "clojure"
lake-dir = "."
output-dir = "src"
path = "consumer"
bind = { "Contract" = "provider.contract" }
modules = ["Api"]
TOML
    "$compiler" generate
    grep -Fq '[provider.contract]' src/consumer/api.clj
    grep -Fq '9223372036854775807' src/consumer/api.clj
    if grep -Fq 'nat-lit "9223372036854775807"' src/consumer/api.clj; then exit 1; fi
    if grep -Fq 'register-type!' src/consumer/api.clj; then exit 1; fi
    for root in higher nested aliasResult patchValue optionalUnit; do
        status=0
        "$compiler" --lang clojure module generate --module-name Contract --clojure-namespace rejected \
            --search-path .lake/build/lib/lean --roots "Contract.$root" --output-file rejected.clj || status=$?
        test "$status" = 254
    done
)
clojure -Sdeps '{:paths ["src" "test-out/boundary/src"]}' -M -e '
(let [warnings (java.io.StringWriter.)]
  (binding [*warn-on-reflection* true *err* warnings]
    (require (quote leanfran.runtime)))
  (assert (empty? (str warnings)) (str warnings)))
(require (quote consumer.api))
(assert (= Long/MAX_VALUE (consumer.api/limit nil)))
(assert (= 9223372036854775808N (consumer.api/wide nil)))
(assert (= -1 (leanfran.runtime/u64-lit "18446744073709551615")))
(assert (= 7 (consumer.api/direct--read-row (consumer.api/construct--read-row--0 "label" true 7 -1))))'
