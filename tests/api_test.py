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

# kdlibcpp 1.3.6 disabled the synthetic-module API because dbgeng 28000
# regressed it to E_INVALIDARG. pykd4 does not expose methods that can only
# fail with "Not Implemented".
REMOVED_UNSUPPORTED_FUNCTIONS = frozenset({
    "addSyntheticModule",
    "removeSyntheticModule",
})


def test_module_version():
    assert pykd.__version__ == "4.0.4"


def test_module_legacy_attributes():
    import sys

    assert pykd.version == pykd.__version__
    assert pykd.sys is sys


def test_reference_parameter_names_restored():
    assert "getLocal(arg1:" in pykd.getLocal.__doc__
    assert "getTypeInfoProviderFromPdb(filePath:" in pykd.getTypeInfoProviderFromPdb.__doc__
    assert "baseOffset:" in pykd.getTypeInfoProviderFromPdb.__doc__
    assert "offset(self: " in pykd.module.offset.__doc__
    assert ", arg2: str)" in pykd.module.offset.__doc__
    assert "writeSignWords(offset:" in pykd.writeSignWords.__doc__
    assert "arg2" in pykd.module.__init__.__doc__
    assert "arg2" in pykd.typeInfo.__init__.__doc__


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
    missing = sorted(
        name for name in API["functions"]
        if name not in REMOVED_UNSUPPORTED_FUNCTIONS and not hasattr(pykd, name)
    )
    assert not missing, f"missing module functions: {missing}"


def test_removed_unsupported_functions_are_not_exposed():
    assert REMOVED_UNSUPPORTED_FUNCTIONS <= API["functions"].keys()
    exposed = sorted(name for name in REMOVED_UNSUPPORTED_FUNCTIONS if hasattr(pykd, name))
    assert not exposed, f"unsupported functions still exposed: {exposed}"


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



def test_enum_member_behavior_matches_reference():
    value = pykd.CPUType.AMD64
    assert isinstance(value, int)
    assert type(value) is pykd.CPUType
    assert value.name == "AMD64"
    assert str(value) == "AMD64"
    assert repr(value) == f"{pykd.CPUType.__module__}.CPUType.AMD64"
    assert pykd.CPUType.names["AMD64"] is value
    assert pykd.CPUType.values[1] is value
    assert [c.__name__ for c in pykd.CPUType.__mro__] == [
        "CPUType", "enum", "int", "object",
    ]


def test_enum_aliases_remain_distinct_named_objects():
    small = pykd.dumpType.Small
    kernel_small = pykd.dumpType.KernelSmall
    assert small == kernel_small
    assert small is not kernel_small
    assert small.name == "Small"
    assert kernel_small.name == "KernelSmall"
    assert str(small) == "Small"
    assert str(kernel_small) == "KernelSmall"
    assert pykd.dumpType.values[1024] is kernel_small


def test_enum_unnamed_constructor_matches_reference():
    value = pykd.CPUType()
    assert type(value) is pykd.CPUType
    assert int(value) == 0
    assert value == pykd.CPUType.I386
    assert value is not pykd.CPUType.I386
    assert not hasattr(value, "name")
    assert str(value) == f"{pykd.CPUType.__module__}.CPUType(0)"
    assert repr(value) == str(value)
