#!/usr/bin/env bash
set -euo pipefail

if [[ $# != 1 || ! ${1-} =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
    echo 'usage: maint/Cpp/bump-version.sh X.Y.Z' >&2
    exit 2
fi

cd "$(dirname "$0")/../../langs/Cpp"
cmake_pattern='^project\(leanfran_cpp VERSION [0-9]+\.[0-9]+\.[0-9]+ LANGUAGES CXX\)$'
header_pattern='^#define LEANFRAN_CPP_VERSION "[0-9]+\.[0-9]+\.[0-9]+"$'
doc_pattern='^[[:space:]]*GIT_TAG v[0-9]+\.[0-9]+\.[0-9]+$'
if ! grep -Eq "$cmake_pattern" CMakeLists.txt || ! grep -Eq "$header_pattern" include/leanfran/version.hpp ||
    ! grep -Eq "$doc_pattern" README.md || ! grep -Eq "$doc_pattern" ../../docs/cpp-guide.md; then
    echo 'bump-version.sh: release version declaration missing from CMakeLists.txt, version.hpp, README.md or docs/cpp-guide.md' >&2
    exit 1
fi
sed -E -i.bak "s/$cmake_pattern/project(leanfran_cpp VERSION $1 LANGUAGES CXX)/" CMakeLists.txt
sed -E -i.bak "s/$header_pattern/#define LEANFRAN_CPP_VERSION \"$1\"/" include/leanfran/version.hpp
sed -E -i.bak "s/$doc_pattern/  GIT_TAG v$1/" README.md ../../docs/cpp-guide.md
rm -- CMakeLists.txt.bak include/leanfran/version.hpp.bak README.md.bak ../../docs/cpp-guide.md.bak
