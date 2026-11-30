#!/usr/bin/env python3
"""Run the legacy pykd suite module by module and record the outcome.

Two modes:

* baseline (``--reference``): the legacy modules are executed against the pykd
  installed in the given interpreter (a Python 3.9 venv with pykd 0.3.4.15);
* pykd4: the same modules are executed against our build.

Each module runs in its own process with a timeout, the target app is killed
between runs, and the last unittest summary is parsed. Results go to JSON so a
later run can be compared against the baseline ("no worse than the reference").

Usage:

    py -3.9 tools/legacy_baseline.py --reference --python build/legacy-ref/venv/Scripts/python.exe \
        --modules basetest,memtest --output .scratch/legacy-baseline.json
"""

from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[1]
LEGACY_DIR = REPO_ROOT / "tests" / "legacy"
DEFAULT_TARGETAPP = REPO_ROOT / "build" / "py314" / "Release" / "targetapp.exe"

SUMMARY_RE = re.compile(r"^Ran (\d+) tests? in .*$", re.MULTILINE)
TEST_CASE_RE = re.compile(r"^class\s+\w+\s*\(\s*unittest\.TestCase\s*\)", re.MULTILINE)


def discover_modules() -> list[str]:
    modules = []
    for path in sorted(LEGACY_DIR.glob("*.py")):
        text = path.read_text(encoding="utf-8", errors="ignore")
        if TEST_CASE_RE.search(text):
            modules.append(path.stem)
    return modules


def _kill_targets() -> None:
    subprocess.run(
        ["taskkill", "/IM", "targetapp.exe", "/F"],
        capture_output=True,
        check=False,
    )


def run_module(python: str, module: str, targetapp: Path, timeout: float, reference: bool) -> dict:
    cmd = [
        python,
        str(REPO_ROOT / "tools" / "run_legacy.py"),
        "--module",
        module,
        "--targetapp",
        str(targetapp),
    ]
    if reference:
        cmd.append("--reference")

    try:
        completed = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout)
        output = (completed.stdout or "") + (completed.stderr or "")
        returncode = completed.returncode
    except subprocess.TimeoutExpired as timeout_error:
        output = (timeout_error.stdout or b"").decode(errors="replace") if isinstance(
            timeout_error.stdout, bytes
        ) else (timeout_error.stdout or "")
        output += (timeout_error.stderr or b"").decode(errors="replace") if isinstance(
            timeout_error.stderr, bytes
        ) else (timeout_error.stderr or "")
        return {"module": module, "status": "TIMEOUT", "output": output[-8000:]}
    finally:
        _kill_targets()

    ran = SUMMARY_RE.search(output)
    passed = re.search(r"^OK\b", output, re.MULTILINE) is not None
    failed = "FAILED (" in output
    if passed:
        status = "OK"
    elif failed:
        status = "FAILED"
    elif returncode == 0:
        status = "OK"
    else:
        status = "ERROR"

    return {
        "module": module,
        "status": status,
        "returncode": returncode,
        "tests": int(ran.group(1)) if ran else None,
        "output": output[-8000:],
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--python", default=sys.executable, help="interpreter that runs run_legacy.py")
    parser.add_argument(
        "--modules",
        default="all",
        help="comma-separated module names or 'all'",
    )
    parser.add_argument("--targetapp", default=str(DEFAULT_TARGETAPP))
    parser.add_argument("--timeout", type=float, default=120.0, help="seconds per module")
    parser.add_argument("--output", default=".scratch/legacy-results.json")
    parser.add_argument("--reference", action="store_true", help="baseline against installed pykd")
    args = parser.parse_args(argv)

    modules = discover_modules() if args.modules == "all" else [
        name.strip() for name in args.modules.split(",") if name.strip()
    ]
    targetapp = Path(args.targetapp)
    if not targetapp.is_file():
        raise SystemExit(f"targetapp.exe not found at {targetapp}")

    results = []
    for module in modules:
        result = run_module(args.python, module, targetapp, args.timeout, args.reference)
        results.append(result)
        tests = result.get("tests")
        suffix = f"{tests} tests" if tests is not None else "no summary"
        print(f"{module:22} {result['status']:8} {suffix}", flush=True)

    output = Path(args.output)
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(json.dumps(results, indent=2, ensure_ascii=False), encoding="utf-8")
    print(f"\nwritten: {output}")

    return 0 if all(result["status"] == "OK" for result in results) else 1


if __name__ == "__main__":
    sys.exit(main())
