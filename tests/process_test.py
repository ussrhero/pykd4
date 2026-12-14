"""Tests for pykd.targetSystem / targetProcess / targetThread (batch 3)."""

import pytest

import pykd


@pytest.fixture(scope="module")
def live(targetapp_exe):
    try:
        pykd.initialize()
    except pykd.DbgException:
        pass

    pykd.startProcess(str(targetapp_exe))
    pykd.go()
    module = pykd.module("targetapp")
    module.reload()
    system = pykd.targetSystem.getCurrent()
    process = system.currentProcess()
    try:
        yield system, process
    finally:
        try:
            pykd.killProcess()
        except Exception:  # noqa: BLE001 - cleanup best effort
            pass


def test_target_system(live):
    system, _process = live
    assert system.desc
    assert isinstance(system.id, int)
    assert system.is64bitSystem() is True
    assert system.isKernelDebugging() is False
    assert system.isDumpAnalyzing() is False
    assert system.getNumberProcesses() >= 1
    assert len(system.processes()) == system.getNumberProcesses()
    assert pykd.targetSystem.getNumber() >= 1
    assert pykd.targetSystem.getSystemById(system.id).desc == system.desc


def test_target_process(live):
    _system, process = live
    assert process.systemID > 0
    assert process.peb > 0
    assert process.exeName.lower().endswith("targetapp.exe")
    assert process.getNumberThreads() > 0
    assert len(process.threads()) == process.getNumberThreads()
    assert process.isCurrent() is True
    assert process.getNumberModules() > 0
    assert len(process.modules()) == process.getNumberModules()
    assert process.getModuleByName("targetapp").name() == "targetapp"
    assert process.getModule(0).name() == process.modules()[0].name()
    assert process.getModuleByOffset(process.getModule(0).begin()).name() == process.getModule(0).name()


def test_target_thread(live):
    _system, process = live
    thread = process.currentThread()
    assert thread.systemID > 0
    assert thread.teb > 0
    assert thread.ip > 0
    assert thread.sp > 0
    assert thread.instructionOffset == thread.ip
    assert thread.isCurrent() is True
    by_id = process.getThreadById(thread.id)
    assert by_id.systemID == thread.systemID
    by_system = process.getThreadBySystemId(thread.systemID)
    assert by_system.id == thread.id


def test_target_thread_stack(live):
    _system, process = live
    thread = process.currentThread()

    frames = thread.stack()
    assert frames
    assert frames[0].ip == thread.ip
    assert frames[0].sp == thread.sp


def test_session_functions(live):
    assert isinstance(pykd.getCurrentProcessId(), int)
    assert isinstance(pykd.getCurrentThreadId(), int)
    assert pykd.getNumberProcesses() >= 1
    assert pykd.getNumberThreads() >= 1
    assert pykd.getProcessExeName().lower().endswith("targetapp.exe")
    assert pykd.is64bitSystem() is True
    assert pykd.isKernelDebugging() is False
    assert pykd.pageSize() == 4096
    assert pykd.currentTime() > 0
    assert pykd.getIP() > 0
    assert pykd.getSP() > 0
    assert pykd.getFP() >= 0
    assert len(pykd.getTargetProcesses()) == pykd.getNumberProcesses()


def test_extended_session_functions(live):
    _system, process = live
    thread = process.currentThread()

    assert pykd.getProcessId(0) == process.id
    assert isinstance(pykd.getThreadId(0), int)
    assert pykd.getCurrentProcess() > 0
    assert pykd.getCurrentThread() > 0
    assert pykd.getProcessSystemID(process.id) == process.systemID
    assert pykd.getThreadSystemID(thread.id) == thread.systemID
    assert pykd.getProcessOffset(process.id) == process.peb
    assert pykd.getThreadOffset(thread.id) == thread.teb
    assert pykd.getImplicitProcess() > 0
    assert pykd.getImplicitThread() > 0
    assert len(pykd.getModulesList()) == process.getNumberModules()
    assert len(pykd.getProcessThreads()) == process.getNumberThreads()

    current_ip = pykd.getIP()
    pykd.setIP(current_ip)
    assert pykd.getIP() == current_ip


def test_number_registers(live):
    # Uses the global kdlib::getRegisterNumber (dbgeng IDebugRegisters).
    count = pykd.getNumberRegisters()
    assert count > 0
    assert pykd.reg(0) == pykd.reg(pykd.getRegisterName(0))
