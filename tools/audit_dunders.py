"""Audit special (dunder) methods per pykd class against the reference pymod.cpp."""

import collections
import glob
import re

REFERENCE = r"C:\Users\ALEX\source\repos\pykd\pykd\pymod.cpp"

REF_CLASS_RE = re.compile(r'\(\s*"([A-Za-z_][A-Za-z0-9_]*)"')
OUR_CLASS_RE = re.compile(r'py::class_<[^;]{0,500}?>\s*\(\s*m\s*,\s*"([A-Za-z_][A-Za-z0-9_]*)"',
                          re.S)
DEF_RE = re.compile(r'\.def\s*\(\s*"(__[A-Za-z0-9_]+__)"')
BASES_RE = re.compile(r"bases<\s*(?:kdlib::)?NumConvertable")

# Python 2-only protocol names: pykd4 targets Python 3 only.
PY2_ONLY = {"__div__", "__rdiv__", "__long__", "__hex__", "__nonzero__", "__iszero__"}


def parse_reference(text):
    chunks = text.split("python::class_<")[1:]
    result = collections.OrderedDict()
    for chunk in chunks:
        match = REF_CLASS_RE.search(chunk[:400])
        if not match:
            continue
        name = match.group(1)
        entry = result.setdefault(name, {"dunders": set(), "numeric_base": False})
        entry["dunders"].update(DEF_RE.findall(chunk))
        if BASES_RE.search(chunk[:600]):
            entry["numeric_base"] = True
    return result


def parse_ours():
    result = {}
    for filename in glob.glob("src/*.cpp"):
        text = open(filename, encoding="utf-8-sig", errors="replace").read()
        matches = list(OUR_CLASS_RE.finditer(text))
        for index, match in enumerate(matches):
            name = match.group(1)
            start = match.end()
            end = matches[index + 1].start() if index + 1 < len(matches) else len(text)
            block = text[start:end]
            entry = result.setdefault(name, {"dunders": set(), "numeric_base": False})
            entry["dunders"].update(DEF_RE.findall(block))
            if "py::init" in block:
                entry["dunders"].add("__init__")
            if BASES_RE.search(block[:400]) or "addNumVariantDunders" in block:
                entry["numeric_base"] = True
    return result


def main():
    reference = parse_reference(open(REFERENCE, encoding="utf-8-sig",
                                     errors="replace").read())
    ours = parse_ours()

    print(f"reference classes: {len(reference)}, ours: {len(ours)}\n")

    for name in sorted(reference):
        ref = reference[name]
        own = ours.get(name, {"dunders": set(), "numeric_base": False})
        missing = sorted((ref["dunders"] - own["dunders"]) - PY2_ONLY)
        if ref["numeric_base"] and not own["numeric_base"]:
            missing.append("<numVariant base>")
        if missing:
            print(f"{name:<26} missing: {', '.join(missing)}")

    print("\nreference special methods by class:")
    for name in sorted(reference):
        if reference[name]["dunders"]:
            print(f"  {name:<26} {', '.join(sorted(reference[name]['dunders']))}")


if __name__ == "__main__":
    main()
