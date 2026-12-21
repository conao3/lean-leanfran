#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../../langs/Ruby"
lake env ../../.lake/build/bin/leanfran --lang ruby module generate \
    --ruby-module Vectors --namespace Vectors --hidden-roots Vectors.effect --module-name LeanRubyTest.Vectors --output-file test-out/again.rb > /dev/null
cmp test-out/vectors.rb test-out/again.rb
ruby -c test-out/vectors.rb
