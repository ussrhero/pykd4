"""Tests for pykd tagged heap, managed heap, FixedFileInfo and typedVarIterator
(batch 10)."""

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


def test_fixed_file_info(targetapp_module):
    kernel32 = pykd.module("kernel32")
    info = kernel32.getFixedFileInfo()
    assert info.Signature == 0xFEEF04BD
    assert info.FileType > 0
    assert isinstance(info.FileVersionMS, int)
    assert isinstance(info.ProductVersionLS, int)


def test_fixed_file_info_without_version_resource(targetapp_module):
    # targetapp.exe has no VERSIONINFO resource.
    with pytest.raises(pykd.DbgException):
        targetapp_module.getFixedFileInfo()


def test_managed_heap_requires_clr(targetapp_module):
    heap = pykd.targetProcess.getCurrent().getManagedHeap()
    assert hasattr(heap, "entries")
    # Enumerating a managed heap without a loaded CLR fails in kdlib.
    with pytest.raises(pykd.DbgException):
        heap.entries()


def test_tagged_heap_not_available_in_user_mode(targetapp_module):
    with pytest.raises(pykd.DbgException):
        pykd.enumTagged()


def test_load_tagged_buffer_bad_id(targetapp_module):
    with pytest.raises(ValueError):
        pykd.loadTaggedBuffer("not-a-guid")


def test_typed_var_iterator(targetapp_module):
    first = targetapp_module.typedVar("g_classChild")
    second = targetapp_module.typedVar("helloStr")

    iterator = pykd.typedVarIterator([first, second])
    types = [value.type().name() for value in iterator]
    assert len(types) == 2
    assert types[0] == "classChild"

    with pytest.raises(StopIteration):
        next(iterator)
