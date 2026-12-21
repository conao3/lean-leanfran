#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../../langs/Swift"
lake build LeanSwiftTest.Boundaries
lake env ../../.lake/build/bin/leanfran --lang swift module generate \
    --module-name LeanSwiftTest.Boundaries --output-dir test-out >test-out/api.json
swiftc -swift-version 6 -warnings-as-errors -I test-out -L test-out -lLeanfran \
    test-out/Boundaries.swift Tests/BoundaryTests.swift -o test-out/boundaries
LEANFRAN_SWIFT_TEST=works test-out/boundaries >test-out/values
python3 ../../maint/Swift/test-schema.py test-out/values
