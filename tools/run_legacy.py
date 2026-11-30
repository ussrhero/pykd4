#!/usr/bin/env python3
"""Run one module of the legacy pykd acceptance suite (tests/legacy) on pykd4.

The legacy tests are unittest-based and expect a running debug session, so the
runner mirrors what the old pykdtest.py did:

    pykd.initialize()
    target.processId = pykd.startProcess(target.appPath)
    target.module    = pykd.module(target.moduleName)
    pykd.go()
    <run the unittest module>
    pykd.killProcess()

Usage (run with the interpreter matching the build directory):

    py -3.14 tools/run_legacy.py --module basetest
    py -3.14 tools/run_legacy.py --module memtest --targetapp build/py314/Release/targetapp.exe

The build directory defaults to build/py3<minor>/Release and must contain
pykd.pyd, targetapp.exe and targetapp.pdb.
"""

from __future__ import annotations

import argparse
import importlib
import os
import sys
import unittest
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[1]
LEGACY_DIR = REPO_ROOT / "tests" / "legacy"
DEFAULT_BUILD_DIR = (
    REPO_ROOT / "build" / f"py{sys.version_info.major}{sys.version_info.minor}" / "Release"
)

# kdlib needs dbgeng.dll (and msdia140.dll when a DIA-based engine is used).
_BIN_DIRS = (
    Path(r"C:\Program Files (x86)\Windows Kits\10\Debuggers\x64"),
    Path(r"C:\Program Files (x86)\Windows Kits\10\DIA SDK\bin\amd64"),
)


def _prepare_environment(build_dir: Path, targetapp: Path, reference: bool) -> None:
    for path in _BIN_DIRS:
        if path.is_dir():
            os.add_dll_directory(str(path))

    if not targetapp.is_file():
        raise SystemExit(f"targetapp.exe not found at {targetapp}; build the tests first")
    if not targetapp.with_suffix(".pdb").is_file():
        raise SystemExit(f"targetapp.pdb not found next to {targetapp}; build with /DEBUG")

    if reference:
        # Use the pykd installed in the running interpreter (3.9 wheel), not pykd4.
        import pykd  # noqa: F401,PLC0415

        if "site-packages" not in getattr(pykd, "__file__", ""):
            raise SystemExit(
                f"--reference expects an installed pykd, got {pykd.__file__}; "
                "run this script with the reference venv interpreter"
            )
    else:
        if not (build_dir / "pykd.pyd").is_file():
            raise SystemExit(f"pykd.pyd not found in {build_dir}; build the module first")
        sys.path.insert(0, str(build_dir))

    sys.path.insert(0, str(LEGACY_DIR))


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--module", required=True, help="legacy module name, e.g. basetest")
    parser.add_argument(
        "--build-dir",
        default=str(DEFAULT_BUILD_DIR),
        help="directory that contains pykd.pyd/targetapp.exe",
    )
    parser.add_argument("--targetapp", default=None, help="explicit path to targetapp.exe")
    parser.add_argument(
        "--keep",
        action="store_true",
        help="do not kill the target after the run (useful for debugging)",
    )
    parser.add_argument(
        "--reference",
        action="store_true",
        help="run against the pykd installed in the current interpreter (baseline mode)",
    )
    parser.add_argument(
        "--target-mode",
        choices=("auto", "start", "none"),
        default="auto",
        help=(
            "start a debuggee before the tests: 'auto' starts one only when the module "
            "neither starts its own target nor loads a dump (a live debuggee makes "
            "OpenDumpFileWide fail)"
        ),
    )
    args = parser.parse_args(argv)

    build_dir = Path(args.build_dir)
    targetapp = Path(args.targetapp) if args.targetapp else build_dir / "targetapp.exe"
    _prepare_environment(build_dir, targetapp, args.reference)

    module_source = (LEGACY_DIR / f"{args.module}.py").read_text(encoding="utf-8", errors="ignore")
    if args.target_mode == "auto":
        manages_target = "startProcess(" in module_source or "loadDump(" in module_source
        target_mode = "none" if manages_target else "start"
    else:
        target_mode = args.target_mode

    import pykd  # noqa: PLC0415 - imported after sys.path/os.add_dll_directory setup
    import target  # noqa: PLC0415 - legacy globals module

    print(f"pykd {getattr(pykd, '__version__', '<no __version__>')} on CPython {sys.version.split()[0]}")
    print(f"module: {build_dir / 'pykd.pyd'}")
    print(f"target: {targetapp}")

    target.appPath = str(targetapp)
    target.moduleName = targetapp.stem

    pykd.initialize()
    try:
        if target_mode == "start":
            target.processId = pykd.startProcess(target.appPath)
            try:
                target.module = pykd.module(target.moduleName)
                target.module.reload()
            except NotImplementedError as error:
                print(f"warning: cannot bind target.module yet: {error}")
            pykd.go()

        module = importlib.import_module(args.module)
        suite = unittest.defaultTestLoader.loadTestsFromModule(module)
        result = unittest.TextTestRunner(verbosity=2).run(suite)
        return 0 if result.wasSuccessful() else 1
    finally:
        if not args.keep:
            try:
                if target_mode == "start":
                    pykd.killProcess()
                else:
                    pykd.deinitialize()
            except Exception as error:  # noqa: BLE001 - cleanup best effort
                print(f"warning: cleanup failed: {error}")


if __name__ == "__main__":
    sys.exit(main())
