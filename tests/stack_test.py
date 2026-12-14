"""Tests for pykd.stackFrame and stack functions (batch 5)."""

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


@pytest.fixture(scope="module")
def frames(targetapp_module):
    return pykd.getStack()


def test_stack_has_frames(frames):
    # targetapp stops at __debugbreak() inside breakOnRun().
    assert len(frames) >= 1
    frame = frames[0]
    assert frame.ip > 0
    assert frame.instructionOffset == frame.ip
    assert frame.ret > 0
    assert frame.returnOffset == frame.ret
    assert frame.sp > 0
    assert frame.fp > 0
    assert frame.stackOffset == frame.sp
    assert frame.frameOffset == frame.fp


def test_frame_symbol_and_source(frames):
    frame = frames[0]
    module_name, symbol_name, displacement = frame.findSymbol()
    assert module_name == "targetapp"
    assert symbol_name.startswith("breakOnRun")
    assert displacement >= 0

    file_name, line = frame.getSourceLine()
    assert file_name.lower().endswith("targetapp.cpp")
    assert line > 0


def test_frame_locals_and_params(frames):
    # breakOnRun() has no arguments and no locals.
    frame = frames[0]
    assert frame.getLocals() == []
    assert frame.locals == {}
    assert frame.getParams() == []
    assert frame.params == {}
    assert frame.isInline() is False

    assert pykd.getLocals() == []
    assert pykd.getParams() == []


def test_current_frame_management(frames):
    assert pykd.getFrameNumber() == 0
    assert pykd.getFrame().ip == frames[0].ip

    frames[0].switchTo()
    pykd.setFrame(0)
    pykd.setFrame(frames[0])
    pykd.resetFrame()
    assert pykd.getFrameNumber() == 0


def test_stack_allocation(targetapp_module):
    allocated = pykd.stackAlloc(8)
    assert allocated > 0
    assert pykd.stackFree(8) > 0
    assert pykd.isLocalKernelDebuggerEnabled() in (True, False)


def test_push_pop_stack(targetapp_module):
    # pushInStack is implemented in kdlib; popFromStack is NOT_IMPLEMENTED and
    # surfaces as DbgException.
    pykd.pushStack(42)
    with pytest.raises(pykd.DbgException):
        pykd.popStack()
