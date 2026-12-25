#!/usr/bin/env bash
# Compiles src/rt_*.cpp once for a compiler and its flags, and prints the path of the archive:
# rt-archive.sh <compiler> <flag>...
# test-out/rt-cache/<key>/ holds libleanfran_rt.a and its objects. The key is the hash of the compiler, the flags, the
# variables that change the compiler of Nix, the sources, and the files of include/ and of the directories of -I.
# Relative paths of the flags start at langs/Cpp. Calls at the same time compile a key once.
set -euo pipefail

# shellcheck source=maint/Cpp/lib.sh
source "$(dirname "$0")/lib.sh" >&2
cd "$cpp_backend"
compiler=${1:?usage: rt-archive.sh <compiler> <flag>...}
shift
flags=("$@")
sources=(src/rt_*.cpp)
cache=$cpp_backend/test-out/rt-cache
mkdir -p "$cache"

# The directories and files of the include options.
includes=(include)
for ((i = 0; i < ${#flags[@]}; i++)); do
    case ${flags[i]} in
        -I | -isystem | -iquote | -idirafter | -include) includes+=("${flags[i + 1]:?a flag without a path}") ;;
        -I*) includes+=("${flags[i]#-I}") ;;
        -isystem*) includes+=("${flags[i]#-isystem}") ;;
    esac
done
for path in "${includes[@]}"; do
    [[ -e $path ]] || { echo "rt-archive.sh: no such file or directory: $path" >&2; exit 1; }
done

inputs() {
    local name
    realpath "$(command -v "$compiler")"
    "$compiler" --version
    printf 'flag %q\n' "${flags[@]}"
    for name in NIX_HARDENING_ENABLE NIX_CFLAGS_COMPILE CPATH CPLUS_INCLUDE_PATH; do
        if [[ -v $name ]]; then printf '%s=%q\n' "$name" "${!name}"; else printf '%s is not set\n' "$name"; fi
    done
    sha256sum "$cpp_maint/rt-archive.sh" "${sources[@]}"
    find -L "${includes[@]}" -type f -print0 | LC_ALL=C sort -zu | xargs -0 sha256sum
}
list=$(inputs)
key=$(printf '%s\n' "$list" | sha256sum | cut -d ' ' -f 1)
entry=$cache/$key

compile() (
    if [[ -d $entry ]]; then exit; fi
    new=$(mktemp -d "$cache/$key.new.XXXXXXXX")
    trap 'rm -rf "$new"' EXIT
    trap 'exit 1' HUP INT TERM
    printf '%s\n' "$list" >"$new/inputs"
    printf '%s\0' "${sources[@]}" | xargs -0 -P "$compile_jobs" -I{} sh -c \
        'source=$1; dir=$2; shift 2; exec "$@" -c "$source" -o "$dir/$(basename "$source" .cpp).o"' \
        sh {} "$new" "$compiler" "${flags[@]}"
    ar rcs "$new/libleanfran_rt.a" "$new"/rt_*.o
    # The rename shows a complete entry only.
    mv "$new" "$entry"
    # The entries that no call used for a day.
    find "$cache" -mindepth 1 -maxdepth 1 -mtime +1 -exec rm -rf {} +
)
if [[ ! -d $entry ]]; then with_lock "$cache/$key.lock" compile >&2; fi
touch "$entry"
printf '%s\n' "$entry/libleanfran_rt.a"
