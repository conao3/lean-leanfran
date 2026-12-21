#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../../langs/Ruby"
mkdir -p test-out
lake build LeanRubyTest.Boundaries
lake env ../../.lake/build/bin/leanfran --lang ruby module generate \
    --module-name LeanRubyTest.Boundaries --ruby-module Boundary --output-dir test-out >test-out/boundaries.json
grep -Eq '"name":"LeanRubyTest.Boundaries.unsupportedIO","reason":"[^"]*IO' test-out/boundaries.json
ruby --disable-gems -Ilib test/boundaries.rb >test-out/schemas
python3 ../../maint/Ruby/test-schema.py <test-out/schemas
