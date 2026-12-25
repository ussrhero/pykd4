"""Tests for pykd memory write, pointer and VA functions (batch 9a/9b)."""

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


def test_write_and_load_arrays(targetapp_module):
    offset = targetapp_module.offset("ucharArrayPlace")
    pykd.writeBytes(offset, [1, 2, 3, 4, 5])
    assert pykd.loadBytes(offset, 5) == [1, 2, 3, 4, 5]

    pykd.writeWords(offset, [10, 20, 30])
    assert pykd.loadWords(offset, 3) == [10, 20, 30]

    pykd.writeDWords(offset, [100, 200])
    assert pykd.loadDWords(offset, 2) == [100, 200]

    pykd.writeQWords(offset, [2**40, 2**50])
    assert pykd.loadQWords(offset, 2) == [2**40, 2**50]

    pykd.writeSignBytes(offset, [-1, -2, 3])
    assert pykd.loadSignBytes(offset, 3) == [-1, -2, 3]

    pykd.writeFloats(offset, [1.5, -2.5])
    assert pykd.loadFloats(offset, 2) == [1.5, -2.5]

    pykd.writeDoubles(offset, [1.25, 2.5])
    assert pykd.loadDoubles(offset, 2) == [1.25, 2.5]


def test_write_strings(targetapp_module):
    offset = targetapp_module.offset("charArrayPlace")
    pykd.writeCStr(offset, "pykd4")
    assert pykd.loadCStr(offset) == "pykd4"

    pointer = targetapp_module.offset("helloStr")
    original = pykd.loadBytes(pointer, 6)
    pykd.writeCStr(pointer, "Hi")
    assert pykd.loadCStr(pointer) == "Hi"
    pykd.writeBytes(pointer, original)


def test_set_values(targetapp_module):
    offset = targetapp_module.offset("ucharArrayPlace")

    pykd.setByte(offset, 0xAB)
    assert pykd.loadBytes(offset, 1) == [0xAB]
    pykd.setWord(offset, 0x1234)
    assert pykd.loadWords(offset, 1) == [0x1234]
    pykd.setDWord(offset, 0x12345678)
    assert pykd.loadDWords(offset, 1) == [0x12345678]
    pykd.setQWord(offset, 0x123456789A)
    assert pykd.loadQWords(offset, 1) == [0x123456789A]
    pykd.setSignByte(offset, -5)
    assert pykd.loadSignBytes(offset, 1) == [-5]
    pykd.setFloat(offset, 3.5)
    assert pykd.loadFloats(offset, 1) == [3.5]
    pykd.setDouble(offset, -7.25)
    assert pykd.loadDoubles(offset, 1) == [-7.25]


def test_pointers(targetapp_module):
    assert pykd.ptrSize() == 8

    offset = targetapp_module.offset("ucharArray")
    assert pykd.ptrByte(offset) == 0
    assert pykd.ptrWord(targetapp_module.offset("ushortArray")) == 0
    assert pykd.ptrDWord(targetapp_module.offset("ulongArray")) == 0
    assert pykd.ptrQWord(targetapp_module.offset("ulonglongArray")) == 0

    value = 0x1122334455667788
    storage = targetapp_module.offset("ulonglongArrayPlace")
    pykd.writeQWords(storage, [value])
    assert pykd.ptrQWord(storage) == value
    assert pykd.ptrMWord(storage) == value

    pykd.writeQWords(storage, [0xFFFFFFFFFFFFFFFF])
    assert pykd.ptrSignQWord(storage) == -1
    assert pykd.ptrSignMWord(storage) == -1

    pykd.setPtr(storage, 0x1234)
    assert pykd.ptrPtr(storage) == 0x1234


def test_write_wide_string(targetapp_module):
    offset = targetapp_module.offset("helloWStr")
    original = pykd.loadBytes(offset, 12)
    try:
        pykd.writeWStr(offset, "Hi")
        assert pykd.loadWStr(offset) == "Hi"
    finally:
        pykd.writeBytes(offset, original)


def test_va_attributes(targetapp_module):
    base = targetapp_module.begin()
    assert pykd.isValid(base) is True
    assert pykd.isVaRegionValid(base, 16) is True

    protect, state, memory_type = pykd.getVaAttributes(base)
    assert protect == pykd.getVaProtect(base)
    assert state == pykd.getVaState(base)
    assert memory_type == pykd.getVaType(base)
    assert type(protect) is pykd.memoryProtect
    assert type(state) is pykd.memoryState
    assert type(memory_type) is pykd.memoryType
    assert type(pykd.getVaProtect(base)) is pykd.memoryProtect
    assert type(pykd.getVaState(base)) is pykd.memoryState
    assert type(pykd.getVaType(base)) is pykd.memoryType
    assert protect > 0

    region_offset, region_length = pykd.findMemoryRegion(base)
    assert region_offset == base
    assert region_length > 0


def test_search_memory(targetapp_module):
    base = targetapp_module.begin()
    size = targetapp_module.size()
    pattern = pykd.loadBytes(targetapp_module.offset("helloStr"), 6)

    found = pykd.searchMemory(base, size, pattern)
    assert found != 0
    assert pykd.loadBytes(found, 6) == pattern


def test_search_memory_string_pattern(targetapp_module):
    base = targetapp_module.begin()
    size = targetapp_module.size()
    pattern = list(b"Hello")

    found = pykd.searchMemory(base, size, "Hello")
    assert found != 0
    assert found == pykd.searchMemory(base, size, pattern)
    assert pykd.loadBytes(found, len(pattern)) == pattern
