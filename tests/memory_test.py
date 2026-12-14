"""Tests for the pykd memory access functions on a live targetapp process.

Expected values mirror the reference legacy suite (tests/legacy/memtest.py):
the same targetapp globals are read, so the numbers are known.
"""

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


def test_load_chars(targetapp_module):
    assert pykd.loadChars(targetapp_module.helloStr, 5) == "Hello"


def test_load_wchars(targetapp_module):
    assert pykd.loadWChars(targetapp_module.helloWStr, 5) == "Hello"


def test_load_cstr(targetapp_module):
    assert pykd.loadCStr(targetapp_module.helloStr) == "Hello"
    assert pykd.loadWStr(targetapp_module.helloWStr) == "Hello"


def test_load_bytes(targetapp_module):
    assert pykd.loadBytes(targetapp_module.ucharArray, 5) == [0, 10, 0x78, 128, 0xFF]


def test_load_words(targetapp_module):
    assert pykd.loadWords(targetapp_module.ushortArray, 5) == [0, 10, 0xFF, 0x8000, 0xFFFF]


def test_load_dwords(targetapp_module):
    assert pykd.loadDWords(targetapp_module.ulongArray, 5) == [
        0,
        0xFF,
        0x8000,
        0x80000000,
        0xFFFFFFFF,
    ]


def test_load_qwords(targetapp_module):
    assert pykd.loadQWords(targetapp_module.ulonglongArray, 5) == [
        0,
        0xFF,
        0xFFFFFFFF,
        0x8000000000000000,
        0xFFFFFFFFFFFFFFFF,
    ]


def test_load_signed_bytes(targetapp_module):
    assert pykd.loadSignBytes(targetapp_module.ucharArray, 5) == [0, 10, 0x78, -128, -1]


def test_load_signed_words(targetapp_module):
    assert pykd.loadSignWords(targetapp_module.ushortArray, 5) == [0, 10, 255, -32768, -1]


def test_load_signed_dwords(targetapp_module):
    assert pykd.loadSignDWords(targetapp_module.ulongArray, 5) == [
        0,
        255,
        32768,
        -2147483648,
        -1,
    ]


def test_load_signed_qwords(targetapp_module):
    assert pykd.loadSignQWords(targetapp_module.ulonglongArray, 5) == [
        0,
        255,
        4294967295,
        -9223372036854775808,
        -1,
    ]


def test_load_floats_and_doubles(targetapp_module):
    assert len(pykd.loadFloats(targetapp_module.floatArray, 5)) == 5
    assert len(pykd.loadDoubles(targetapp_module.doubleArray, 5)) == 5


def test_load_pointer_array(targetapp_module):
    assert len(pykd.loadPtrs(targetapp_module.arrIntMatrixPtrs, 3)) == 3


def test_load_pointer_list(targetapp_module):
    assert len(pykd.loadPtrList(targetapp_module.g_listHead)) == 5


def test_compare_memory(targetapp_module):
    assert pykd.compareMemory(targetapp_module.helloStr, targetapp_module.helloStr, 5) is True
    assert pykd.compareMemory(targetapp_module.helloStr, targetapp_module.helloWStr, 5) is False


def test_invalid_address_raises_memory_exception(targetapp_module):
    with pytest.raises(pykd.MemoryException):
        pykd.loadSignBytes(0xDEADBEEF, 5)


def test_addr64(targetapp_module):
    assert isinstance(pykd.addr64(0x1234), int)
