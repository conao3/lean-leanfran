#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../../langs/Swift"
lake env ../../.lake/build/bin/leanfran --lang swift module generate \
    --module-name LeanSwiftTest.Vectors --hidden-roots Vectors.effect Vectors.atByte Vectors.applyStep --output-file test-out/again.swift >/dev/null
cmp test-out/Vectors.swift test-out/again.swift
