"""Tests for pykd.module on a live targetapp process.

The session fixture starts tests/targetapp (built next to pykd.pyd) and lets
the target hit its initial __debugbreak; module symbols come from targetapp.pdb
through DIA, so msdia140.dll must be next to pykd.pyd (the build copies it).
"""

import pytest

import pykd


@pytest.fixture(scope="module")
def debuggee(targetapp_exe):
    try:
        pykd.initialize()
    except pykd.DbgException:
        pass  # an engine may already be initialized by another test module

    pykd.startProcess(str(targetapp_exe))
    pykd.go()
    try:
        yield
    finally:
        try:
            pykd.killProcess()
        except Exception:  # noqa: BLE001 - cleanup best effort
            pass


@pytest.fixture(scope="module")
def targetapp_module(debuggee):
    module = pykd.module("targetapp")
    module.reload()
    return module


def test_module_by_name(targetapp_module):
    assert targetapp_module.name() == "targetapp"


def test_module_address_range(targetapp_module):
    assert 0 < targetapp_module.begin() < targetapp_module.end()
    assert targetapp_module.size() == targetapp_module.end() - targetapp_module.begin()


def test_module_by_offset(targetapp_module):
    same = pykd.module(targetapp_module.begin())
    assert same.name() == targetapp_module.name()


def test_module_image(targetapp_module):
    assert targetapp_module.image().lower().endswith(".exe")


def test_module_symbol_file(targetapp_module):
    assert targetapp_module.symfile().lower().endswith(".pdb")


def test_module_symbol_lookup(targetapp_module):
    assert targetapp_module.offset("helloStr") > targetapp_module.begin()
    assert targetapp_module.hasSymbol("helloStr") is True
    assert "helloStr" in targetapp_module
    assert targetapp_module.helloStr == targetapp_module.offset("helloStr")


def test_module_find_symbol(targetapp_module):
    address = targetapp_module.offset("helloStr")
    assert targetapp_module.findSymbol(address) == "helloStr"
    name, displacement = targetapp_module.findSymbolAndDisp(address)
    assert name == "helloStr"
    assert displacement == 0


def test_module_enumeration(targetapp_module):
    symbols = targetapp_module.enumSymbols("hello*")
    names = [name for name, _offset in symbols]
    assert "helloStr" in names

    types = targetapp_module.enumTypes("*")
    assert types
    assert "classChild" in types


def test_module_enumeration_deduplicates_pairs(targetapp_module):
    symbols = targetapp_module.enumSymbols("hello*Str")
    assert len(symbols) == 2
    assert len(symbols) == len(set(symbols))


def test_module_type_attribute_and_item(targetapp_module):
    assert targetapp_module["classChild"].name() == "classChild"
    assert targetapp_module.classChild.name() == "classChild"


def test_module_str(targetapp_module):
    text = str(targetapp_module)
    assert "Module: targetapp" in text
    assert "Image:" in text


def test_module_type_and_typed_var(targetapp_module):
    assert targetapp_module.type("classChild").name() == "classChild"
    var = targetapp_module.typedVar("g_classChild")
    assert var.type().name() == "classChild"
    by_address = targetapp_module.typedVar(var.getAddress())
    assert by_address.type().name() == "classChild"


def test_module_inherits_numvariant(targetapp_module):
    assert isinstance(targetapp_module, pykd.numVariant)
    assert int(targetapp_module) == targetapp_module.begin()
    assert targetapp_module + 0x10 == targetapp_module.begin() + 0x10
