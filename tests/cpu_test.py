"""Tests for pykd.cpu, registers and disasm (batch 8)."""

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


def test_cpu_context(targetapp_module):
    cpu = pykd.cpu()
    assert cpu.ip == pykd.getIP()
    assert cpu.sp == pykd.getSP()
    assert cpu.fp == pykd.getFP()
    assert cpu.getCPUType() == pykd.getCPUType()
    assert cpu.getCPUMode() == pykd.getCPUMode()
    assert type(cpu.getCPUType()) is pykd.CPUType
    assert type(cpu.getCPUMode()) is pykd.CPUType
    assert cpu.ip == pykd.reg("rip")
    assert cpu.sp == pykd.reg("rsp")


def test_cpu_types(targetapp_module):
    assert type(pykd.getCPUType()) is pykd.CPUType
    assert type(pykd.getCPUMode()) is pykd.CPUType
    assert pykd.getCPUType() > 0
    assert pykd.getCPUMode() > 0


def test_registers_by_name_and_index(targetapp_module):
    name = pykd.getRegisterName(0)
    assert isinstance(name, str) and name
    assert pykd.reg(name) == pykd.reg(0)

    original = pykd.reg("rax")
    try:
        pykd.setReg("rax", 0x1234)
        assert pykd.reg("rax") == 0x1234
    finally:
        pykd.setReg("rax", original)


def test_number_registers(targetapp_module):
    # Global kdlib::getRegisterNumber goes through IDebugRegisters::GetNumberRegisters.
    count = pykd.getNumberRegisters()
    assert count > 0
    assert pykd.getRegisterName(count - 1)


def test_disasm(targetapp_module):
    disasm = pykd.disasm()
    assert disasm.begin() == pykd.getIP()
    assert disasm.begin() == disasm.current()

    instruction = disasm.disasm()
    assert instruction
    assert disasm.length() > 0
    assert len(disasm.opcode()) == disasm.length()
    assert disasm.opmnemo().lower() in instruction.lower()
    assert str(disasm) == disasm.instruction()

    disasm.reset()
    assert disasm.current() == disasm.begin()

    disasm.jump(pykd.getIP())
    assert disasm.begin() == pykd.getIP()

    assert disasm.findOffset(0) == pykd.getIP()


def test_disasm_with_offset(targetapp_module):
    address = targetapp_module.offset("breakOnRun")
    disasm = pykd.disasm(address)
    assert disasm.begin() == address
    assert disasm.current() == address
    assert disasm.instruction()

    first_length = disasm.length()
    assert first_length > 0
    assert disasm.disasm()
    assert disasm.current() == address + first_length


def test_disasm_at_offset(targetapp_module):
    address = targetapp_module.offset("CdeclFunc")
    disasm = pykd.disasm()

    instruction = disasm.disasm(address)
    assert instruction
    assert instruction == disasm.instruction()
    assert disasm.current() == address
