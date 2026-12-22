"""Tests for pykd symbol/source functions (batch 4)."""

import os

import pytest

import pykd


@pytest.fixture(scope="module")
def targetapp_module(targetapp_exe):
    try:
        pykd.initialize()
    except pykd.DbgException:
        pass

    pykd.startProcess(str(targetapp_exe))
    pykd.go()
    module = pykd.module("targetapp")
    module.reload()
    try:
        yield module
    finally:
        try:
            pykd.killProcess()
        except Exception:  # noqa: BLE001 - cleanup best effort
            pass


def test_find_symbol(targetapp_module):
    address = targetapp_module.offset("helloStr")
    assert pykd.findSymbol(address) == "targetapp!helloStr"
    assert pykd.findSymbol(address, False) == "targetapp!helloStr"
    assert pykd.findSymbolAndDisp(address) == ("targetapp", "helloStr", 0)


def test_find_symbol_with_displacement(targetapp_module):
    address = targetapp_module.offset("helloStr") + 2
    name = pykd.findSymbol(address)
    assert name.startswith("targetapp!helloStr+")
    module_name, symbol_name, displacement = pykd.findSymbolAndDisp(address)
    assert module_name == "targetapp"
    assert symbol_name == "helloStr"
    assert displacement == 2


def test_get_offset_and_sizeof(targetapp_module):
    assert pykd.getOffset("targetapp!helloStr") == targetapp_module.offset("helloStr")
    assert pykd.sizeof("targetapp!helloStr") == 6


def test_symbol_paths_are_set(targetapp_module):
    assert pykd.getSymbolPath()
    assert pykd.getExtensionSearchPath()


def test_remove_ext_by_path_reaches_engine(targetapp_module):
    with pytest.raises(pykd.DbgException):
        pykd.removeExt("pykd4_missing_extension")


def test_source_path_roundtrip(targetapp_module):
    original = pykd.getSrcPath()
    try:
        pykd.setSrcPath(r"C:\pykd4_src_path")
        assert "pykd4_src_path" in pykd.getSrcPath().lower()

        pykd.appendSrcPath(r"C:\pykd4_src_path2")
        assert "pykd4_src_path2" in pykd.getSrcPath().lower()
    finally:
        pykd.setSrcPath(original)


def test_source_file_and_line(targetapp_module):
    source_file = pykd.getSourceFile()
    assert source_file.lower().endswith("targetapp.cpp")
    assert os.path.isfile(source_file)

    file_name, line, displacement = pykd.getSourceLine()
    assert file_name.lower().endswith("targetapp.cpp")
    assert line > 0


def test_synthetic_symbol(targetapp_module):
    address = targetapp_module.offset("helloStr") + 0x100
    symbol = pykd.addSyntheticSymbol(address, 4, "pykd4_synthetic")
    try:
        assert symbol.moduleBase > 0
        assert symbol.symbolId > 0
    finally:
        pykd.removeSyntheticSymbol(symbol)


@pytest.mark.skip(
    reason="synthetic modules are disabled in kdlibcpp 1.3.6: dbgeng 28000 E_INVALIDARG regression"
)
def test_synthetic_module(targetapp_module):
    base = 0x7FF000000000
    pykd.addSyntheticModule(base, 0x1000, "pykd4_synthetic_module", r"C:\pykd4_synthetic.exe")
    try:
        names = [module.name() for module in pykd.getModulesList()]
        assert "pykd4_synthetic_module" in names
    finally:
        pykd.removeSyntheticModule(base)
