# Sourced by the scripts of this directory: the paths of the build of the current shell.
cd "$(dirname "${BASH_SOURCE[0]}")/../../langs/Elixir"
# The BEAM reads the names of files with the encoding of the locale.
export LC_ALL="${LC_ALL:-C.UTF-8}"
ebin="${MIX_BUILD_ROOT:-_build}/dev/lib/leanfran/ebin"
# Each build of Elixir has its own outputs, so that two shells do not share the compiled code.
out="test-out/$(basename "${MIX_BUILD_ROOT:-default}")"
mkdir -p "$out"

# The definitions of LeanElixirTest.Vectors that have no public function and that test/native calls.
hidden=(--hidden-roots)
for name in accumulate applyNat applyStep applyTwice atByte binary cells effect manyArgs sameCell signedWord unary unsignedWord; do
    hidden+=("Vectors.$name")
done
