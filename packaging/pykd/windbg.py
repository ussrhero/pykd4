"""WinDbg integration helpers for pykd4.

The wheel bundles the pykd-ext bootstrapper (``pykd.dll``) next to the
extension module. pykd-ext is a WinDbg extension that loads Python and then
imports ``pykd``. Run:

    python -m pykd.windbg install

to copy the bootstrapper into the WinDbg extension directories and print the
commands needed to use it.
"""

from __future__ import annotations

import argparse
import os
import sys
from pathlib import Path

DLL_NAME = "pykd.dll"


def bundled_dll() -> Path:
    """Path to the pykd.dll shipped in the pykd package."""
    return Path(__file__).resolve().parent / DLL_NAME


def _same_path(left: Path, right: Path) -> bool:
    try:
        left = left.resolve()
        right = right.resolve()
    except OSError:
        pass
    return os.path.normcase(str(left)) == os.path.normcase(str(right))


def debugger_extension_dirs(env: dict[str, str] | None = None) -> list[Path]:
    """Return existing x64 WinDbg extension directories.

    Classic WinDbg keeps extensions in ``Debuggers\\x64\\winext``; the Store
    WinDbg uses ``%LOCALAPPDATA%\\Dbg\\EngineExtensions``.
    """
    env = os.environ if env is None else env
    candidates: list[Path] = []
    for variable in ("ProgramFiles(x86)", "ProgramFiles"):
        root = env.get(variable)
        if not root:
            continue
        candidates.append(
            Path(root) / "Windows Kits" / "10" / "Debuggers" / "x64" / "winext")
    local_app_data = env.get("LOCALAPPDATA")
    if local_app_data:
        candidates.append(Path(local_app_data) / "Dbg" / "EngineExtensions")

    result: list[Path] = []
    for candidate in candidates:
        if candidate.is_dir() and not any(_same_path(candidate, seen) for seen in result):
            result.append(candidate)
    return result


def user_extension_dir(env: dict[str, str] | None = None) -> Path:
    """Fallback directory under the user profile when WinDbg cannot be written."""
    env = os.environ if env is None else env
    local_app_data = env.get("LOCALAPPDATA")
    base = Path(local_app_data) if local_app_data else Path.home() / "AppData" / "Local"
    return base / "pykd4" / "windbg"


def install_extension(dll: Path, targets: list[Path], dry_run: bool = False) -> list[tuple[Path, str]]:
    """Copy *dll* into every directory in *targets*; return (dir, status) pairs."""
    data = dll.read_bytes()
    results: list[tuple[Path, str]] = []
    for target in targets:
        destination = target / dll.name
        try:
            if destination.is_file() and destination.read_bytes() == data:
                results.append((target, "up to date"))
                continue
        except OSError as exc:
            results.append((target, f"failed: {exc}"))
            continue

        if dry_run:
            results.append((target, "would install"))
            continue

        try:
            target.mkdir(parents=True, exist_ok=True)
            temporary = destination.with_name(destination.name + ".tmp")
            temporary.write_bytes(data)
            os.replace(temporary, destination)
        except OSError as exc:
            results.append((target, f"failed: {exc}"))
        else:
            results.append((target, "installed"))
    return results


def registered_pythons() -> list[tuple[str, Path]]:
    """Python installations visible to pykd-ext (registry PythonCore keys)."""
    try:
        import winreg
    except ImportError:
        return []

    view = getattr(winreg, "KEY_WOW64_64KEY", 0)
    found: dict[str, Path] = {}
    for hive in (winreg.HKEY_LOCAL_MACHINE, winreg.HKEY_CURRENT_USER):
        try:
            with winreg.OpenKey(hive, r"SOFTWARE\Python\PythonCore", 0,
                                winreg.KEY_READ | view) as core:
                index = 0
                while True:
                    try:
                        version = winreg.EnumKey(core, index)
                    except OSError:
                        break
                    index += 1
                    if version in found:
                        continue
                    try:
                        with winreg.OpenKey(core, version + r"\InstallPath") as install_key:
                            value, _ = winreg.QueryValueEx(install_key, "")
                    except OSError:
                        continue
                    if value:
                        found[version] = Path(value)
        except OSError:
            continue
    return sorted(found.items())


def current_python_visibility() -> tuple[bool, str]:
    """Whether pykd-ext will find the interpreter running this script."""
    if sys.prefix != sys.base_prefix:
        return False, (
            f"the current interpreter is a virtual environment ({sys.executable}); "
            "pykd-ext loads only interpreters registered under "
            "SOFTWARE\\Python\\PythonCore")
    version = f"{sys.version_info.major}.{sys.version_info.minor}"
    for registered_version, install_path in registered_pythons():
        if registered_version == version and _same_path(install_path, Path(sys.prefix)):
            return True, f"Python {version} at {install_path}"
    return False, (
        f"the current interpreter ({sys.executable}) is not the registered "
        f"Python {version} installation")


def print_python_advice(out=None) -> None:
    out = print if out is None else out
    interpreters = registered_pythons()
    if interpreters:
        out("pykd-ext selects Python from the registry (SOFTWARE\\Python\\PythonCore):")
        for version, path in interpreters:
            out(f"  {version}: {path}")
    else:
        out("pykd-ext found no registered Python installations (SOFTWARE\\Python\\PythonCore).")

    visible, reason = current_python_visibility()
    if visible:
        out(f"Python for pykd-ext: {reason}.")
    else:
        out(f"WARNING: {reason}.")
        out("  Install pykd4 into a registered system interpreter (not a venv) and select it in WinDbg,")
        out("  for example: !pykd.py -3.14 script.py  (or !pykd.info to see interpreters).")


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        prog="python -m pykd.windbg",
        description="Install the pykd-ext bootstrapper (pykd.dll) into WinDbg.")
    subparsers = parser.add_subparsers(dest="command", required=True)

    install = subparsers.add_parser(
        "install", help="copy pykd.dll into the detected WinDbg extension directories")
    install.add_argument(
        "--extension-dir", action="append", type=Path, default=None,
        help="target directory (repeatable); skips WinDbg detection")
    install.add_argument(
        "--dll", type=Path, default=None,
        help="pykd.dll to install (default: the copy bundled in this package)")
    install.add_argument(
        "--dry-run", action="store_true", help="show what would be copied")
    args = parser.parse_args(argv)

    dll = args.dll if args.dll is not None else bundled_dll()
    if not dll.is_file():
        print(f"error: {dll} not found (pass --dll or reinstall the pykd4 wheel)", file=sys.stderr)
        return 1

    explicit = args.extension_dir is not None
    targets = list(args.extension_dir) if explicit else debugger_extension_dirs()
    fallback = False
    if not targets:
        targets = [user_extension_dir()]
        fallback = True

    results = install_extension(dll, targets, dry_run=args.dry_run)

    # Standard WinDbg directories exist but are not writable (no admin rights):
    # fall back to the per-user directory and print the full .load path.
    if all(status.startswith("failed") for _, status in results) and not explicit:
        fallback_dir = user_extension_dir()
        if not any(_same_path(fallback_dir, target) for target in targets):
            extra = install_extension(dll, [fallback_dir], dry_run=args.dry_run)
            results.extend(extra)
            if not extra[-1][1].startswith("failed"):
                fallback = True

    print(f"pykd.dll: {dll}")
    for target, status in results:
        print(f"  {status}: {target / dll.name}")

    successful = [(target, status) for target, status in results
                  if not status.startswith("failed")]
    if not successful:
        print("error: could not install pykd.dll into any directory", file=sys.stderr)
        return 1

    print()
    print("In WinDbg:")
    if fallback or explicit:
        for target, _ in successful:
            print(f'  .load "{target / dll.name}"')
    else:
        print("  .load pykd")
    print("  !pykd.info")
    print(f"  !pykd.py -{sys.version_info.major}.{sys.version_info.minor} script.py")
    print()
    print_python_advice()
    return 0


if __name__ == "__main__":
    sys.exit(main())
