#!/usr/bin/env sh
# Install prebuilt leanfran and cargo-leanfran binaries from GitHub Releases.
# Usage:
#   curl -fsSL https://github.com/conao3/lean-leanfran/releases/latest/download/install.sh | sh
#   sh maint/install.sh [--version v0.16.0] [--prefix ~/.local] [--no-elan-check]
set -eu

REPO="${LEANFRAN_REPO:-conao3/lean-leanfran}"
BASE_URL="${LEANFRAN_RELEASE_BASE_URL:-}"
PREFIX="${LEANFRAN_INSTALL_DIR:-$HOME/.local}"
VERSION="${LEANFRAN_INSTALL_VERSION:-}"
CHECK_ELAN=1
LEAN_TOOLCHAIN="leanprover/lean4:v4.35.0"

usage() {
  cat <<'EOF'
usage: install.sh [options]

Install prebuilt leanfran and cargo-leanfran binaries from GitHub Releases.

options:
  --version <ver>   Release tag to install (for example v0.16.0 or 0.16.0; default: latest)
  --prefix <dir>    Install prefix (default: $HOME/.local; binaries go in <prefix>/bin)
  --no-elan-check   Skip the Lean 4 toolchain check after installation
  --help, -h        Print this help
EOF
}

die() {
  printf 'leanfran install: %s\n' "$1" >&2
  exit 1
}

need_cmd() {
  command -v "$1" >/dev/null 2>&1 || die "missing required command: $1"
}

while [ $# -gt 0 ]; do
  case "$1" in
    --version)
      [ $# -ge 2 ] || die "missing value for --version"
      VERSION="$2"
      shift 2
      ;;
    --prefix)
      [ $# -ge 2 ] || die "missing value for --prefix"
      PREFIX="$2"
      shift 2
      ;;
    --no-elan-check)
      CHECK_ELAN=0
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

resolve_version() {
  if [ -n "$VERSION" ]; then
    case "$VERSION" in
      v*) printf '%s\n' "$VERSION" ;;
      *) printf 'v%s\n' "$VERSION" ;;
    esac
    return
  fi
  if [ -n "$BASE_URL" ]; then
    die "--version is required when LEANFRAN_RELEASE_BASE_URL is set"
  fi
  final_url=$(curl -fsSLI -o /dev/null -w '%{url_effective}' "https://github.com/${REPO}/releases/latest") \
    || die "failed to resolve latest release tag for ${REPO}"
  tag=$(printf '%s\n' "$final_url" | sed -n 's#.*/tag/\(v[0-9][0-9.]*\)$#\1#p')
  [ -n "$tag" ] || die "could not parse release tag from ${final_url}"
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

TARGET=$(detect_target)
TAG=$(resolve_version)
ARCHIVE="leanfran-${TAG}-${TARGET}.tar.gz"

if [ -n "$BASE_URL" ]; then
  DOWNLOAD_ROOT="${BASE_URL%/}"
else
  DOWNLOAD_ROOT="https://github.com/${REPO}/releases/download/${TAG}"
fi

TMP_DIR=$(mktemp -d "${TMPDIR:-/tmp}/leanfran-install.XXXXXX")
trap 'rm -rf "$TMP_DIR"' EXIT INT TERM

printf 'Downloading %s (%s)...\n' "$ARCHIVE" "$TAG" >&2
curl -fsSL "${DOWNLOAD_ROOT}/${ARCHIVE}" -o "${TMP_DIR}/${ARCHIVE}" \
  || die "failed to download ${DOWNLOAD_ROOT}/${ARCHIVE}"
curl -fsSL "${DOWNLOAD_ROOT}/SHA256SUMS.txt" -o "${TMP_DIR}/SHA256SUMS.txt" \
  || die "failed to download ${DOWNLOAD_ROOT}/SHA256SUMS.txt"

expected=$(awk -v file="$ARCHIVE" '$2 == file || $2 == "*" file { print $1; exit }' "${TMP_DIR}/SHA256SUMS.txt")
[ -n "$expected" ] || die "checksum entry for ${ARCHIVE} not found in SHA256SUMS.txt"
actual=$(sha256_file "${TMP_DIR}/${ARCHIVE}")
if [ "$actual" != "$expected" ]; then
  die "checksum mismatch for ${ARCHIVE}: expected ${expected}, got ${actual}"
fi

tar -xzf "${TMP_DIR}/${ARCHIVE}" -C "${TMP_DIR}"
SRC_DIR="${TMP_DIR}/leanfran-${TAG}-${TARGET}"
[ -d "$SRC_DIR/bin" ] || die "unexpected archive layout: missing ${SRC_DIR}/bin"

mkdir -p "${PREFIX}/bin" "${PREFIX}/share/leanfran-go/LeanGoLib" "${PREFIX}/share/leanfran-c"
cp "${SRC_DIR}/bin/leanfran" "${PREFIX}/bin/leanfran"
cp "${SRC_DIR}/bin/leanfran-bin" "${PREFIX}/bin/leanfran-bin"
if [ -f "${SRC_DIR}/bin/cargo-leanfran" ]; then
  cp "${SRC_DIR}/bin/cargo-leanfran" "${PREFIX}/bin/cargo-leanfran"
  chmod +x "${PREFIX}/bin/cargo-leanfran"
fi
chmod +x "${PREFIX}/bin/leanfran" "${PREFIX}/bin/leanfran-bin"

if [ -f "${SRC_DIR}/share/leanfran-go/LeanGoLib/Go.lean" ]; then
  cp "${SRC_DIR}/share/leanfran-go/LeanGoLib/Go.lean" "${PREFIX}/share/leanfran-go/LeanGoLib/Go.lean"
fi
if [ -f "${SRC_DIR}/share/leanfran-c/leanfran.h" ]; then
  cp "${SRC_DIR}/share/leanfran-c/leanfran.h" "${PREFIX}/share/leanfran-c/leanfran.h"
fi
if [ -f "${SRC_DIR}/share/leanfran-c/leanfran.c" ]; then
  cp "${SRC_DIR}/share/leanfran-c/leanfran.c" "${PREFIX}/share/leanfran-c/leanfran.c"
fi

printf 'Installed leanfran %s to %s/bin/leanfran\n' "$TAG" "$PREFIX"

case ":${PATH}:" in
  *":${PREFIX}/bin:"*) ;;
  *)
    printf '\nAdd %s/bin to your PATH:\n  export PATH="%s/bin:$PATH"\n' "$PREFIX" "$PREFIX"
    ;;
esac

if [ "$CHECK_ELAN" -eq 1 ]; then
  if command -v lean >/dev/null 2>&1; then
    lean_ver=$(lean --version 2>/dev/null | head -n 1 || true)
    printf 'Detected Lean: %s\n' "$lean_ver"
  else
    printf '\nLean 4 is required for sync and check (not for running generated code).\n'
    printf 'Install Lean %s with elan:\n' "$LEAN_TOOLCHAIN"
    printf '  curl -fsSL https://raw.githubusercontent.com/leanprover/elan/master/elan-init.sh | sh -s -- -y --default-toolchain %s\n' "$LEAN_TOOLCHAIN"
  fi
fi
