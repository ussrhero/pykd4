"""Return types of enum-valued control and dump functions."""

import pytest

import pykd


@pytest.fixture
def fresh_target(targetapp_exe):
    try:
        pykd.initialize()
    except pykd.DbgException:
        pass

    pykd.startProcess(str(targetapp_exe))
    go_result = pykd.go()
    module = pykd.module("targetapp")
    module.reload()
    try:
        yield module, go_result
    finally:
        try:
            pykd.killProcess()
        except Exception:  # noqa: BLE001 - cleanup best effort
            pass


def test_go_returns_execution_status(fresh_target):
    _module, result = fresh_target
    assert type(result) is pykd.executionStatus


def test_stepping_returns_execution_status(fresh_target):
    _module, _go_result = fresh_target
    assert type(pykd.getExecutionStatus()) is pykd.executionStatus

    for step in (pykd.step, pykd.stepout, pykd.trace,
                 pykd.sourceStep, pykd.sourceStepOver):
        result = step()
        assert type(result) is pykd.executionStatus


def test_get_dump_type_returns_dump_type(fresh_target, tmp_path):
    _module, _go_result = fresh_target
    dump = tmp_path / "pykd4_enum_return.dmp"
    pykd.writeDump(str(dump), True)
    pykd.killProcess()

    dump_id = pykd.loadDump(str(dump))
    try:
        result = pykd.getDumpType()
        assert type(result) is pykd.dumpType
    finally:
        pykd.closeDump(dump_id)
