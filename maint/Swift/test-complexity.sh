#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../../langs/Swift"
test-out/runner complexity
