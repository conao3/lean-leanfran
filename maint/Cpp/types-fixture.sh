#!/usr/bin/env bash
# Creates langs/Cpp/test-out/types-fixture for test-types.sh and test-depth-types.sh. Run it after `make build`.
set -euo pipefail
# shellcheck source=maint/Cpp/lib.sh
source "$(dirname "$0")/lib.sh"
cd "$cpp_backend"
# shellcheck source=langs/Cpp/tests/types/fixture.sh
source tests/types/fixture.sh
generate_types
echo "types-fixture: $(find "$types_fixture/generated" -name '*.cpp' | wc -l) generated sources"
