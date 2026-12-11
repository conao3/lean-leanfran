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
