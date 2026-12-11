"""Tests for pykd.expr / pykd.evalExpr and pykd.eventHandler (batch 6b)."""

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


@pytest.fixture
def exiting_session(targetapp_exe):
    try:
        pykd.initialize()
    except pykd.DbgException:
        pass

    pykd.startProcess(str(targetapp_exe))
    pykd.go()
    yield
    try:
        pykd.killProcess()
    except Exception:  # noqa: BLE001 - process may have already exited
        pass


def test_expr_numeric(targetapp_module):
    assert pykd.expr("1 + 2") == 3
    assert pykd.expr("0x10") == 16
    assert pykd.expr("1 << 4") == 16


def test_expr_invalid_raises(targetapp_module):
    with pytest.raises(pykd.DbgException):
        pykd.expr("no_such_symbol_expression")
    # WinDbg's MASM evaluator does not support floating point literals.
    with pytest.raises(pykd.DbgException):
        pykd.expr("1.5 + 1")


def test_eval_expr_returns_typed_var(targetapp_module):
    value = pykd.evalExpr("1 + 2")
    assert value.type().name() == "Int4B"
    assert value.isInteger() is True
    assert "3" in str(value)


def test_eval_expr_custom_scope_not_ported(targetapp_module):
    with pytest.raises(NotImplementedError):
        pykd.evalExpr("1 + 2", {})
    with pytest.raises(NotImplementedError):
        pykd.evalExpr("1 + 2", None, object())


def test_event_handler_default_methods(targetapp_module):
    no_change = pykd.eventResult.NoChange
    handler = pykd.eventHandler()

    assert handler.onBreakpoint(0) == no_change
    assert handler.onLoadModule(0, "x") == no_change
    assert handler.onUnloadModule(0, "x") == no_change
    assert handler.onThreadStart() == no_change
    assert handler.onThreadStop() == no_change
    assert handler.onException(pykd.getLastException()) == no_change

    handler.onExecutionStatusChange(1)
    handler.onCurrentThreadChange(0)
    handler.onChangeLocalScope()
    handler.onChangeSymbolPaths()
    handler.onChangeBreakpoints()
    handler.onDebugOutput("x", 1)
    handler.onStartInput()
    handler.onStopInput()


def test_event_handler_receives_events(exiting_session):
    class Handler(pykd.eventHandler):
        def __init__(self):
            super().__init__()
            self.events = []

        def onExecutionStatusChange(self, status):
            self.events.append(("status", status))

        def onThreadStop(self):
            self.events.append(("threadStop",))
            return pykd.eventResult.NoChange

    handler = Handler()
    pykd.go()

    kinds = {event[0] for event in handler.events}
    assert "status" in kinds or "threadStop" in kinds

