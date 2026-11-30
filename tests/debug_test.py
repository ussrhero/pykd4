"""Tests for the first ported pieces: exceptions and debugger start functions.

Both startProcess and loadDump go through kdlib, which initializes the debug
engine lazily (kdlib::initialize()). Failure paths are tested with nonexistent
paths: kdlib raises kdlib::DbgEngException (derived from kdlib::DbgException),
which the exception translator must expose as pykd.DbgException.
"""

import pytest

import pykd


def test_exception_hierarchy_matches_reference():
    assert issubclass(pykd.CPUException, pykd.DbgException)
    assert issubclass(pykd.CallException, pykd.DbgException)
    assert issubclass(pykd.MemoryException, pykd.DbgException)
    assert issubclass(pykd.SymbolException, pykd.DbgException)
    assert issubclass(pykd.TypeException, pykd.SymbolException)
    assert issubclass(pykd.DbgException, Exception)


def test_start_process_failure_maps_to_dbg_exception():
    with pytest.raises(pykd.DbgException):
        pykd.startProcess("pykd4-no-such-executable.exe")


def test_load_dump_failure_maps_to_dbg_exception():
    with pytest.raises(pykd.DbgException):
        pykd.loadDump("pykd4-no-such-dump.dmp")


def test_start_process_returns_process_id():
    # The reference pykd goes through the same kdlib::startProcess and returns
    # the same debug process id for this call, so only the type is asserted.
    assert isinstance(pykd.startProcess("cmd.exe /c exit"), int)
