#!/usr/bin/env sh
# Install prebuilt leanfran and cargo-leanfran binaries from GitHub Releases.
# Usage:
#   curl -fsSL https://github.com/conao3/lean-leanfran/releases/latest/download/install.sh | sh
#   sh maint/install.sh [--version <version>] [--prefix ~/.local] [--no-elan-check]
set -eu

LEAN_TOOLCHAIN="leanprover/lean4:v4.35.0"
TMP_DIR=""

usage() {
  cat <<'EOF'
usage: install.sh [options]

Install prebuilt leanfran and cargo-leanfran binaries from GitHub Releases.

options:
  --version <ver>   Release tag to install (vX.Y.Z or X.Y.Z; default: latest)
  --prefix <dir>    Install prefix (default: $HOME/.local; binaries go in <prefix>/bin)
  --no-elan-check   Skip the Lean 4 toolchain check after installation
  --help, -h        Print this help
EOF
}

die() {
  printf 'leanfran install: %s\n' "$1" >&2
  exit 1
}

cleanup() {
  if [ -n "${TMP_DIR:-}" ] && [ -d "$TMP_DIR" ]; then
    rm -rf "$TMP_DIR"
  fi
}

need_cmd() {
  command -v "$1" >/dev/null 2>&1 || die "missing required command: $1"
}

detect_target() {
  os=$(uname -s)
  arch=$(uname -m)
  case "$os" in
    Linux) os_part="unknown-linux-gnu" ;;
    Darwin) os_part="apple-darwin" ;;
    *) die "unsupported operating system: $os (build from source with 'lake build leanfran')" ;;
  esac
  case "$arch" in
    x86_64|amd64) arch_part="x86_64" ;;
    aarch64|arm64) arch_part="aarch64" ;;
    *) die "unsupported CPU architecture: $arch (build from source with 'lake build leanfran')" ;;
  esac
  printf '%s-%s\n' "$arch_part" "$os_part"
}

validate_tag() {
  printf '%s\n' "$1" | grep -Eq '^v[0-9]+\.[0-9]+\.[0-9]+$' \
    || die "invalid release tag '$1' (expected vMAJOR.MINOR.PATCH)"
}

resolve_version() {
  version_arg="$1"
  base_url="$2"
  repo="$3"
  if [ -n "$version_arg" ]; then
    case "$version_arg" in
      v*) tag="$version_arg" ;;
      *) tag="v$version_arg" ;;
    esac
    validate_tag "$tag"
    printf '%s\n' "$tag"
    return
  fi
  if [ -n "$base_url" ]; then
    die "--version is required when LEANFRAN_RELEASE_BASE_URL is set"
  fi
  final_url=$(curl --proto '=https' --tlsv1.2 -fsSLI -o /dev/null -w '%{url_effective}' "https://github.com/${repo}/releases/latest") \
    || die "failed to resolve latest release tag for ${repo}"
  tag=$(printf '%s\n' "$final_url" | sed -n 's#.*/tag/\([^/?#]*\)$#\1#p')
  [ -n "$tag" ] || die "could not parse release tag from ${final_url}"
  validate_tag "$tag"
  printf '%s\n' "$tag"
}

sha256_file() {
  if command -v sha256sum >/dev/null 2>&1; then
    sha256sum "$1" | awk '{print $1}'
  elif command -v shasum >/dev/null 2>&1; then
    shasum -a 256 "$1" | awk '{print $1}'
  else
    die "neither sha256sum nor shasum is installed"
  fi
}

check_archive() {
  archive_path="$1"
  tar -tzf "$archive_path" > "${TMP_DIR}/tar-names.txt" || die "failed to list archive ${archive_path}"
  while IFS= read -r entry; do
    case "$entry" in
      "") ;;
      /*|*../*|../*|*/..|..)
        die "refusing unsafe path in archive: ${entry}"
        ;;
    esac
  done < "${TMP_DIR}/tar-names.txt"

  tar -tvzf "$archive_path" > "${TMP_DIR}/tar-verbose.txt" || die "failed to inspect archive ${archive_path}"
  while IFS= read -r line; do
    case "$line" in
      ""|-*|d*) ;;
      l*|h*) die "refusing link entry in archive: ${line}" ;;
      *) die "refusing non-regular entry in archive: ${line}" ;;
    esac
  done < "${TMP_DIR}/tar-verbose.txt"
}

install_file() {
  src="$1"
  dst="$2"
  mode="$3"
  dst_dir=$(dirname "$dst")
  mkdir -p "$dst_dir"
  tmp_dst=$(mktemp "${dst_dir}/.leanfran-install.XXXXXX")
  cp "$src" "$tmp_dst"
  chmod "$mode" "$tmp_dst"
  mv -f "$tmp_dst" "$dst"
}

main() {
  repo="${LEANFRAN_REPO:-conao3/lean-leanfran}"
  base_url="${LEANFRAN_RELEASE_BASE_URL:-}"
  prefix="${LEANFRAN_INSTALL_DIR:-$HOME/.local}"
  version="${LEANFRAN_INSTALL_VERSION:-}"
  check_elan=1

  while [ $# -gt 0 ]; do
    case "$1" in
      --version)
        [ $# -ge 2 ] || die "missing value for --version"
        version="$2"
        shift 2
        ;;
      --prefix)
        [ $# -ge 2 ] || die "missing value for --prefix"
        prefix="$2"
        shift 2
        ;;
      --no-elan-check)
        check_elan=0
        shift
        ;;
      --help|-h)
        usage
        exit 0
        ;;
      *)
        die "unknown option: $1 (see --help)"
        ;;
    esac
  done

  need_cmd curl
  need_cmd tar
  need_cmd uname

  target=$(detect_target)
  tag=$(resolve_version "$version" "$base_url" "$repo")
  archive="leanfran-${tag}-${target}.tar.gz"

  if [ -n "$base_url" ]; then
    download_root="${base_url%/}"
  else
    download_root="https://github.com/${repo}/releases/download/${tag}"
  fi

  TMP_DIR=$(mktemp -d "${TMPDIR:-/tmp}/leanfran-install.XXXXXX")
  trap 'cleanup' EXIT
  trap 'cleanup; trap - EXIT; exit 130' INT
  trap 'cleanup; trap - EXIT; exit 143' TERM
  trap 'cleanup; trap - EXIT; exit 129' HUP

  printf 'Downloading %s (%s)...\n' "$archive" "$tag" >&2
  curl --proto '=https' --tlsv1.2 -fsSL "${download_root}/SHA256SUMS.txt" -o "${TMP_DIR}/SHA256SUMS.txt" \
    || die "failed to download ${download_root}/SHA256SUMS.txt"
  expected=$(awk -v file="$archive" '$2 == file || $2 == "*" file { print $1; exit }' "${TMP_DIR}/SHA256SUMS.txt")
  [ -n "$expected" ] ||
    die "release ${tag} has no prebuilt binary for ${target} (build from source with 'lake build leanfran', or install with Nix)"
  curl --proto '=https' --tlsv1.2 -fsSL "${download_root}/${archive}" -o "${TMP_DIR}/${archive}" \
    || die "failed to download ${download_root}/${archive}"
  actual=$(sha256_file "${TMP_DIR}/${archive}")
  if [ "$actual" != "$expected" ]; then
    die "checksum mismatch for ${archive}: expected ${expected}, got ${actual}"
  fi

  check_archive "${TMP_DIR}/${archive}"
  tar -xzf "${TMP_DIR}/${archive}" -C "${TMP_DIR}"
  src_dir="${TMP_DIR}/leanfran-${tag}-${target}"
  [ -d "$src_dir/bin" ] || die "unexpected archive layout: missing ${src_dir}/bin"
  [ -f "$src_dir/bin/leanfran" ] || die "unexpected archive layout: missing ${src_dir}/bin/leanfran"
  [ -f "$src_dir/bin/leanfran-bin" ] || die "unexpected archive layout: missing ${src_dir}/bin/leanfran-bin"

  install_file "${src_dir}/bin/leanfran-bin" "${prefix}/bin/leanfran-bin" 0755
  if [ -f "${src_dir}/bin/cargo-leanfran" ]; then
    install_file "${src_dir}/bin/cargo-leanfran" "${prefix}/bin/cargo-leanfran" 0755
  fi
  if [ -f "${src_dir}/share/leanfran-go/LeanGoLib/Go.lean" ]; then
    install_file "${src_dir}/share/leanfran-go/LeanGoLib/Go.lean" "${prefix}/share/leanfran-go/LeanGoLib/Go.lean" 0644
  fi
  if [ -f "${src_dir}/share/leanfran-c/leanfran.h" ]; then
    install_file "${src_dir}/share/leanfran-c/leanfran.h" "${prefix}/share/leanfran-c/leanfran.h" 0644
  fi
  if [ -f "${src_dir}/share/leanfran-c/leanfran.c" ]; then
    install_file "${src_dir}/share/leanfran-c/leanfran.c" "${prefix}/share/leanfran-c/leanfran.c" 0644
  fi
  install_file "${src_dir}/bin/leanfran" "${prefix}/bin/leanfran" 0755

  printf 'Installed leanfran %s to %s/bin/leanfran\n' "$tag" "$prefix"

  case ":${PATH}:" in
    *":${prefix}/bin:"*) ;;
    *)
      printf '\nAdd %s/bin to your PATH:\n  export PATH="%s/bin:$PATH"\n' "$prefix" "$prefix"
      ;;
  esac

  if [ "$check_elan" -eq 1 ]; then
    if command -v lean >/dev/null 2>&1; then
      lean_ver=$(lean --version 2>/dev/null | head -n 1 || true)
      printf 'Detected Lean: %s\n' "$lean_ver"
    else
      printf '\nLean 4 is required for sync and check (not for running generated code).\n'
      printf 'Install Lean %s with elan:\n' "$LEAN_TOOLCHAIN"
      printf '  curl --proto '\''=https'\'' --tlsv1.2 -fsSL https://raw.githubusercontent.com/leanprover/elan/master/elan-init.sh | sh -s -- -y --default-toolchain %s\n' "$LEAN_TOOLCHAIN"
    fi
  fi
}

main "$@"
