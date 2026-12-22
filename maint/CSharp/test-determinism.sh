#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/env.sh"
csharp_generate --output-file test-out/again.cs > /dev/null
cmp test-out/generated/Vectors.g.cs test-out/again.cs
