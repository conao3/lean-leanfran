"""Bootstrap wrapper for the `leanfran` CLI entry point in the Python package.

Resolves the matching release of the `leanfran` compiler binary in order:
1. `LEANFRAN_CLI` environment variable (explicit override)
2. An external `leanfran` binary on `PATH` whose `--version` matches this package
3. Cached prebuilt binary in `~/.cache/leanfran/v<version>/bin/leanfran`
4. On-demand download from GitHub Releases (disabled when `LEANFRAN_NO_AUTO_INSTALL=1`), verified with
   the SHA-256 in `release-checksums.txt` of a published package, or else in `SHA256SUMS.txt` of the release

Also provides `leanfran doctor [--json]` and `leanfran setup`.
"""

from __future__ import annotations

import hashlib
import importlib.metadata
import json
import os
import platform
import shutil
import stat
import subprocess
import sys
import tarfile
import tempfile
import urllib.error
import urllib.request
from pathlib import Path

from leanfran import embed

REPO = "conao3/lean-leanfran"
EXIT_OK = 0
EXIT_USAGE = 252
EXIT_ENVIRONMENT = 255
_PROBE_TIMEOUT: float = 10
_PROBE_ENV_VAR = "LEANFRAN_BOOTSTRAP_PROBE"
_WRAPPER_MARKERS = (b"leanfran._cli_bootstrap", b"dist/bootstrap.js")


CHECKSUMS = Path(__file__).with_name("release-checksums.txt")


def packaged_checksums(version: str) -> str | None:
    """The `SHA256SUMS.txt` of the release that `Publish` put into this package, for its own version."""
    if version != package_version() or not CHECKSUMS.is_file():
        return None
    return CHECKSUMS.read_text("utf-8")


def package_version() -> str:
    try:
        return importlib.metadata.version("leanfran")
    except importlib.metadata.PackageNotFoundError:
        return "0.0.0"


def detect_target() -> str | None:
    system = platform.system()
    machine = platform.machine().lower()
    os_map = {"Linux": "unknown-linux-gnu", "Darwin": "apple-darwin"}
    arch_map = {"x86_64": "x86_64", "amd64": "x86_64", "aarch64": "aarch64", "arm64": "aarch64"}
    os_part = os_map.get(system)
    arch_part = arch_map.get(machine)
    if not os_part or not arch_part:
        return None
    return f"{arch_part}-{os_part}"


def cache_root(version: str | None = None) -> Path:
    ver = version or package_version()
    base = os.environ.get("LEANFRAN_CACHE_DIR")
    if base:
        return Path(base) / f"v{ver}"
    xdg = os.environ.get("XDG_CACHE_HOME")
    root = Path(xdg) if xdg else Path.home() / ".cache"
    return root / "leanfran" / f"v{ver}"


def cached_binary(version: str | None = None) -> Path:
    return cache_root(version) / "bin" / "leanfran"


def _same_executable(a: Path, b: Path) -> bool:
    try:
        return a.resolve() == b.resolve()
    except OSError:
        return False


def _probe_compiler_version(binary: Path) -> str | None:
    env = {**os.environ, _PROBE_ENV_VAR: "1"}
    try:
        proc = subprocess.run(
            [str(binary), "--version"],
            capture_output=True,
            text=True,
            timeout=_PROBE_TIMEOUT,
            check=False,
            env=env,
        )
    except (OSError, subprocess.SubprocessError):
        return None
    if proc.returncode != 0:
        return None
    line = proc.stdout.strip().splitlines()[0] if proc.stdout.strip() else ""
    return line or None


def _version_matches(version_line: str | None, version: str) -> bool:
    if not version_line:
        return False
    return version_line.startswith(f"leanfran {version} ") or version_line == f"leanfran {version}"


def find_external_on_path(version: str, self_argv0: str | None = None) -> Path | None:
    self_path = Path(self_argv0).resolve() if self_argv0 and Path(self_argv0).exists() else None
    path_env = os.environ.get("PATH", "")
    seen: set[Path] = set()
    for entry in path_env.split(os.pathsep):
        if not entry:
            continue
        candidate = Path(entry) / "leanfran"
        if not candidate.is_file() or not os.access(candidate, os.X_OK):
            continue
        try:
            resolved = candidate.resolve()
        except OSError:
            continue
        if resolved in seen:
            continue
        seen.add(resolved)
        if self_path and _same_executable(candidate, self_path):
            continue
        # Avoid recursing into Python or TypeScript bootstrap wrappers.
        try:
            head = candidate.read_bytes()[:512]
            if any(marker in head for marker in _WRAPPER_MARKERS):
                continue
        except OSError:
            continue
        if _version_matches(_probe_compiler_version(candidate), version):
            return candidate
    return None


def _download_bytes(url: str) -> bytes:
    req = urllib.request.Request(url, headers={"User-Agent": f"leanfran-python/{package_version()}"})
    with urllib.request.urlopen(req, timeout=120) as resp:
        return resp.read()


def _parse_checksum(checksums_text: str, filename: str) -> str | None:
    for line in checksums_text.splitlines():
        parts = line.strip().split()
        if len(parts) >= 2 and parts[1].lstrip("*") == filename:
            return parts[0].lower()
    return None


def _safe_extract_tar(tar: tarfile.TarFile, dest: Path) -> None:
    dest_resolved = dest.resolve()
    for member in tar.getmembers():
        parts = Path(member.name).parts
        if not member.name or os.path.isabs(member.name) or ".." in parts:
            raise RuntimeError(f"refusing unsafe tar path: {member.name}")
        if member.issym() or member.islnk():
            raise RuntimeError(f"refusing unsafe tar link: {member.name}")
        if not (member.isfile() or member.isdir()):
            raise RuntimeError(f"refusing non-regular tar entry: {member.name}")
        target = (dest / member.name).resolve()
        if not str(target).startswith(str(dest_resolved) + os.sep) and target != dest_resolved:
            raise RuntimeError(f"refusing unsafe tar path: {member.name}")
    tar.extractall(dest, filter="data")


def _place_extracted_cache(extracted: Path, dest: Path, cached: Path, tmp: Path) -> Path:
    if cached.is_file() and os.access(cached, os.X_OK):
        return cached
    try:
        os.rename(extracted, dest)
        return cached
    except OSError:
        if cached.is_file() and os.access(cached, os.X_OK):
            return cached
        if os.path.lexists(dest):
            stale = tmp / f"stale-{os.getpid()}"
            try:
                os.rename(dest, stale)
            except FileNotFoundError:
                pass
            except OSError:
                if cached.is_file() and os.access(cached, os.X_OK):
                    return cached
                raise
        try:
            os.rename(extracted, dest)
        except OSError:
            if cached.is_file() and os.access(cached, os.X_OK):
                return cached
            raise
    return cached


def install_prebuilt(version: str | None = None) -> Path:
    ver = version or package_version()
    if os.environ.get("LEANFRAN_NO_AUTO_INSTALL") == "1":
        raise RuntimeError(
            f"leanfran {ver} compiler not found and LEANFRAN_NO_AUTO_INSTALL=1 is set; "
            f"install leanfran v{ver} or set LEANFRAN_CLI"
        )
    target = detect_target()
    if not target:
        raise RuntimeError(
            f"no prebuilt leanfran binary for {platform.system()}/{platform.machine()}; "
            "build from source with 'lake build leanfran' and set LEANFRAN_CLI"
        )
    tag = f"v{ver}"
    archive = f"leanfran-{tag}-{target}.tar.gz"
    base_url = os.environ.get("LEANFRAN_RELEASE_BASE_URL", "").rstrip("/")
    if not base_url:
        repo = os.environ.get("LEANFRAN_REPO", REPO)
        base_url = f"https://github.com/{repo}/releases/download/{tag}"

    packaged = packaged_checksums(ver)
    if packaged is not None and not _parse_checksum(packaged, archive):
        raise RuntimeError(
            f"release {tag} has no prebuilt binary for {target}; "
            "build from source with 'lake build leanfran' and set LEANFRAN_CLI"
        )
    print(f"leanfran: downloading prebuilt compiler {archive}...", file=sys.stderr)
    try:
        checksums_raw = packaged or _download_bytes(f"{base_url}/SHA256SUMS.txt").decode("utf-8")
        archive_bytes = _download_bytes(f"{base_url}/{archive}")
    except (urllib.error.URLError, OSError) as exc:
        raise RuntimeError(
            f"failed to download {base_url}/{archive}: {exc}; "
            f"install manually from https://github.com/{REPO}/releases/tag/{tag} or set LEANFRAN_CLI"
        ) from None

    expected = _parse_checksum(checksums_raw, archive)
    if not expected:
        raise RuntimeError(f"SHA256SUMS.txt does not list {archive}")
    actual = hashlib.sha256(archive_bytes).hexdigest().lower()
    if actual != expected:
        raise RuntimeError(f"checksum mismatch for {archive}: expected {expected}, got {actual}")

    dest = cache_root(ver)
    dest.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=dest.parent, prefix=".leanfran-dl-") as tmp_str:
        tmp = Path(tmp_str)
        tar_path = tmp / archive
        tar_path.write_bytes(archive_bytes)
        with tarfile.open(tar_path, "r:gz") as tar:
            _safe_extract_tar(tar, tmp)
        extracted = tmp / f"leanfran-{tag}-{target}"
        if not (extracted / "bin" / "leanfran").is_file():
            raise RuntimeError(f"unexpected archive layout in {archive}: missing bin/leanfran")
        for exe in (
            extracted / "bin" / "leanfran",
            extracted / "bin" / "leanfran-bin",
            extracted / "bin" / "cargo-leanfran",
        ):
            if exe.is_file():
                exe.chmod(exe.stat().st_mode | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH)
        return _place_extracted_cache(extracted, dest, cached_binary(ver), tmp)


def resolve_compiler(argv0: str | None = None, *, allow_download: bool = True) -> Path:
    explicit = os.environ.get("LEANFRAN_CLI")
    if explicit:
        path = Path(explicit)
        if path.is_file():
            return path
        raise RuntimeError(f"LEANFRAN_CLI does not exist: {explicit}")

    ver = package_version()
    external = find_external_on_path(ver, argv0)
    if external:
        return external

    cached = cached_binary(ver)
    if cached.is_file() and os.access(cached, os.X_OK):
        return cached

    if not allow_download:
        raise RuntimeError(f"leanfran {ver} compiler not found")
    return install_prebuilt(ver)


def _probe_cmd(cmd: list[str]) -> str | None:
    try:
        proc = subprocess.run(cmd, capture_output=True, text=True, timeout=_PROBE_TIMEOUT, check=False)
    except (OSError, subprocess.SubprocessError):
        return None
    if proc.returncode != 0:
        return None
    lines = [line.strip() for line in proc.stdout.splitlines() if line.strip()]
    return lines[0] if lines else ""


def run_doctor(args: list[str], argv0: str | None = None) -> int:
    as_json = False
    for arg in args:
        if arg == "--json":
            as_json = True
        elif arg in ("--help", "-h"):
            print("usage: leanfran doctor [--json]\n\nCheck the leanfran compiler, Lean toolchain and host tools.")
            return EXIT_OK
        else:
            print(f"leanfran: unknown option '{arg}' for doctor", file=sys.stderr)
            return EXIT_USAGE

    ver = package_version()
    compiler_path: Path | None = None
    compiler_version: str | None = None
    try:
        compiler_path = resolve_compiler(argv0, allow_download=False)
        compiler_version = _probe_compiler_version(compiler_path)
    except RuntimeError:
        compiler_path = None

    lean_path = shutil.which("lean")
    lake_path = shutil.which("lake")
    hash_cmd = shutil.which("sha256sum") or shutil.which("shasum")
    lean_version = _probe_cmd(["lean", "--version"]) if lean_path else None

    report = {
        "package_version": ver,
        "expected_lean_version": embed.LEAN_VERSION,
        "target": detect_target(),
        "compiler": {
            "found": compiler_path is not None,
            "path": str(compiler_path) if compiler_path else None,
            "version": compiler_version,
            "matches_package": _version_matches(compiler_version, ver),
        },
        "cache_path": str(cached_binary(ver)),
        "lean": {"found": lean_path is not None, "path": lean_path, "version": lean_version},
        "lake": {"found": lake_path is not None, "path": lake_path},
        "checksum_tool": {"found": hash_cmd is not None, "path": hash_cmd},
    }

    ok = (
        report["compiler"]["found"]
        and report["compiler"]["matches_package"]
        and report["lean"]["found"]
        and report["lake"]["found"]
        and report["checksum_tool"]["found"]
    )
    if as_json:
        print(json.dumps(report, indent=2))
        return EXIT_OK if ok else EXIT_ENVIRONMENT

    print(f"leanfran package: {ver} (expects Lean {embed.LEAN_VERSION})")
    if compiler_path:
        status = "ok" if report["compiler"]["matches_package"] else "version mismatch"
        print(f"compiler:         {compiler_path} ({compiler_version or 'unknown'}, {status})")
    else:
        print(f"compiler:         missing (run 'leanfran setup' or set LEANFRAN_CLI; cache: {cached_binary(ver)})")
    print(f"lean:             {lean_version or 'missing'}")
    print(f"lake:             {lake_path or 'missing'}")
    print(f"checksum tool:    {hash_cmd or 'missing (need sha256sum or shasum)'}")
    return EXIT_OK if ok else EXIT_ENVIRONMENT


def run_setup(args: list[str]) -> int:
    for arg in args:
        if arg in ("--help", "-h"):
            print(
                "usage: leanfran setup\n\n"
                "Download and verify the prebuilt leanfran compiler matching this Python package."
            )
            return EXIT_OK
        print(f"leanfran: unknown option '{arg}' for setup", file=sys.stderr)
        return EXIT_USAGE
    try:
        path = install_prebuilt()
    except RuntimeError as exc:
        print(f"leanfran: {exc}", file=sys.stderr)
        return EXIT_ENVIRONMENT
    print(f"leanfran: installed compiler at {path}")
    return EXIT_OK


def main(argv: list[str] | None = None) -> int:
    args = sys.argv[1:] if argv is None else list(argv)
    argv0 = sys.argv[0] if argv is None else None
    if os.environ.get(_PROBE_ENV_VAR) == "1" and args == ["--version"]:
        return EXIT_ENVIRONMENT
    if args and args[0] == "doctor":
        return run_doctor(args[1:], argv0)
    if args and args[0] == "setup":
        return run_setup(args[1:])
    try:
        compiler = resolve_compiler(argv0, allow_download=True)
    except RuntimeError as exc:
        print(f"leanfran: {exc}", file=sys.stderr)
        return EXIT_ENVIRONMENT
    completed = subprocess.run([str(compiler), *args], check=False)
    return completed.returncode


if __name__ == "__main__":
    raise SystemExit(main())
