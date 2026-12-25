"""Tests for pykd.typedVar (batch 2 core) on a live targetapp process."""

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
def class_child(targetapp_module):
    return pykd.typedVar("targetapp!g_classChild")


def test_address_and_size(class_child):
    assert class_child.getAddress() > 0
    assert class_child.sizeof() == 64


def test_type(class_child):
    assert class_child.type().name() == "classChild"


def test_fields(class_child):
    assert class_child.getNumberFields() == 12
    assert class_child.fieldName(0) == "__VFN_table"
    assert class_child.hasField("m_childField") is True
    assert class_child.hasField("no_such_field") is False
    assert class_child.fieldOffset("m_childField") == 28

    fields = class_child.fields()
    assert len(fields) == class_child.getNumberFields()
    name, offset, value = fields[0]
    assert name == class_child.fieldName(0)
    assert isinstance(offset, int)
    assert value.type().name() == class_child.field(0).type().name()


def test_field_attribute(class_child):
    field = class_child.m_childField
    assert field.getAddress() == class_child.getAddress() + 28
    assert field.type().name() == "Int4B"
    with pytest.raises(AttributeError):
        _ = class_child.no_such_field


def test_raw_bytes_and_str(class_child):
    assert len(class_child.rawBytes()) == class_child.sizeof()
    assert "classChild" in str(class_child)


def test_array_and_pointer(targetapp_module):
    hello = pykd.typedVar("targetapp!helloStr")
    assert len(hello) == 6
    assert hello.type().name() == "Char[6]"
    assert hello[0].type().name() == "Char"

    pointer = pykd.typedVar("targetapp!g_polimorphChild")
    assert pointer.type().isPointer() is True
    assert pointer.deref().type().name() == "classBase2"


def test_cast_to(class_child):
    base = class_child.castTo("classBase1")
    assert base.type().name() == "classBase1"
    assert base.getAddress() == class_child.getAddress()


def test_cast_to_type_info(targetapp_module, class_child):
    type_info = targetapp_module.type("classBase1")
    base = class_child.castTo(type_info)
    assert base.type().name() == "classBase1"
    assert base.getAddress() == class_child.getAddress()


def test_set_field(class_child):
    field = class_child.m_childField
    field_address = field.getAddress()
    original = pykd.loadDWords(field_address, 1)[0]

    class_child.setField("m_childField", 777)
    assert pykd.loadDWords(field_address, 1)[0] == 777

    class_child.setField("m_childField", original)
    assert pykd.loadDWords(field_address, 1)[0] == original


def test_methods(class_child):
    assert class_child.hasMethod("childMethod") is True
    assert class_child.hasMethod("no_such_method") is False
    assert class_child.method("childMethod").type().isFunction() is True


def test_module_typed_var_from_storage(targetapp_module, class_child):
    address = class_child.getAddress()

    by_address = targetapp_module.typedVar("classChild", address)
    assert by_address.type().name() == "classChild"
    assert by_address.getAddress() == address

    data = pykd.loadBytes(address, class_child.sizeof())
    by_buffer = targetapp_module.typedVar("classChild", data)
    assert by_buffer.type().name() == "classChild"


def test_global_typed_var_constructors_from_storage(targetapp_module, class_child):
    address = class_child.getAddress()
    type_info = targetapp_module.type("classChild")
    data = pykd.loadBytes(address, class_child.sizeof())

    by_type_info_address = pykd.typedVar(type_info, address)
    assert by_type_info_address.type().name() == "classChild"
    assert by_type_info_address.getAddress() == address

    for storage in (data, list(data)):
        by_type_info_buffer = pykd.typedVar(type_info, storage)
        assert by_type_info_buffer.type().name() == "classChild"

        by_type_name_buffer = pykd.typedVar("targetapp!classChild", storage)
        assert by_type_name_buffer.type().name() == "classChild"

    by_sequence = pykd.typedVar("UInt4B", [0x11, 0x22, 0x33, 0x44])
    assert int(by_sequence) == 0x44332211


def test_typed_var_from_typed_var_and_module(targetapp_module, class_child):
    type_info = targetapp_module.type("classChild")
    address = class_child.getAddress()

    by_typed_var = pykd.typedVar(type_info, class_child)
    assert by_typed_var.type().name() == "classChild"
    assert by_typed_var.getAddress() == address

    from_module = targetapp_module.typedVar("classChild", class_child)
    assert from_module.type().name() == "classChild"
    assert from_module.getAddress() == address


def test_string_keys_and_method_attributes(class_child):
    field = class_child["m_childField"]
    assert field.getAddress() == class_child.getAddress() + 28
    assert class_child.childMethod.type().isFunction() is True
    assert class_child["childMethod"].type().isFunction() is True

    with pytest.raises(KeyError):
        _ = class_child["no_such_field"]


def test_eval_scope_from_typed_var(class_child):
    assert eval("m_childField * 17", globals(), class_child) == int(class_child.m_childField) * 17
    assert int(pykd.evalExpr("m_childField", class_child)) == int(class_child.m_childField)


def test_location(class_child):
    location = class_child.getLocation()
    assert type(location[0]) is pykd.Location
    assert location == (pykd.Location.Memory, class_child.getAddress())


def test_mutable_sequence_write_back(targetapp_module):
    data = [0] * 64
    var = pykd.typedVar("targetapp!classChild", data)
    var.setField("m_childField", 0x11223344)
    assert int.from_bytes(bytes(data[28:32]), "little") == 0x11223344
    assert var.rawBytes() == data


def test_typed_var_array_type_info(targetapp_module, class_child):
    type_info = targetapp_module.type("classChild")
    values = pykd.typedVarArray(class_child.getAddress(), type_info, 2)
    assert len(values) == 2
    assert values[0].type().name() == "classChild"


def test_call_non_function_raises(class_child):
    # typedVar.call() is ported; calling a non-function object fails in kdlib.
    with pytest.raises(pykd.TypeException):
        class_child.call()


def test_module_typed_var(targetapp_module, class_child):
    assert targetapp_module.typedVar("g_classChild").type().name() == "classChild"
    by_address = targetapp_module.typedVar(class_child.getAddress())
    assert by_address.type().name() == "classChild"


def test_typed_var_array(targetapp_module, class_child):
    address = class_child.getAddress()
    from_module = targetapp_module.typedVarArray(address, "classChild", 2)
    assert len(from_module) == 2
    assert from_module[0].type().name() == "classChild"

    from_module_function = pykd.typedVarArray(address, "classChild", 2)
    assert len(from_module_function) == 2


def test_containing_record(targetapp_module, class_child):
    field_address = class_child.m_childField.getAddress()

    record = pykd.containingRecord(field_address, "classChild", "m_childField")
    assert record.type().name() == "classChild"
    assert record.getAddress() == class_child.getAddress()

    module_record = targetapp_module.containingRecord(field_address, "classChild", "m_childField")
    assert module_record.getAddress() == class_child.getAddress()


def test_containing_record_type_info(targetapp_module, class_child):
    field_address = class_child.m_childField.getAddress()
    type_info = targetapp_module.type("classChild")

    record = pykd.containingRecord(field_address, type_info, "m_childField")
    assert record.type().name() == "classChild"
    assert record.getAddress() == class_child.getAddress()

    module_record = targetapp_module.containingRecord(field_address, type_info, "m_childField")
    assert module_record.type().name() == "classChild"
    assert module_record.getAddress() == class_child.getAddress()
