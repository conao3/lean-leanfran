#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../../langs/Ruby"
ruby --disable-gems -Ilib test/complexity.rb
