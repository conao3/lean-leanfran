#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/test-common.sh"

build_sample() {
    local sample=$1 module=$2 root=$3 package=$4 facade=$5 main=$6
    local olean="$out/$module.olean" generated="$out/$sample"
    (cd "samples/$sample" && lean -o "$olean" "$module.lean")
    "$compiler" --lang java module generate --module-name "$module" --roots "$root" \
        --search-path "$out" --output-dir "$generated" --java-package "$package" \
        --facade "$facade" > "$generated.json"
    compile_java "$generated" "samples/$sample/$main.java"
}

build_sample pricing Pricing Pricing.total sample.pricing PricingApi PricingMain
run_java PricingMain 125 10 | diff -u <(printf '113\n') -
status=0
run_java PricingMain 1 101 > "$out/pricing-invalid.out" 2> "$out/pricing-invalid.err" || status=$?
if [[ "$status" == 0 ]] || [[ -s "$out/pricing-invalid.out" ]] ||
    ! grep -Fq 'io.github.conao3.leanfran.ValidationException' "$out/pricing-invalid.err"; then
    cat "$out/pricing-invalid.out" "$out/pricing-invalid.err" >&2
    echo 'pricing sample did not reject discount 101' >&2
    exit 1
fi
run_java PricingMain 1 1 | diff -u <(printf '1\n') -
echo 'pricing: accepted valid discounts and rejected 101 percent'

build_sample sum-to SumTo SumTo.sumTo sample.sumto Arithmetic SumToMain
run_java SumToMain 1000000 | diff -u <(printf '500000500000\n') -
echo 'sum-to: summed 1 through 1000000'

compile_java samples/embed-range/src/app/facts samples/embed-range/src/app/{Facts,Main}.java
run_java app.Main | diff -u <(printf '0: false\n1: true\n100: true\n101: false\n') -
echo 'embed-range: checked both endpoints and their neighbors'

compile_java samples/verified-clamp/src
run_java app.Main | diff -u <(printf '0\n0\n0\n2\n198\n200\n200\n200\n') -
echo 'verified-clamp: checked the replacement at both bounds and integer extrema'
