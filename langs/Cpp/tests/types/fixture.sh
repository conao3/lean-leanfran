# Sourced by test-types.sh and test-depth-types.sh in langs/Cpp.

# generate_types <directory>: the C++ of tests/types in <directory>/generated.
generate_types() {
  local out=$1 leanfran search_path
  leanfran=$(realpath ../../.lake/build/bin/leanfran)
  rm -rf "$out/lean" "$out/generated"
  mkdir -p "$out/lean"
  cp tests/types/{*.lean,lakefile.toml} ../../lean-toolchain "$out/lean/"
  (
    cd "$out/lean"
    lake build Types Corners Bill Entries > lake.log 2>&1 || { cat lake.log >&2; exit 1; }
    IFS=: read -ra search_path <<< "$(lake env printenv LEAN_PATH)"
    # Namespaces with the names `std` and `leanfran` require absolute names in the generated code.
    "$leanfran" --lang cpp module generate --module-name Shapes --search-path "${search_path[@]}" \
      --output-dir ../generated --cpp-namespace app::std::shapes > shapes.json
    "$leanfran" --lang cpp module generate --module-name Types --search-path "${search_path[@]}" \
      --output-dir ../generated --cpp-namespace app::leanfran::types \
      --type-module 'Shapes=shapes.hpp#app::std::shapes' > types.json
    "$leanfran" --lang cpp module generate --module-name Corners --search-path "${search_path[@]}" \
      --output-dir ../generated --cpp-namespace corners > corners.json
    # Two headers with one namespace, for a module of the same namespace and one of another.
    local module bindings=(--type-module 'Money=money.hpp#common' 'Time=time.hpp#common')
    for module in Money Time; do
      "$leanfran" --lang cpp module generate --module-name "$module" --search-path "${search_path[@]}" \
        --output-dir ../generated --cpp-namespace common > "$module.json"
    done
    "$leanfran" --lang cpp module generate --module-name Bill --search-path "${search_path[@]}" \
      --output-dir ../generated --cpp-namespace common "${bindings[@]}" > bill.json
    "$leanfran" --lang cpp module generate --module-name Entries --search-path "${search_path[@]}" \
      --output-dir ../generated --cpp-namespace billing "${bindings[@]}" > entries.json
    if ! grep -Fq '"skipped":[]' types.json; then cat types.json >&2; exit 1; fi
  )
}

# build_types <directory> <name> <source> <compiler> <option>...
build_types() {
  local out=$1 name=$2 source=$3 dir="$1/$2.objects"
  shift 3
  rm -rf "$dir"
  mkdir -p "$dir"
  # Nix adds _FORTIFY_SOURCE, which needs optimization.
  if [[ " $* " == *' -O0 '* ]]; then local -x NIX_HARDENING_ENABLE=''; fi
  printf '%s\n' "$source" "$out"/generated/*.cpp src/rt_{version,core,object,string,array,float,io,extern,bignum,json}.cpp |
    xargs -P 2 -I{} sh -c 'source=$1; dir=$2; shift 2; exec "$@" -c "$source" -o "$dir/$(basename "$source" .cpp).o"' \
      sh {} "$dir" "$@" -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -Wsign-conversion \
      -Iinclude -I"$out/generated" -Itests/types
  "$@" "$dir"/*.o -o "$out/$name"
}

# The leak checker needs ptrace, which some containers refuse.
probe_leaks() {
  echo 'int main() { return 0; }' | clang++ -x c++ -fsanitize=address - -o "$out/leak-probe"
  if ! "$out/leak-probe" 2> /dev/null; then
    echo "LeakSanitizer cannot run here; leaks are not checked"
    export ASAN_OPTIONS=detect_leaks=0
  fi
}
