"""Build pykd4 wheels for a given built pykd.pyd.

The wheel installs the ``pykd`` package with the extension module, the
debugger/DIA DLLs shipped by the kdlibcpp vcpkg package, the pykd-ext
bootstrapper (``pykd.dll``) and the ``pykd.windbg`` installer module. The
layout follows the reference pykd wheel: debugger DLLs live next to pykd.pyd.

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
DEFAULT_PYKD_EXT_LICENSE = REPO_ROOT / "external" / "pykd-ext" / "LICENSE"

# Debugger engine/DIA DLLs shipped by the kdlibcpp vcpkg package (1.3.4+
# installs its pinned bin/x64 payload into <triplet>/bin).
DEBUGGER_DLLS = (
    "dbgeng.dll",
    "dbghelp.dll",
    "DbgModel.dll",
    "symsrv.dll",
    "srcsrv.dll",
    "msdia140.dll",
    "msdia140_alt.dll",
)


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


def default_pykd_ext_license() -> Path | None:
    """LICENSE of the pykd-ext submodule the bootstrapper is built from."""
    return DEFAULT_PYKD_EXT_LICENSE if DEFAULT_PYKD_EXT_LICENSE.is_file() else None


def build_wheel(build_dir: Path, python_tag: str, version: str, output: Path,
                debuggers: Path, pykd_ext: Path, pykd_ext_license: Path | None) -> Path:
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

    for name in DEBUGGER_DLLS:
        source = debuggers / name
        if not source.is_file():
            raise SystemExit(f"kdlibcpp debugger DLL not found: {source}")
        add_file(files, f"pykd/{name}", source.read_bytes())

    if not pykd_ext.is_file():
        raise SystemExit(
            f"pykd-ext bootstrapper not found: {pykd_ext}\n"
            "Build pykd4 (it builds pykd.dll from the external/pykd-ext submodule) "
            "or pass --pykd-ext.")
    add_file(files, "pykd/pykd.dll", pykd_ext.read_bytes())
    add_file(files, "pykd/windbg.py",
             (REPO_ROOT / "packaging" / "pykd" / "windbg.py").read_bytes())
    if pykd_ext_license is not None:
        if not pykd_ext_license.is_file():
            raise SystemExit(f"pykd-ext license not found: {pykd_ext_license}")
        add_file(files, "pykd/LICENSE.pykd-ext.txt", pykd_ext_license.read_bytes())

    readme = (REPO_ROOT / "README.md").read_text(encoding="utf-8").strip()
    dist_info = f"pykd4-{version}.dist-info"
    metadata = "\n".join([
        "Metadata-Version: 2.1",
        "Name: pykd4",
        f"Version: {version}",
        "Summary: Modern reimplementation of the pykd API (WinDbg Python API)",
        "License: MIT",
        "Keywords: windbg, pykd, debugger, reverse-engineering, kernel-debugging, dump-analysis, mcp, model-context-protocol",
        "Project-URL: Homepage, https://gitflic.ru/project/ussrhero/pykd4",
        "Project-URL: Source, https://gitflic.ru/project/ussrhero/pykd4",
        "Project-URL: Issues, https://gitflic.ru/project/ussrhero/pykd4/issue",
        "Project-URL: Documentation, https://gitflic.ru/project/ussrhero/pykd4/blob?file=docs%2FAPI.md",
        "Requires-Python: >=3.14",
        "Classifier: License :: OSI Approved :: MIT License",
        "Classifier: Programming Language :: Python :: 3",
        "Classifier: Programming Language :: Python :: 3.14",
        "Classifier: Programming Language :: Python :: 3.15",
        "Classifier: Programming Language :: C++",
        "Classifier: Operating System :: Microsoft :: Windows",
        "Description-Content-Type: text/markdown; charset=UTF-8",
        "",
        readme,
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
    parser.add_argument("--debuggers", default=None, type=Path,
                        help="kdlibcpp package bin directory with debugger/DIA DLLs "
                             "(default: <build-dir>/../vcpkg_installed/x64-windows/bin)")
    parser.add_argument("--pykd-ext", default=None, type=Path,
                        help="pykd-ext bootstrapper DLL (default: pykd.dll in --build-dir)")
    parser.add_argument("--pykd-ext-license", default=None, type=Path,
                        help="pykd-ext license file (default: external/pykd-ext/LICENSE)")
    args = parser.parse_args()

    if not re.fullmatch(r"cp31[45]", args.python_tag):
        parser.error("--python-tag must be cp314 or cp315")

    pykd_ext = args.pykd_ext if args.pykd_ext is not None else args.build_dir / "pykd.dll"
    debuggers = args.debuggers
    if debuggers is None:
        debuggers = (args.build_dir.parent / "vcpkg_installed"
                     / "x64-windows" / "bin")
    pykd_ext_license = args.pykd_ext_license
    if pykd_ext_license is None:
        pykd_ext_license = default_pykd_ext_license()
    version = args.version or project_version()
    wheel = build_wheel(args.build_dir, args.python_tag, version, args.output,
                        debuggers, pykd_ext, pykd_ext_license)
    print(wheel)
    return 0


if __name__ == "__main__":
    sys.exit(main())
