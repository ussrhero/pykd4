"""Build pykd4 wheels for a given built pykd.pyd.

The wheel installs the ``pykd`` package with the extension module and the
runtime DLLs it needs (DIA, dbgeng set and LLVM's zlib/zstd), laid out like the
reference pykd wheel: debugger DLLs live next to pykd.pyd.

Usage:
    py -3.14 tools/build_wheel.py --build-dir build/py314/Release --python-tag cp314
    py -3.15 tools/build_wheel.py --build-dir build/py315/Release --python-tag cp315
"""

from __future__ import annotations

import argparse
import base64
import hashlib
import re
import sys
import zipfile
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[1]
DEFAULT_DEBUGGERS = Path(r"C:\Program Files (x86)\Windows Kits\10\Debuggers\x64")

# DLLs produced next to pykd.pyd by the build (DIA + LLVM runtime).
BUILD_DLLS = ("msdia140.dll", "libz.dll", "zstd.dll")

# Debugger engine DLLs (same set the reference pykd wheel ships).
DEBUGGER_DLLS = ("dbgeng.dll", "dbghelp.dll", "DbgModel.dll", "symsrv.dll", "srcsrv.dll")


def project_version() -> str:
    text = (REPO_ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    match = re.search(r"project\s*\(\s*pykd4\s+VERSION\s+([0-9.]+)", text)
    if not match:
        raise SystemExit("cannot find project version in CMakeLists.txt")
    return match.group(1)


def record_line(arcname: str, data: bytes) -> str:
    digest = base64.urlsafe_b64encode(hashlib.sha256(data).digest()).rstrip(b"=").decode("ascii")
    return f"{arcname},sha256={digest},{len(data)}"


def add_file(files: dict[str, bytes], arcname: str, data: bytes) -> None:
    files[arcname] = data


def build_wheel(build_dir: Path, python_tag: str, version: str, output: Path,
                debuggers: Path) -> Path:
    pyd = build_dir / "pykd.pyd"
    if not pyd.is_file():
        raise SystemExit(f"pykd.pyd not found in {build_dir}")

    tag = f"{python_tag}-{python_tag}-win_amd64"
    minor = python_tag[len("cp"):]
    if f"python{minor}.dll".encode() not in pyd.read_bytes():
        raise SystemExit(f"{pyd} does not look like a CPython {minor} build")

    files: dict[str, bytes] = {}
    add_file(files, "pykd/__init__.py",
             (REPO_ROOT / "packaging" / "pykd" / "__init__.py").read_bytes())
    add_file(files, "pykd/pykd.pyd", pyd.read_bytes())

    for name in BUILD_DLLS:
        source = build_dir / name
        if not source.is_file():
            raise SystemExit(f"required runtime DLL not found: {source}")
        add_file(files, f"pykd/{name}", source.read_bytes())

    for name in DEBUGGER_DLLS:
        source = debuggers / name
        if not source.is_file():
            raise SystemExit(f"debugger DLL not found: {source}")
        add_file(files, f"pykd/{name}", source.read_bytes())

    dist_info = f"pykd4-{version}.dist-info"
    metadata = "\n".join([
        "Metadata-Version: 2.1",
        "Name: pykd4",
        f"Version: {version}",
        "Summary: Modern reimplementation of the pykd API (WinDbg Python API)",
        "Home-page: https://gitflic.ru/project/ussrhero/pykd4",
        "Requires-Python: >=3.14",
        "Programming Language :: Python :: 3",
        "Programming Language :: C++",
        "Operating System :: Microsoft :: Windows",
        "Description-Content-Type: text/plain; charset=UTF-8",
        "",
    ]).encode("utf-8")
    wheel = "\n".join([
        "Wheel-Version: 1.0",
        "Generator: pykd4-wheel-builder",
        "Root-Is-Purelib: false",
        f"Tag: {tag}",
        "",
    ]).encode("utf-8")
    top_level = b"pykd\n"

    add_file(files, f"{dist_info}/METADATA", metadata)
    add_file(files, f"{dist_info}/WHEEL", wheel)
    add_file(files, f"{dist_info}/top_level.txt", top_level)

    record = [record_line(name, data) for name, data in files.items()]
    record.append(f"{dist_info}/RECORD,,")
    add_file(files, f"{dist_info}/RECORD", ("\n".join(record) + "\n").encode("utf-8"))

    output.mkdir(parents=True, exist_ok=True)
    wheel_path = output / f"pykd4-{version}-{tag}.whl"
    with zipfile.ZipFile(wheel_path, "w", zipfile.ZIP_DEFLATED) as archive:
        for name, data in files.items():
            archive.writestr(name, data)
    return wheel_path


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build-dir", required=True, type=Path,
                        help="directory containing pykd.pyd (e.g. build/py314/Release)")
    parser.add_argument("--python-tag", required=True,
                        help="CPython tag: cp314 or cp315")
    parser.add_argument("--version", default=None, help="wheel version (default: CMake project version)")
    parser.add_argument("--output", default=str(REPO_ROOT / "build" / "dist"), type=Path)
    parser.add_argument("--debuggers", default=str(DEFAULT_DEBUGGERS), type=Path,
                        help="Debuggers x64 directory (dbgeng.dll and friends)")
    args = parser.parse_args()

    if not re.fullmatch(r"cp31[45]", args.python_tag):
        parser.error("--python-tag must be cp314 or cp315")

    version = args.version or project_version()
    wheel = build_wheel(args.build_dir, args.python_tag, version, args.output, args.debuggers)
    print(wheel)
    return 0


if __name__ == "__main__":
    sys.exit(main())
