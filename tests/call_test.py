"""Tests for pykd call functions (batch 8c)."""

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


def test_call_function_by_ptr(targetapp_module):
    function = targetapp_module.typedVar("StdcallFuncRet")
    assert function.type().isFunction() is True

    assert pykd.callFunctionByPtr(function, 10, 200000) == 20000
    assert function.call(10, 200000) == 20000
    assert function(10, 200000) == 20000


def test_call_function_by_addr(targetapp_module):
    function_type = pykd.defineFunction(pykd.baseTypes.Int4B, pykd.callingConvention.NearStd)
    function_type.append("arg1", pykd.baseTypes.Int1B)
    function_type.append("arg2", pykd.baseTypes.Long)

    address = targetapp_module.offset("StdcallFuncRet")
    assert pykd.callFunctionByAddr(function_type, address, 25, 500) == 20
