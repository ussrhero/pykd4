"""Tests for the WinDbg bootstrapper installer (pykd.windbg)."""

from __future__ import annotations

import importlib.util
from pathlib import Path

MODULE_PATH = Path(__file__).resolve().parents[1] / "packaging" / "pykd" / "windbg.py"


def _load_module():
    spec = importlib.util.spec_from_file_location("pykd_windbg", MODULE_PATH)
    assert spec is not None and spec.loader is not None
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


windbg = _load_module()


def test_bundled_dll_name():
    assert windbg.bundled_dll().name == "pykd.dll"


def test_debugger_extension_dirs(tmp_path):
    classic = tmp_path / "pf86" / "Windows Kits" / "10" / "Debuggers" / "x64" / "winext"
    classic.mkdir(parents=True)
    x86 = tmp_path / "pf86" / "Windows Kits" / "10" / "Debuggers" / "x86" / "winext"
    x86.mkdir(parents=True)
    store = tmp_path / "local" / "Dbg" / "EngineExtensions"
    store.mkdir(parents=True)

    env = {
        "ProgramFiles(x86)": str(tmp_path / "pf86"),
        "ProgramFiles": str(tmp_path / "pf"),
        "LOCALAPPDATA": str(tmp_path / "local"),
    }
    assert windbg.debugger_extension_dirs(env) == [classic, store]


def test_install_extension_is_idempotent(tmp_path):
    dll = tmp_path / "pykd.dll"
    dll.write_bytes(b"MZ-bootstrapper")
    target = tmp_path / "dest"

    first = windbg.install_extension(dll, [target])
    assert first == [(target, "installed")]
    assert (target / "pykd.dll").read_bytes() == b"MZ-bootstrapper"

    second = windbg.install_extension(dll, [target])
    assert second == [(target, "up to date")]


def test_install_extension_reports_failure(tmp_path):
    dll = tmp_path / "pykd.dll"
    dll.write_bytes(b"MZ-bootstrapper")
    blocked = tmp_path / "blocked"
    blocked.write_text("not a directory", encoding="utf-8")

    results = windbg.install_extension(dll, [blocked])
    assert results[0][0] == blocked
    assert results[0][1].startswith("failed")


def test_main_installs_to_explicit_dir(tmp_path, capsys):
    dll = tmp_path / "pykd.dll"
    dll.write_bytes(b"MZ-bootstrapper")
    dest = tmp_path / "winext"

    rc = windbg.main(["install", "--extension-dir", str(dest), "--dll", str(dll)])
    assert rc == 0
    assert (dest / "pykd.dll").read_bytes() == b"MZ-bootstrapper"

    out = capsys.readouterr().out
    assert "installed" in out
    assert ".load" in out


def test_main_dry_run_falls_back_to_user_dir(tmp_path, monkeypatch, capsys):
    dll = tmp_path / "pykd.dll"
    dll.write_bytes(b"MZ-bootstrapper")
    monkeypatch.delenv("ProgramFiles(x86)", raising=False)
    monkeypatch.delenv("ProgramFiles", raising=False)
    monkeypatch.setenv("LOCALAPPDATA", str(tmp_path / "local"))

    rc = windbg.main(["install", "--dry-run", "--dll", str(dll)])
    assert rc == 0

    out = capsys.readouterr().out
    assert "would install" in out
    assert str(tmp_path / "local" / "pykd4" / "windbg") in out
