#!/usr/bin/env python3
"""Dump the public API of the installed pykd module.

Usage:
    py -3.9 tools/dump_api.py --json docs/api.json --markdown docs/API.md

Requirements:
    * an interpreter with pykd installed (0.3.4.15 ships cp38/cp39 wheels);
    * the debugger DLL directories on PATH (dbgeng.dll, msdia140.dll), e.g.
      C:\\Program Files (x86)\\Windows Kits\\10\\Debuggers\\x64 and
      C:\\Program Files (x86)\\Windows Kits\\10\\DIA SDK\\bin\\amd64.

The reference pykd is a Boost.Python module, so ``__doc__`` carries both the
Python signature and the C++ signature. Both are parsed here: the Python
signature becomes ``signature``, the human text becomes ``doc``.
"""

from __future__ import annotations

import argparse
import inspect
import json
import platform
import re
import sys

SIGNATURE_RE = re.compile(r"^[\w.]+\(.*?\)\s*->\s*\S+")


def _doc_of(obj: object) -> str:
    try:
        return inspect.getdoc(obj) or ""
    except Exception:  # pragma: no cover - defensive: Boost.Python quirks
        return ""


def _signature(doc: str) -> str:
    for line in doc.splitlines():
        line = line.strip()
        if SIGNATURE_RE.match(line):
            return line.split(" :")[0].rstrip(" :")
    return ""


def _text(doc: str) -> str:
    """Drop the leading signature line and the C++ signature block."""
    parts: list[str] = []
    for line in doc.splitlines():
        line = line.strip()
        if not line:
            continue
        if SIGNATURE_RE.match(line):
            continue
        if line.startswith("C++ signature"):
            break
        parts.append(line)
    return " ".join(parts)


def _describe(obj: object) -> dict:
    doc = _doc_of(obj)
    info = {
        "kind": "method" if callable(obj) else "attribute",
        "type": type(obj).__name__,
        "signature": _signature(doc),
        "doc": _text(doc),
    }
    if not callable(obj):
        # Enum members are int-convertible (Boost.Python enums); other
        # attributes (e.g. pykd.baseTypes.* instances) are not.
        try:
            info["value"] = int(obj)
        except Exception:
            info["value"] = None
    return info


def collect() -> dict:
    import pykd  # noqa: PLC0415 - imported late so --help works without it

    api: dict = {
        "module": "pykd",
        "version": getattr(pykd, "__version__", ""),
        "python": platform.python_version(),
        "functions": {},
        "classes": {},
        "objects": {},
        "errors": {},
    }

    for name in sorted(dir(pykd)):
        if name.startswith("_"):
            continue
        try:
            obj = getattr(pykd, name)
        except Exception as exc:  # pragma: no cover - defensive
            api["errors"][name] = repr(exc)
            continue

        if inspect.isclass(obj):
            members: dict = {}
            for member_name in sorted(dir(obj)):
                if member_name.startswith("_"):
                    continue
                try:
                    members[member_name] = _describe(getattr(obj, member_name))
                except Exception as exc:  # pragma: no cover - defensive
                    members[member_name] = {"error": repr(exc)}
            api["classes"][name] = {
                "bases": [base.__name__ for base in obj.__bases__],
                "doc": _text(_doc_of(obj)),
                "members": members,
            }
        elif callable(obj):
            api["functions"][name] = _describe(obj)
        else:
            api["objects"][name] = {
                "type": type(obj).__name__,
                "repr": repr(obj)[:160],
                "doc": _text(_doc_of(obj)),
            }

    return api


def _escape(text: str) -> str:
    return text.replace("|", "\\|")


def to_markdown(api: dict) -> str:
    lines: list[str] = [
        "# API pykd",
        "",
        f"Сгенерировано `tools/dump_api.py` из установленного **pykd {api['version']}** "
        f"на CPython {api['python']}.",
        "",
        "Источник: `pip install pykd` (колесо `cp39-none-win_amd64`), "
        "эталонный C++ — `pykd/pymod.cpp`.",
        "",
        f"* модульных функций: **{len(api['functions'])}**",
        f"* классов: **{len(api['classes'])}**",
        f"* прочих объектов (константы/enum-значения): **{len(api['objects'])}**",
        "",
    ]

    lines += ["## Функции", "", "| Имя | Сигнатура | Описание |", "|---|---|---|"]
    for name, info in api["functions"].items():
        lines.append(
            f"| `{name}` | `{_escape(info['signature'])}` | {_escape(info['doc'])} |"
        )
    lines.append("")

    lines += ["## Классы", ""]
    for name, info in api["classes"].items():
        bases = ", ".join(f"`{base}`" for base in info["bases"])
        lines.append(f"### `{name}`")
        lines.append("")
        if bases:
            lines.append(f"Базовые типы: {bases}")
            lines.append("")
        if info["doc"]:
            lines.append(info["doc"])
            lines.append("")
        lines += ["| Метод | Сигнатура | Описание |", "|---|---|---|"]
        for member, member_info in info["members"].items():
            if "error" in member_info:
                lines.append(f"| `{member}` | — | ошибка: {_escape(member_info['error'])} |")
                continue
            lines.append(
                f"| `{member}` | `{_escape(member_info['signature'])}` | "
                f"{_escape(member_info['doc'])} |"
            )
        lines.append("")

    lines += ["## Прочие объекты", "", "| Имя | Тип | Значение |", "|---|---|---|"]
    for name, info in api["objects"].items():
        lines.append(f"| `{name}` | `{info['type']}` | `{_escape(info['repr'])}` |")
    lines.append("")

    if api["errors"]:
        lines += ["## Ошибки при снятии", ""]
        for name, error in api["errors"].items():
            lines.append(f"* `{name}`: {error}")
        lines.append("")

    return "\n".join(lines)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Dump the installed pykd API")
    parser.add_argument("--json", type=str, help="write machine-readable inventory here")
    parser.add_argument("--markdown", type=str, help="write a Markdown inventory here")
    args = parser.parse_args(argv)

    api = collect()

    if args.json:
        with open(args.json, "w", encoding="utf-8") as file:
            json.dump(api, file, ensure_ascii=False, indent=2)
            file.write("\n")

    if args.markdown:
        with open(args.markdown, "w", encoding="utf-8") as file:
            file.write(to_markdown(api))

    print(
        f"pykd {api['version']} on CPython {api['python']}: "
        f"{len(api['functions'])} functions, {len(api['classes'])} classes, "
        f"{len(api['objects'])} objects, {len(api['errors'])} errors"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
