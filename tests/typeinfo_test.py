"""Tests for pykd.typeInfo (batch 1) on a live targetapp process."""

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
def child_type(targetapp_module):
    return targetapp_module.type("classChild")


def test_type_basics(child_type):
    assert child_type.name() == "classChild"
    assert child_type.scopeName() == "targetapp"
    assert child_type.size() > 0
    assert child_type.isUserDefined() is True
    assert child_type.isPointer() is False
    assert "classChild" in str(child_type)


def test_fields(child_type):
    fields = child_type.fields()
    names = [name for name, _type in fields]
    assert "m_childField" in names
    assert child_type.getNumberFields() == len(fields)
    assert child_type.hasField("m_childField") is True
    assert child_type.hasField("no_such_field") is False

    field_type = child_type.field("m_childField")
    assert field_type.size() > 0
    assert isinstance(child_type.fieldOffset("m_childField"), int)
    assert child_type.fieldName(0) == names[0]
    assert child_type.field(0).name() == fields[0][1].name()


def test_static_field(child_type):
    assert child_type.isStaticField("m_staticField") is True
    assert child_type.isStaticField("m_childField") is False
    assert child_type.staticOffset("m_staticField") > 0


def test_base_classes(child_type):
    assert child_type.getNumberBaseClasses() == 2
    bases = child_type.baseClasses()
    assert [base.name() for base in bases] == ["classBase1", "classBase2"]
    assert child_type.baseClass("classBase1").name() == "classBase1"
    assert isinstance(child_type.baseClassOffset("classBase1"), int)


def test_methods(child_type):
    assert child_type.getNumberMethods() > 0
    assert child_type.hasMethod("childMethod") is True
    assert child_type.hasMethod("no_such_method") is False
    assert isinstance(child_type.methodName(0), str)
    assert child_type.method("childMethod").isFunction() is True


def test_type_transformations(child_type):
    field_type = child_type.field("m_childField")
    pointer = field_type.ptrTo()
    assert pointer.isPointer() is True
    assert pointer.deref().name() == field_type.name()

    array = field_type.arrayOf(4)
    assert array.isArray() is True
    assert array.size() == field_type.size() * 4


def test_module_type_and_full_name(targetapp_module, child_type):
    by_name = pykd.typeInfo(f"targetapp!{child_type.name()}")
    assert by_name.name() == child_type.name()
    assert by_name.size() == child_type.size()


def test_synthetic_struct(child_type):
    field_type = child_type.field("m_childField")
    struct = pykd.createStruct("pykd4_TestStruct")
    assert struct.name() == "pykd4_TestStruct"
    struct.append("x", field_type)
    assert struct.getNumberFields() == 1
    assert struct.fieldName(0) == "x"
    assert struct.fieldOffset(0) == 0
    assert struct.size() >= field_type.size()


def test_get_typed_var_not_ported(child_type):
    with pytest.raises(NotImplementedError):
        child_type.getTypedVar(None)


def test_base_types():
    assert pykd.baseTypes.Int4B.name() == "Int4B"
    assert pykd.baseTypes.Int4B.size() == 4
    assert pykd.baseTypes.UInt8B.size() == 8
    assert pykd.baseTypes.Char.size() == 1
    assert pykd.baseTypes.VoidPtr.isPointer() is True
