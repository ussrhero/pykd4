"""Tests for pykd breakpoints (batch 7)."""

import pytest

import pykd


@pytest.fixture
def session(targetapp_exe):
    try:
        pykd.initialize()
    except pykd.DbgException:
        pass

    pykd.startProcess(str(targetapp_exe))
    pykd.go()
    module = pykd.module("targetapp")
    module.reload()
    try:
        yield module, pykd.getStack()[0]
    finally:
        try:
            pykd.killProcess()
        except Exception:  # noqa: BLE001 - process may have already exited
            pass


def test_set_and_remove_breakpoint(session):
    module, frame = session
    address = frame.ret
    count = pykd.getNumberBreakpoints()

    bp = pykd.setBp(address)
    assert pykd.getNumberBreakpoints() == count + 1
    assert bp.getOffset() == address
    assert isinstance(bp.getId(), int)
    assert "0x" in str(bp)

    bp.remove()
    assert pykd.getNumberBreakpoints() == count


def test_get_bp_by_index(session):
    _module, frame = session
    bp = pykd.setBp(frame.ret)
    try:
        by_index = pykd.getBp(0)
        assert by_index.getId() == bp.getId()
        assert by_index.getOffset() == bp.getOffset()
    finally:
        bp.remove()


def test_breakpoint_callback(session):
    _module, frame = session
    hits = []

    class Callback:
        def onHit(self):
            hits.append(1)
            return pykd.eventResult.NoChange

    bp = pykd.setBp(frame.ret, Callback())
    try:
        # The first go() may stop again on the initial breakpoint exception;
        # continue until the return address is executed.
        for _attempt in range(5):
            pykd.go()
            if hits:
                break
        assert hits == [1]
    finally:
        bp.remove()


def test_breakpoint_on_hit_returns_event_result(session):
    _module, frame = session
    bp = pykd.setBp(frame.ret, lambda: pykd.eventResult.NoChange)
    try:
        result = bp.onHit()
        assert type(result) is pykd.eventResult
        assert result is pykd.eventResult.NoChange
    finally:
        bp.remove()


def test_detach_breakpoint(session):
    _module, frame = session
    bp = pykd.setBp(frame.ret)
    detached = bp.detach()
    assert detached.getId() == bp.getId()

    detached.remove()
    assert pykd.getNumberBreakpoints() == 0


def test_remove_bp_by_id_and_all(session):
    _module, frame = session
    first = pykd.setBp(frame.ret)
    second = pykd.setBp(frame.ret + 4)
    second_id = second.getId()
    assert pykd.getNumberBreakpoints() == 2

    pykd.removeBp(first.getId())
    assert pykd.getNumberBreakpoints() == 1

    pykd.removeAllBp()
    assert pykd.getNumberBreakpoints() == 0

    with pytest.raises(IndexError):
        pykd.removeBp(second_id + 100)


def test_hardware_breakpoint_overload(session):
    module, _frame = session
    address = module.offset("CdeclFunc")
    before = pykd.getNumberBreakpoints()

    for extra_args in ((), (lambda: None,)):
        bp = pykd.setBp(address, 1, pykd.breakpointAccess.Execute, *extra_args)
        try:
            assert bp.getOffset() == address
            assert pykd.getNumberBreakpoints() == before + 1
        finally:
            bp.remove()
        assert pykd.getNumberBreakpoints() == before
