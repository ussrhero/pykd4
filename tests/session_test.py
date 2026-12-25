"""Tests for pykd session/dump/host functions (batch 9c)."""

import os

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


def test_execution_status(targetapp_module):
    assert type(pykd.getExecutionStatus()) is pykd.executionStatus


def test_debug_options(targetapp_module):
    options = pykd.getDebugOptions()
    assert isinstance(options, int)
    pykd.changeDebugOptions(0, 0)
    assert pykd.getDebugOptions() == options


def test_system_uptime(targetapp_module):
    assert pykd.systemUptime() > 0


def test_local_processes(targetapp_module):
    processes = pykd.getLocalProcesses()
    assert processes
    assert any(process[0] > 0 for process in processes)

    pid, name, user = processes[0]
    assert isinstance(name, str)
    assert isinstance(user, str)


def test_host_process_path(targetapp_module):
    path = pykd.getHostProcessPath()
    assert path
    assert os.path.isfile(path)
    assert path.lower().endswith(("python.exe", "py.exe", "cdb.exe"))


def test_is_windbg_ext(targetapp_module):
    assert pykd.isWindbgExt() in (True, False)


def test_bug_check_data_not_available_in_user_mode(targetapp_module):
    with pytest.raises(pykd.DbgException):
        pykd.bugCheckData()
