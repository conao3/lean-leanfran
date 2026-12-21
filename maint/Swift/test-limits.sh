#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../../langs/Swift"
cli=../../.lake/build/bin/leanfran
for keyword in class struct enum func let var init self Self Type Protocol in where default repeat RT LeanVal; do
    status=0
    "$cli" --lang swift module generate --module-name Demo --as "$keyword" 2>test-out/keyword.err || status=$?
    [[ $status == 252 ]]
    grep -Fq "invalid Swift namespace: $keyword" test-out/keyword.err
done
lake env "$cli" --lang swift module generate --module-name LeanSwiftTest.Boundaries \
    --swift-module Example --namespace LeanSwiftTest.Boundaries --as Selected \
    --roots LeanSwiftTest.Boundaries.base --hidden-roots LeanSwiftTest.Boundaries.bump \
    --output-dir test-out >test-out/selected.json
grep -Fq 'public static func base(' test-out/Selected.swift
if grep -Fq 'public static func bump(' test-out/Selected.swift; then exit 1; fi
grep -Fq '"lean":"LeanSwiftTest.Boundaries.bump"' test-out/selected.json
