"""Tests for pykd output, last event/exception and systemVersion (batch 6).

Real debugger output (dprint/dprintln) must be checked under a debugger; the
in-process checks here only guarantee the calls are wired to kdlib and do not
raise. Verifying the printed text via cdb needs pykd-ext built for Python 3.14
(release 2.0.0.24 crashes on 3.14, see docs/PORTING.md).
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


def test_dprint_writes_to_stdout():
    import contextlib
    import io

    buffer = io.StringIO()
    with contextlib.redirect_stdout(buffer):
        pykd.dprint("hello")
        pykd.dprintln(" world")
    assert buffer.getvalue() == "hello world\n"


def test_dprint_dml_uses_writedml():
    import contextlib

    class Stream:
        def __init__(self):
            self.calls = []

        def write(self, text):
            self.calls.append(("write", text))

        def writedml(self, text):
            self.calls.append(("dml", text))

    stream = Stream()
    with contextlib.redirect_stdout(stream):
        pykd.dprint("plain")
        pykd.dprint("<b>x</b>", True)
    assert stream.calls == [("write", "plain"), ("dml", "<b>x</b>")]


def test_dbg_command(targetapp_module):
    # kdlib returns the captured output only when suppressOutput is True;
    # otherwise the text goes straight to the debugger clients.
    output = pykd.dbgCommand("lm", True)
    assert "targetapp" in output.lower()
    assert pykd.dbgCommand("lm", False) == ""


def test_system_version(targetapp_module):
    version = pykd.getSystemVersion()
    assert version.win32Major >= 6
    assert version.buildNumber > 0
    assert version.buildString
    assert str(version).startswith("Windows")


def test_last_event(targetapp_module):
    event = pykd.getLastEvent()
    assert type(event.type) is pykd.eventType
    assert isinstance(event.process, int)
    assert isinstance(event.thread, int)


def test_last_exception(targetapp_module):
    info = pykd.getLastException()
    assert isinstance(info.firstChance, bool)
    assert info.exceptionCode > 0
    assert info.exceptionAddress > 0
    assert isinstance(info.parameters, list)


def test_output_streams_are_registered():
    assert hasattr(pykd.dout, "write")
    assert hasattr(pykd.dout, "writedml")
    assert hasattr(pykd.din, "readline")


def test_output_mask_roundtrip(targetapp_module):
    mask = pykd.getOutputMask()
    assert isinstance(mask, int)
    pykd.setOutputMask(mask)
    assert pykd.getOutputMask() == mask



