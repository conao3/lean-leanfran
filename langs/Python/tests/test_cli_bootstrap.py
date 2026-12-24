"""Tests for the Python `leanfran` CLI bootstrapper (`_cli_bootstrap.py`)."""

from __future__ import annotations

import hashlib
import http.server
import io
import json
import os
import stat
import tarfile
import threading
from pathlib import Path
from typing import ClassVar

import pytest

from leanfran import _cli_bootstrap as bootstrap


def _make_fake_archive(version: str, target: str, payload_script: str) -> tuple[str, bytes, str]:
    tag = f"v{version}"
    archive_name = f"leanfran-{tag}-{target}.tar.gz"
    buf = io.BytesIO()
    with tarfile.open(fileobj=buf, mode="w:gz") as tar:
        data = payload_script.encode()
        info = tarfile.TarInfo(f"leanfran-{tag}-{target}/bin/leanfran")
        info.size = len(data)
        info.mode = 0o755
        tar.addfile(info, io.BytesIO(data))
    archive_bytes = buf.getvalue()
    digest = hashlib.sha256(archive_bytes).hexdigest()
    return archive_name, archive_bytes, f"{digest}  {archive_name}\n"


class _StaticHandler(http.server.BaseHTTPRequestHandler):
    files: ClassVar[dict[str, bytes]] = {}

    def do_GET(self) -> None:
        key = self.path.lstrip("/")
        if key not in self.files:
            self.send_response(404)
            self.end_headers()
            return
        body = self.files[key]
        self.send_response(200)
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def log_message(self, format: str, *args: object) -> None:
        return


def _serve(files: dict[str, bytes]):
    handler = type("Handler", (_StaticHandler,), {"files": files})
    server = http.server.ThreadingHTTPServer(("127.0.0.1", 0), handler)
    thread = threading.Thread(target=server.serve_forever, daemon=True)
    thread.start()
    return server


def test_setup_downloads_verifies_and_runs_compiler(tmp_path: Path, monkeypatch: pytest.MonkeyPatch, capsys) -> None:
    target = bootstrap.detect_target()
    assert target is not None
    ver = bootstrap.package_version()
    script = f"#!/usr/bin/env sh\necho 'leanfran {ver} (Lean 4.35.0)'\n"
    archive_name, archive_bytes, sums = _make_fake_archive(ver, target, script)
    server = _serve({archive_name: archive_bytes, "SHA256SUMS.txt": sums.encode()})
    try:
        port = server.server_address[1]
        monkeypatch.delenv("LEANFRAN_CLI", raising=False)
        monkeypatch.delenv("LEANFRAN_NO_AUTO_INSTALL", raising=False)
        monkeypatch.setenv("LEANFRAN_CACHE_DIR", str(tmp_path / "cache"))
        monkeypatch.setenv("LEANFRAN_RELEASE_BASE_URL", f"http://127.0.0.1:{port}")
        monkeypatch.setenv("PATH", "/usr/bin:/bin")

        assert bootstrap.main(["setup"]) == 0
        installed = bootstrap.cached_binary(ver)
        assert installed.is_file()
        assert installed.stat().st_mode & stat.S_IXUSR

        assert bootstrap.main(["--version"]) == 0
        out = capsys.readouterr().out
        assert f"installed compiler at {installed}" in out
    finally:
        server.shutdown()


def test_setup_rejects_checksum_mismatch(tmp_path: Path, monkeypatch: pytest.MonkeyPatch, capsys) -> None:
    target = bootstrap.detect_target()
    assert target is not None
    ver = bootstrap.package_version()
    archive_name, archive_bytes, _ = _make_fake_archive(ver, target, "#!/usr/bin/env sh\necho hi\n")
    bad_sums = f"{'0' * 64}  {archive_name}\n".encode()
    server = _serve({archive_name: archive_bytes, "SHA256SUMS.txt": bad_sums})
    try:
        port = server.server_address[1]
        monkeypatch.delenv("LEANFRAN_CLI", raising=False)
        monkeypatch.delenv("LEANFRAN_NO_AUTO_INSTALL", raising=False)
        monkeypatch.setenv("LEANFRAN_CACHE_DIR", str(tmp_path / "cache"))
        monkeypatch.setenv("LEANFRAN_RELEASE_BASE_URL", f"http://127.0.0.1:{port}")

        assert bootstrap.main(["setup"]) == bootstrap.EXIT_ENVIRONMENT
        err = capsys.readouterr().err
        assert "checksum mismatch" in err
    finally:
        server.shutdown()


def test_packaged_checksums_take_the_place_of_the_release(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch, capsys
) -> None:
    target = bootstrap.detect_target()
    assert target is not None
    ver = bootstrap.package_version()
    archive_name, archive_bytes, sums = _make_fake_archive(ver, target, "#!/usr/bin/env sh\necho hi\n")
    replaced = f"{'0' * 64}  {archive_name}\n"
    server = _serve({archive_name: archive_bytes, "SHA256SUMS.txt": sums.encode()})
    packaged = tmp_path / "release-checksums.txt"
    monkeypatch.setattr(bootstrap, "CHECKSUMS", packaged)
    monkeypatch.delenv("LEANFRAN_NO_AUTO_INSTALL", raising=False)
    monkeypatch.setenv("LEANFRAN_CACHE_DIR", str(tmp_path / "cache"))
    monkeypatch.setenv("LEANFRAN_RELEASE_BASE_URL", f"http://127.0.0.1:{server.server_address[1]}")
    try:
        packaged.write_text(replaced)
        with pytest.raises(RuntimeError, match="checksum mismatch"):
            bootstrap.install_prebuilt(ver)
        packaged.write_text(f"{'0' * 64}  another.tar.gz\n")
        with pytest.raises(RuntimeError, match=f"no prebuilt binary for {target}"):
            bootstrap.install_prebuilt(ver)
        packaged.write_text(sums)
        assert bootstrap.install_prebuilt(ver).is_file()
        assert bootstrap.packaged_checksums("0.0.1") is None
    finally:
        server.shutdown()


def test_no_auto_install_env_disables_download(tmp_path: Path, monkeypatch: pytest.MonkeyPatch, capsys) -> None:
    monkeypatch.delenv("LEANFRAN_CLI", raising=False)
    monkeypatch.setenv("LEANFRAN_NO_AUTO_INSTALL", "1")
    monkeypatch.setenv("LEANFRAN_CACHE_DIR", str(tmp_path / "empty-cache"))
    monkeypatch.setenv("PATH", "")

    assert bootstrap.main(["--version"]) == bootstrap.EXIT_ENVIRONMENT
    err = capsys.readouterr().err
    assert "LEANFRAN_NO_AUTO_INSTALL=1" in err


def test_doctor_json_reports_explicit_compiler(tmp_path: Path, monkeypatch: pytest.MonkeyPatch, capsys) -> None:
    ver = bootstrap.package_version()
    fake = tmp_path / "leanfran"
    fake.write_text(f"#!/usr/bin/env sh\necho 'leanfran {ver} (Lean 4.35.0)'\n")
    fake.chmod(0o755)
    monkeypatch.setenv("LEANFRAN_CLI", str(fake))

    rc = bootstrap.main(["doctor", "--json"])
    data = json.loads(capsys.readouterr().out)
    assert data["package_version"] == ver
    assert data["compiler"]["found"] is True
    assert data["compiler"]["matches_package"] is True
    assert data["compiler"]["path"] == str(fake)
    assert rc in (0, bootstrap.EXIT_ENVIRONMENT)
    assert os.path.isabs(data["cache_path"])


def test_find_external_skips_ts_wrapper(tmp_path: Path, monkeypatch: pytest.MonkeyPatch) -> None:
    ver = bootstrap.package_version()
    marker = tmp_path / "executed"
    fake = tmp_path / "leanfran"
    fake.write_text(
        f'#!/bin/sh\n# import {{ runBin }} from "../dist/bootstrap.js"\n: > "{marker}"\necho "leanfran {ver}"\n'
    )
    fake.chmod(0o755)
    monkeypatch.setenv("PATH", str(tmp_path))

    assert bootstrap.find_external_on_path(ver) is None
    assert not marker.exists()


def test_probe_timeout_returns_none(tmp_path: Path, monkeypatch: pytest.MonkeyPatch) -> None:
    slow = tmp_path / "slow-leanfran"
    slow.write_text("#!/bin/sh\nsleep 2\n")
    slow.chmod(0o755)
    monkeypatch.setattr(bootstrap, "_PROBE_TIMEOUT", 0.05)

    assert bootstrap._probe_compiler_version(slow) is None
    assert bootstrap._probe_cmd([str(slow)]) is None


def test_probe_env_guard_skips_resolution(tmp_path: Path, monkeypatch: pytest.MonkeyPatch) -> None:
    monkeypatch.delenv("LEANFRAN_CLI", raising=False)
    monkeypatch.delenv("LEANFRAN_NO_AUTO_INSTALL", raising=False)
    monkeypatch.setenv("LEANFRAN_CACHE_DIR", str(tmp_path / "empty-cache"))
    monkeypatch.setenv("LEANFRAN_BOOTSTRAP_PROBE", "1")
    monkeypatch.setenv("PATH", "")

    assert bootstrap.main(["--version"]) == bootstrap.EXIT_ENVIRONMENT


def _make_archive_with_members(
    version: str,
    target: str,
    members: list[tuple[tarfile.TarInfo, bytes | None]],
) -> tuple[str, bytes, str]:
    tag = f"v{version}"
    archive_name = f"leanfran-{tag}-{target}.tar.gz"
    buf = io.BytesIO()
    with tarfile.open(fileobj=buf, mode="w:gz") as tar:
        for info, payload in members:
            if payload is None:
                tar.addfile(info)
            else:
                info.size = len(payload)
                tar.addfile(info, io.BytesIO(payload))
    archive_bytes = buf.getvalue()
    digest = hashlib.sha256(archive_bytes).hexdigest()
    return archive_name, archive_bytes, f"{digest}  {archive_name}\n"


@pytest.mark.parametrize("link_kind", ["symlink", "hardlink", "traversal"])
def test_setup_rejects_unsafe_tar_entries(
    tmp_path: Path,
    monkeypatch: pytest.MonkeyPatch,
    capsys,
    link_kind: str,
) -> None:
    target = bootstrap.detect_target()
    assert target is not None
    ver = bootstrap.package_version()
    tag = f"v{ver}"
    root_name = f"leanfran-{tag}-{target}"
    outside = tmp_path / "outside-target"
    outside.mkdir()

    members: list[tuple[tarfile.TarInfo, bytes | None]] = []
    if link_kind == "symlink":
        sym = tarfile.TarInfo(f"{root_name}/escape")
        sym.type = tarfile.SYMTYPE
        sym.linkname = str(outside)
        members.append((sym, None))
        evil = tarfile.TarInfo(f"{root_name}/escape/pwned")
        evil.mode = 0o644
        members.append((evil, b"owned"))
    elif link_kind == "hardlink":
        reg = tarfile.TarInfo(f"{root_name}/bin/leanfran")
        reg.mode = 0o755
        members.append((reg, b"#!/bin/sh\necho hi\n"))
        lnk = tarfile.TarInfo(f"{root_name}/bin/leanfran-link")
        lnk.type = tarfile.LNKTYPE
        lnk.linkname = f"{root_name}/bin/leanfran"
        members.append((lnk, None))
    else:
        trav = tarfile.TarInfo("../pwned")
        trav.mode = 0o644
        members.append((trav, b"owned"))

    archive_name, archive_bytes, sums = _make_archive_with_members(ver, target, members)
    server = _serve({archive_name: archive_bytes, "SHA256SUMS.txt": sums.encode()})
    try:
        port = server.server_address[1]
        monkeypatch.delenv("LEANFRAN_CLI", raising=False)
        monkeypatch.delenv("LEANFRAN_NO_AUTO_INSTALL", raising=False)
        monkeypatch.setenv("LEANFRAN_CACHE_DIR", str(tmp_path / "cache"))
        monkeypatch.setenv("LEANFRAN_RELEASE_BASE_URL", f"http://127.0.0.1:{port}")

        assert bootstrap.main(["setup"]) == bootstrap.EXIT_ENVIRONMENT
        err = capsys.readouterr().err
        assert "refusing unsafe tar" in err
        assert not (outside / "pwned").exists()
        assert not (tmp_path / "pwned").exists()
        assert not bootstrap.cached_binary(ver).exists()
    finally:
        server.shutdown()


def test_concurrent_install_prebuilt_and_corrupt_cache_recovery(
    tmp_path: Path,
    monkeypatch: pytest.MonkeyPatch,
) -> None:
    import subprocess
    import sys

    target = bootstrap.detect_target()
    assert target is not None
    ver = bootstrap.package_version()
    script = f"#!/usr/bin/env sh\necho 'leanfran {ver} (Lean 4.35.0)'\n"
    archive_name, archive_bytes, sums = _make_fake_archive(ver, target, script)
    server = _serve({archive_name: archive_bytes, "SHA256SUMS.txt": sums.encode()})
    try:
        port = server.server_address[1]
        cache_dir = tmp_path / "cache"
        # Pre-seed an incomplete corrupt cache directory to verify stale cleanup under concurrency.
        corrupt_root = cache_dir / f"v{ver}"
        corrupt_root.mkdir(parents=True)
        (corrupt_root / "partial.txt").write_text("incomplete")

        env = {
            **os.environ,
            "LEANFRAN_CACHE_DIR": str(cache_dir),
            "LEANFRAN_RELEASE_BASE_URL": f"http://127.0.0.1:{port}",
            "PATH": "/usr/bin:/bin",
        }
        env.pop("LEANFRAN_CLI", None)
        env.pop("LEANFRAN_NO_AUTO_INSTALL", None)

        code = "from leanfran._cli_bootstrap import install_prebuilt; print(install_prebuilt())"
        procs = [
            subprocess.Popen(
                [sys.executable, "-c", code],
                stdout=subprocess.PIPE,
                stderr=subprocess.PIPE,
                text=True,
                env=env,
            )
            for _ in range(6)
        ]
        expected_bin = str(cache_dir / f"v{ver}" / "bin" / "leanfran")
        for proc in procs:
            out, err = proc.communicate(timeout=15)
            assert proc.returncode == 0, err
            assert out.strip() == expected_bin

        # Ensure shutil.move directory nesting never happened and corrupt file was replaced.
        nested = cache_dir / f"v{ver}" / f"leanfran-v{ver}-{target}"
        assert not nested.exists()
        assert not (corrupt_root / "partial.txt").exists()

        monkeypatch.setenv("LEANFRAN_CACHE_DIR", str(cache_dir))
        assert bootstrap._probe_compiler_version(Path(expected_bin)) == f"leanfran {ver} (Lean 4.35.0)"
    finally:
        server.shutdown()


def test_install_sh_hardening(tmp_path: Path) -> None:
    import subprocess

    repo_root = Path(__file__).resolve().parents[3]
    install_sh = repo_root / "maint" / "install.sh"
    assert install_sh.is_file()

    # 1. Reject invalid --version tags before making any network requests.
    for bad_ver in ("../invalid", "v1.0.0/../../escape", "1.2", "v1.2.3-rc1"):
        res = subprocess.run(
            ["sh", str(install_sh), "--version", bad_ver, "--prefix", str(tmp_path / "p1")],
            capture_output=True,
            text=True,
            check=False,
        )
        assert res.returncode != 0
        assert "invalid release tag" in res.stderr

    # 2. Truncated stream (`head -c 3000 maint/install.sh | sh`) executes nothing.
    truncated = install_sh.read_bytes()[:3000]
    prefix_trunc = tmp_path / "trunc-prefix"
    res_trunc = subprocess.run(
        ["sh"],
        input=truncated,
        capture_output=True,
        check=False,
        env={**os.environ, "LEANFRAN_INSTALL_DIR": str(prefix_trunc)},
    )
    assert not prefix_trunc.exists()
    assert res_trunc.returncode != 0

    # 3. End-to-end offline install via stub curl verifying --proto '=https' --tlsv1.2,
    #    symlink tar rejection, and atomic mv replacement.
    target = bootstrap.detect_target()
    assert target is not None
    ver = "0.27.1"
    tag = f"v{ver}"
    pkg = f"leanfran-{tag}-{target}"
    assets_dir = tmp_path / "assets"
    assets_dir.mkdir()

    buf = io.BytesIO()
    with tarfile.open(fileobj=buf, mode="w:gz") as tar:
        for rel, content in (
            (f"{pkg}/bin/leanfran", b'#!/bin/sh\nexec "$(dirname "$0")/leanfran-bin" "$@"\n'),
            (f"{pkg}/bin/leanfran-bin", b"#!/bin/sh\necho 'leanfran 0.27.1'\n"),
        ):
            ti = tarfile.TarInfo(rel)
            ti.mode = 0o755
            ti.size = len(content)
            tar.addfile(ti, io.BytesIO(content))
    good_tar = buf.getvalue()
    archive_name = f"{pkg}.tar.gz"
    (assets_dir / archive_name).write_bytes(good_tar)
    good_sum = hashlib.sha256(good_tar).hexdigest()
    (assets_dir / "SHA256SUMS.txt").write_text(f"{good_sum}  {archive_name}\n")

    stub_bin = tmp_path / "stub-bin"
    stub_bin.mkdir()
    curl_log = tmp_path / "curl.log"
    stub_curl = stub_bin / "curl"
    stub_curl.write_text(
        "#!/usr/bin/env python3\n"
        "import pathlib, shutil, sys\n"
        "args = sys.argv[1:]\n"
        f"with open({str(curl_log)!r}, 'a') as fh:\n"
        "    fh.write(' '.join(args) + '\\n')\n"
        "assert '--proto' in args and args[args.index('--proto') + 1] == '=https', args\n"
        "assert '--tlsv1.2' in args, args\n"
        "out = pathlib.Path(args[args.index('-o') + 1])\n"
        "url = args[-1]\n"
        "name = url.rsplit('/', 1)[-1]\n"
        f"src = pathlib.Path({str(assets_dir)!r}) / name\n"
        "shutil.copyfile(src, out)\n"
    )
    stub_curl.chmod(0o755)

    prefix = tmp_path / "prefix"
    (prefix / "bin").mkdir(parents=True)
    existing_bin = prefix / "bin" / "leanfran"
    existing_bin.write_text("#!/bin/sh\necho old\n")
    existing_bin.chmod(0o755)
    old_inode = existing_bin.stat().st_ino

    env = {
        **os.environ,
        "PATH": f"{stub_bin}:{os.environ.get('PATH', '/usr/bin:/bin')}",
    }
    res_ok = subprocess.run(
        [
            "sh",
            str(install_sh),
            "--version",
            ver,
            "--prefix",
            str(prefix),
            "--no-elan-check",
        ],
        capture_output=True,
        text=True,
        check=False,
        env=env,
    )
    assert res_ok.returncode == 0, res_ok.stderr
    assert existing_bin.stat().st_ino != old_inode
    run_ver = subprocess.run([str(existing_bin), "--version"], capture_output=True, text=True, check=True)
    assert run_ver.stdout.strip() == "leanfran 0.27.1"

    # 4. Symlink archive is rejected by install.sh before extraction.
    sym_buf = io.BytesIO()
    with tarfile.open(fileobj=sym_buf, mode="w:gz") as tar:
        sym_ti = tarfile.TarInfo(f"{pkg}/bin/leanfran")
        sym_ti.type = tarfile.SYMTYPE
        sym_ti.linkname = "/bin/sh"
        tar.addfile(sym_ti)
    bad_tar = sym_buf.getvalue()
    (assets_dir / archive_name).write_bytes(bad_tar)
    bad_sum = hashlib.sha256(bad_tar).hexdigest()
    (assets_dir / "SHA256SUMS.txt").write_text(f"{bad_sum}  {archive_name}\n")

    res_sym = subprocess.run(
        [
            "sh",
            str(install_sh),
            "--version",
            ver,
            "--prefix",
            str(tmp_path / "sym-prefix"),
            "--no-elan-check",
        ],
        capture_output=True,
        text=True,
        check=False,
        env=env,
    )
    assert res_sym.returncode != 0
    assert "refusing link entry" in res_sym.stderr

    # 5. SIGTERM during download cleans up TMP_DIR and terminates with status 143.
    import signal

    hang_bin = tmp_path / "hang-bin"
    hang_bin.mkdir()
    started_flag = tmp_path / "curl-started"
    hang_curl = hang_bin / "curl"
    hang_curl.write_text(f"#!/bin/sh\n: > {str(started_flag)!r}\nexec sleep 10\n")
    hang_curl.chmod(0o755)
    tmp_base = tmp_path / "tmp-base"
    tmp_base.mkdir()
    proc_sig = subprocess.Popen(
        [
            "sh",
            str(install_sh),
            "--version",
            ver,
            "--prefix",
            str(tmp_path / "sig-prefix"),
            "--no-elan-check",
        ],
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
        start_new_session=True,
        env={
            **os.environ,
            "PATH": f"{hang_bin}:{os.environ.get('PATH', '/usr/bin:/bin')}",
            "TMPDIR": str(tmp_base),
        },
    )
    import time

    for _ in range(100):
        if started_flag.exists():
            break
        time.sleep(0.02)
    assert started_flag.exists()
    os.killpg(proc_sig.pid, signal.SIGTERM)
    _, _ = proc_sig.communicate(timeout=5)
    assert proc_sig.returncode == 143
    assert list(tmp_base.iterdir()) == []
    assert not (tmp_path / "sig-prefix").exists()
