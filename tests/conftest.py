"""pytest configuration for the pykd4 test suite.

The build directory is selected by the *running* interpreter, so the same tests
work for every preset without edits:

    CPython 3.14  ->  build/py314/Release
    CPython 3.15  ->  build/py315/Release

Overrides (environment variables):

* ``PYKD_MODULE_DIR``   — exact directory that contains pykd.pyd;
* ``PYKD_BUILD_CONFIG`` — configuration subdirectory, default ``Release``.

The conftest also registers the debugger DLL directories required by kdlib,
because the extension imports dbgeng.dll and msdia140.dll at load time. Inside
WinDbg these are already loaded; outside it they must be resolvable, otherwise
the import fails with "DLL load failed".
"""

from __future__ import annotations

import os
import sys
import tempfile
from pathlib import Path

import pytest

REPO_ROOT = Path(__file__).resolve().parents[1]
BUILD_ROOT = REPO_ROOT / "build"

# pykd4 for 3.14, py315 for 3.15, ... — matches the configure preset names.
PYTHON_TAG = f"py{sys.version_info.major}{sys.version_info.minor}"
BUILD_CONFIG = os.environ.get("PYKD_BUILD_CONFIG", "Release")

# Keep pytest's temporary files (tmp_path) inside the build tree. If the
# process TEMP is not writable, Python falls back to the current directory and
# pollutes the repository root with pytest-of-<user>.
_TMP_DIR = BUILD_ROOT / PYTHON_TAG / "tmp"
_TMP_DIR.mkdir(parents=True, exist_ok=True)
os.environ["TMP"] = str(_TMP_DIR)
os.environ["TEMP"] = str(_TMP_DIR)
tempfile.tempdir = None

# Debugger runtime DLLs are taken from the kdlibcpp vcpkg package (1.3.4+
# installs its pinned bin/x64 there), so tests use the same binaries as
# kdlibcpp and the wheel. Fall back to the system SDK only for old baselines.
_KDLIBCPP_BIN_DIR = BUILD_ROOT / PYTHON_TAG / "vcpkg_installed" / "x64-windows" / "bin"
if _KDLIBCPP_BIN_DIR.is_dir():
    _BIN_DIRS = (_KDLIBCPP_BIN_DIR,)
else:
    _BIN_DIRS = (
        Path(r"C:\Program Files (x86)\Windows Kits\10\Debuggers\x64"),
        Path(r"C:\Program Files (x86)\Windows Kits\10\DIA SDK\bin\amd64"),
    )

# Handles returned by os.add_dll_directory must stay alive while the extension
# is loaded, so keep them in a module-level list.
_DLL_DIR_HANDLES = [os.add_dll_directory(str(path)) for path in _BIN_DIRS if path.is_dir()]


def _module_dir() -> Path:
    override = os.environ.get("PYKD_MODULE_DIR")
    if override:
        return Path(override)
    return BUILD_ROOT / PYTHON_TAG / BUILD_CONFIG


MODULE_DIR = _module_dir()

# targetapp fixture (tests/targetapp): the debuggee is built next to pykd.pyd,
# its headers stay in the repository and are needed by source-compilation tests.
TARGETAPP_DIR = REPO_ROOT / "tests" / "targetapp"
TARGETAPP_INCLUDE_DIR = TARGETAPP_DIR / "include"
TARGETAPP_SOURCE_DIR = TARGETAPP_DIR / "source"
TARGETAPP_EXE = Path(os.environ.get("PYKD_TARGETAPP_EXE", MODULE_DIR / "targetapp.exe"))
TARGETAPP_PDB = TARGETAPP_EXE.with_suffix(".pdb")


@pytest.fixture(scope="session")
def targetapp_exe() -> Path:
    """targetapp.exe built next to pykd.pyd (debuggee for the test suites)."""
    if not TARGETAPP_EXE.is_file():
        pytest.fail(
            f"targetapp.exe not found at {TARGETAPP_EXE}. Build it with:\n"
            f"  cmake --build build/{PYTHON_TAG} --config {BUILD_CONFIG}"
        )
    return TARGETAPP_EXE


@pytest.fixture(scope="session")
def targetapp_pdb(targetapp_exe: Path) -> Path:
    """PDB of targetapp: tests read global symbols from it."""
    pdb = targetapp_exe.with_suffix(".pdb")
    if not pdb.is_file():
        pytest.fail(f"targetapp.pdb not found at {pdb}; the fixture must be built with /DEBUG")
    return pdb


@pytest.fixture(scope="session")
def targetapp_include() -> Path:
    """Include directory (test/testfunc.h, test/testvars.h) for source-compilation tests."""
    return TARGETAPP_INCLUDE_DIR


@pytest.fixture(scope="session")
def targetapp_source() -> Path:
    """Sources of the debuggee fixture."""
    return TARGETAPP_SOURCE_DIR



def _available_builds() -> list[str]:
    if not BUILD_ROOT.is_dir():
        return []
    return sorted(
        f"{path.parent.parent.relative_to(REPO_ROOT).as_posix()}/{path.parent.name}"
        for path in BUILD_ROOT.glob("*/*/pykd.pyd")
    )


if MODULE_DIR.is_dir():
    sys.path.insert(0, str(MODULE_DIR))


def pytest_configure(config: pytest.Config) -> None:
    if MODULE_DIR.is_dir():
        return

    available = _available_builds()
    hint = (
        "Available builds:\n  " + "\n  ".join(available)
        if available
        else "No pykd.pyd builds found under build/."
    )
    raise pytest.UsageError(
        f"pykd.pyd for CPython {sys.version_info.major}.{sys.version_info.minor} "
        f"not found in {MODULE_DIR}.\n{hint}\n"
        f"Build it with:\n  cmake --preset {PYTHON_TAG}\n"
        f"  cmake --build build/{PYTHON_TAG} --config {BUILD_CONFIG}\n"
        "or point PYKD_MODULE_DIR at the directory that contains pykd.pyd."
    )


def pytest_collection_modifyitems(items) -> None:
    """Write node id -> source location when CMake asks for test discovery.

    pytest_discover_tests() runs collection with PYKD_TEST_LOCATIONS set and
    uses the result to fill the CTest DEF_SOURCE_LINE property, which VS Code
    CMake Tools uses for "Go to test".
    """
    target = os.environ.get("PYKD_TEST_LOCATIONS")
    if not target:
        return

    lines = []
    for item in items:
        path = getattr(item, "path", None) or Path(str(item.fspath))
        location = getattr(item, "location", (None, None, None))
        # pytest reports the line 0-based; CMake/CTest and VS Code expect 1-based.
        lineno = (location[1] or 0) + 1
        lines.append(f"{item.nodeid}\t{Path(path).resolve().as_posix()}\t{lineno}")

    Path(target).write_text("\n".join(lines) + "\n", encoding="utf-8")
