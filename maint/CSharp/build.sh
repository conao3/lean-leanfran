#!/usr/bin/env bash
# Build a project for the framework of the active SDK: build.sh <project directory under langs/CSharp>
set -euo pipefail
source "$(dirname "$0")/env.sh"
csharp_build "$1"
