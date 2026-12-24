# Sourced in langs/Cpp after maint/Cpp/lib.sh.

# The Lean project of tests/types in <types_fixture>/lean and its C++ in <types_fixture>/generated. The scripts share
# the directory and only read it.
types_fixture=test-out/types-fixture

# generate_types: creates the fixture, unless it has the output of the same compiler and sources
generate_types() {
  local inputs
  inputs=$(sha256sum ../../.lake/build/bin/leanfran ../../lean-toolchain tests/types/{*.lean,lakefile.toml,fixture.sh}
    realpath "$(command -v lean)")
  mkdir -p test-out
  with_lock "$types_fixture.lock" generate_types_once "$inputs"
}

generate_types_once() {
  local inputs=$1 out=$types_fixture leanfran search_path
  if [[ $(cat "$out/inputs" 2>/dev/null) == "$inputs" ]]; then return; fi
  leanfran=$(realpath ../../.lake/build/bin/leanfran)
  rm -rf "$out"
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
  # The last file marks a complete fixture.
  printf '%s\n' "$inputs" > "$out/inputs"
}

types_warnings=(-Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Iinclude)

# runtime_types <compiler> <option>...: sets <runtime> and <json> to the objects that build_types links
runtime_types() { runtime_objects "$@" "${types_warnings[@]}"; }

# build_types <directory> <name> <source> <compiler> <option>...
build_types() {
  local out=$1 name=$2 source=$3 dir="$1/$2.objects" runtime json
  shift 3
  rm -rf "$dir"
  mkdir -p "$dir"
  # Nix adds _FORTIFY_SOURCE, which needs optimization.
  if [[ " $* " == *' -O0 '* ]]; then local -x NIX_HARDENING_ENABLE=''; fi
  runtime_types "$@"
  printf '%s\n' "$source" "$types_fixture"/generated/*.cpp |
    xargs -P "$compile_jobs" -I{} sh -c 'source=$1; dir=$2; shift 2; exec "$@" -c "$source" -o "$dir/$(basename "$source" .cpp).o"' \
      sh {} "$dir" "$@" "${types_warnings[@]}" -I"$types_fixture/generated" -Itests/types
  "$@" "$dir"/*.o "${runtime[@]}" "$json" -o "$out/$name"
}

# The leak checker needs ptrace, which some containers refuse.
probe_leaks() {
  echo 'int main() { return 0; }' | clang++ -x c++ -fsanitize=address - -o "$out/leak-probe"
  if ! "$out/leak-probe" 2> /dev/null; then
    echo "LeakSanitizer cannot run here; leaks are not checked"
    export ASAN_OPTIONS=detect_leaks=0
  fi
}
