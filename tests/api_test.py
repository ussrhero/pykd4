"""Parity tests: the whole reference pykd surface must exist in pykd4.

The inventory in docs/api.json is produced from the installed pykd 0.3.4.15
(tools/dump_api.py). At this stage every name is a stub that raises
NotImplementedError, so the tests check presence and the "not implemented"
contract, not behaviour.

Members inherited from int/object by Boost.Python enums (from_bytes, bit_length,
denominator, ...) are not part of the pykd API and are skipped, exactly like in
tools/gen_stubs.py.
"""

from __future__ import annotations

import json
from pathlib import Path

import pytest

import pykd

API_PATH = Path(__file__).resolve().parents[1] / "docs" / "api.json"
API = json.loads(API_PATH.read_text(encoding="utf-8"))


def test_module_version():
    assert pykd.__version__ == "4.0.0"


# Runtime types that represent real pykd members (see tools/gen_stubs.py).
MEMBER_TYPES = {"function", "property", "typeInfo"}


def _member_names(class_name: str) -> list[str]:
    info = API["classes"][class_name]
    is_enum = "enum" in info["bases"]
    names = []
    for member, member_info in info["members"].items():
        if is_enum:
            if member_info.get("value") is not None:
                names.append(member)
        elif member_info.get("type") in MEMBER_TYPES:
            names.append(member)
    return names


def test_all_functions_exist():
    missing = sorted(name for name in API["functions"] if not hasattr(pykd, name))
    assert not missing, f"missing module functions: {missing}"


def test_all_classes_exist():
    missing = sorted(name for name in API["classes"] if not hasattr(pykd, name))
    assert not missing, f"missing classes: {missing}"


@pytest.mark.parametrize("class_name", sorted(API["classes"]))
def test_class_members_exist(class_name: str):
    cls = getattr(pykd, class_name)
    missing = [name for name in _member_names(class_name) if not hasattr(cls, name)]
    assert not missing, f"{class_name}: missing members {missing}"


def test_enum_constants_match_reference():
    mismatched = []
    for class_name, info in API["classes"].items():
        if "enum" not in info["bases"]:
            continue
        cls = getattr(pykd, class_name)
        for member, member_info in info["members"].items():
            expected = member_info.get("value")
            if expected is None:
                continue
            actual = getattr(cls, member)
            if actual != expected:
                mismatched.append(f"{class_name}.{member}: {actual} != {expected}")
    assert not mismatched, mismatched


@pytest.mark.parametrize("class_name", ("module", "typeInfo", "typedVar"))
def test_numvariant_subclasses(class_name: str):
    cls = getattr(pykd, class_name)
    assert issubclass(cls, pykd.numVariant)
    assert pykd.numVariant in cls.__mro__



def test_class_constructor_stub_raises_not_implemented():
    with pytest.raises(NotImplementedError):
        pykd.CPUType()

