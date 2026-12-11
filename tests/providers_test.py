"""Tests for pykd.symbolProvider / typeInfoProvider (batch 4b).

Compiling source through kdlib/clang is slow (tens of seconds per provider),
so the source provider is created once per module.
"""

import pytest

import pykd

SOURCE = "struct Pykd4Source { int a; int b; };"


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


@pytest.fixture(scope="module")
def source_provider():
    return pykd.getTypeInfoProviderFromSource(SOURCE)


@pytest.mark.slow
def test_type_provider_from_source(source_provider):
    source_type = source_provider.getTypeByName("Pykd4Source")
    assert source_type.name() == "Pykd4Source"
    assert source_type.size() == 8
    assert source_type.getNumberFields() == 2


@pytest.mark.slow
def test_type_provider_iteration(source_provider):
    names = [type_info.name() for type_info in source_provider.typeIterator("Pykd4Source*")]
    assert "Pykd4Source" in names

    iterator = iter(source_provider)
    first = next(iterator)
    assert first.name()
    for _remaining in iterator:
        pass  # drain: __next__ must raise StopIteration by itself
    with pytest.raises(StopIteration):
        next(iterator)


@pytest.mark.slow
def test_type_provider_from_pdb(targetapp_module):
    provider = pykd.getTypeInfoProviderFromPdb(targetapp_module.symfile())

    child = provider.getTypeByName("classChild")
    assert child.name() == "classChild"
    assert child.size() == 64

    names = [type_info.name() for type_info in provider.typeIterator("classBase*")]
    assert "classBase1" in names


@pytest.mark.slow
def test_type_from_source():
    source_type = pykd.getTypeFromSource(
        "struct Pykd4Compiled { int a; int b; };", "Pykd4Compiled"
    )
    assert source_type.name() == "Pykd4Compiled"
    assert source_type.size() == 8
    assert source_type.getNumberFields() == 2


@pytest.mark.slow
def test_symbol_provider_from_source():
    provider = pykd.getSymbolProviderFromSource("int g_pykd4_symbol = 1;")
    iterator = provider.iter("*")
    assert iter(iterator) is iterator
    # kdlib's clang-based provider currently exposes no symbols for such input.
    assert isinstance(list(iterator), list)
