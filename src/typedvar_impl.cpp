// Hand-written implementation of pykd.typedVar (batch 2, read-only core).
//
// Wraps kdlib::TypedVarPtr. Construction, address/size/type, field access,
// deref/cast, raw bytes and str are implemented. setField is implemented for
// numeric values; call() still needs the call-engine batch.

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <kdlib/kdlib.h>

#include "num_dunders.h"

#include <string>
#include <vector>

namespace py = pybind11;

// Implemented in src/typeinfo_impl.cpp.
py::object makeTypeInfoObject(const kdlib::TypeInfoPtr& type);

// Implemented in src/call_impl.cpp.
py::object callTypedVarObject(const kdlib::TypedVarPtr& function, py::args args, size_t start);

namespace {

[[noreturn]] void notImplemented(const char* what)
{
    PyErr_Format(PyExc_NotImplementedError, "%s is not implemented yet", what);
    throw py::error_already_set();
}

struct PyTypedVar
{
    kdlib::TypedVarPtr var;
};

PyTypedVar wrap(const kdlib::TypedVarPtr& var)
{
    return PyTypedVar{var};
}

kdlib::NumVariant toVariant(const py::object& object)
{
    kdlib::NumVariant variant;
    if (PyBool_Check(object.ptr())) {
        variant.setBool(object.ptr() == Py_True);
        return variant;
    }
    if (PyFloat_Check(object.ptr())) {
        variant.setDouble(PyFloat_AsDouble(object.ptr()));
        return variant;
    }
    if (PyLong_Check(object.ptr())) {
        int overflow = 0;
        const long long signedValue = PyLong_AsLongLongAndOverflow(object.ptr(), &overflow);
        if (overflow == 0) {
            variant.setLongLong(signedValue);
            return variant;
        }
        const unsigned long long unsignedValue = PyLong_AsUnsignedLongLong(object.ptr());
        if (PyErr_Occurred()) {
            PyErr_Clear();
            PyErr_SetString(PyExc_OverflowError, "int too big to convert");
            throw py::error_already_set();
        }
        variant.setULongLong(unsignedValue);
        return variant;
    }
    throw py::type_error("failed convert argument");
}

bool hasField(kdlib::TypedVar& var, const std::wstring& name)
{
    try {
        return var.getElement(name) != nullptr;
    } catch (const kdlib::DbgException&) {
        return false;
    }
}

// Static members have no offset in the object; kdlib throws for them.
long long elementOffset(kdlib::TypedVar& var, size_t index)
{
    try {
        return static_cast<long long>(var.getElementOffset(index));
    } catch (const kdlib::DbgException&) {
        return 0;
    }
}

long long elementOffset(kdlib::TypedVar& var, const std::wstring& name)
{
    try {
        return static_cast<long long>(var.getElementOffset(name));
    } catch (const kdlib::DbgException&) {
        return 0;
    }
}

}  // namespace

// Used by typeInfo.getTypedVar() and module.typedVar() in later batches.
py::object makeTypedVarObject(const kdlib::TypedVarPtr& var)
{
    return py::cast(wrap(var));
}

// Used by the call functions in src/call_impl.cpp.
kdlib::TypedVarPtr getTypedVarPtr(py::handle object)
{
    return py::cast<PyTypedVar&>(object).var;
}

// Converts a Python value to kdlib::TypedValue (typedVar, number or bool).
kdlib::TypedValue makeTypedValueFromObject(const py::object& object)
{
    try {
        return kdlib::TypedValue(getTypedVarPtr(object));
    } catch (const py::cast_error&) {
    }
    return kdlib::TypedValue(toVariant(object));
}

// Used by typeInfo.getTypedVar() and module.typedVar(typeName, storage).
kdlib::TypedVarPtr loadTypedVarFromStorage(const kdlib::TypeInfoPtr& type, py::handle storage)
{
    if (py::isinstance<py::int_>(storage) && !py::isinstance<py::bool_>(storage))
        return kdlib::loadTypedVar(type, storage.cast<unsigned long long>());

    std::vector<unsigned char> buffer;

    if (py::isinstance<py::bytes>(storage)) {
        const std::string data = storage.cast<std::string>();
        buffer.assign(data.begin(), data.end());
    } else if (py::isinstance<py::bytearray>(storage)) {
        char* data = PyByteArray_AsString(storage.ptr());
        const Py_ssize_t size = PyByteArray_Size(storage.ptr());
        buffer.assign(reinterpret_cast<unsigned char*>(data),
                      reinterpret_cast<unsigned char*>(data) + size);
    } else if (py::isinstance<py::str>(storage)) {
        throw py::type_error("storage must be an address, bytes or a sequence of ints");
    } else if (py::isinstance<py::sequence>(storage)) {
        for (const auto& item : py::reinterpret_borrow<py::sequence>(storage)) {
            const int value = item.cast<int>();
            buffer.push_back(static_cast<unsigned char>(value));
        }
    } else {
        throw py::type_error("storage must be an address, bytes or a sequence of ints");
    }

    if (buffer.empty())
        throw py::value_error("empty data storage");

    return kdlib::loadTypedVar(type, kdlib::getCacheAccessor(buffer.data(), buffer.size()));
}

py::list makeTypedVarListObject(const kdlib::TypedVarList& vars)
{
    py::list result;
    for (const auto& var : vars)
        result.append(wrap(var));
    return result;
}

void register_typedvar(py::module_& m)
{
    auto typedVarClass = py::class_<PyTypedVar>(m, "typedVar",
                           "Class of non-primitive type object, child class of typeClass")
        .def(py::init([](const std::wstring& name) { return wrap(kdlib::loadTypedVar(name)); }),
             py::arg("name"))
        .def(py::init([](const std::wstring& typeName, unsigned long long address) {
                 return wrap(kdlib::loadTypedVar(typeName,
                                                 static_cast<kdlib::MEMOFFSET_64>(address)));
             }),
             py::arg("typeName"), py::arg("address"))
        .def(py::init([](const std::wstring& name, const std::wstring& prototype) {
                 return wrap(kdlib::loadTypedVar(name, prototype));
             }),
             py::arg("name"), py::arg("prototype"))

        .def("getAddress", [](PyTypedVar& self) {
                return static_cast<unsigned long long>(self.var->getAddress());
             }, "Return virtual address")
        .def("sizeof", [](PyTypedVar& self) { return self.var->getSize(); },
             "Return size of a variable in the target memory")
        .def("getDebugStart", [](PyTypedVar& self) {
                return static_cast<unsigned long long>(self.var->getDebugStart());
             })
        .def("getDebugEnd", [](PyTypedVar& self) {
                return static_cast<unsigned long long>(self.var->getDebugEnd());
             })
        .def("getLocation", [](PyTypedVar& self) {
                return static_cast<int>(self.var->getStorage());
             })

        .def("field", [](PyTypedVar& self, const std::wstring& name) {
                return wrap(self.var->getElement(name));
             }, py::arg("name"), "Return field of structure")
        .def("field", [](PyTypedVar& self, size_t index) {
                return wrap(self.var->getElement(index));
             }, py::arg("index"), "Return field of structure or element of array")
        .def("fieldName", [](PyTypedVar& self, size_t index) {
                return self.var->getElementName(index);
             }, py::arg("index"), "Return name of a field by index")
        .def("fieldOffset", [](PyTypedVar& self, const std::wstring& name) {
                return elementOffset(*self.var, name);
             }, py::arg("name"), "Return target field offset")
        .def("getNumberFields", [](PyTypedVar& self) { return self.var->getElementCount(); })
        .def("hasField", [](PyTypedVar& self, const std::wstring& name) {
                return hasField(*self.var, name);
             }, py::arg("name"), "Check if a typedVar object has the specified field")
        .def("fields", [](PyTypedVar& self) {
                py::list result;
                for (size_t i = 0; i < self.var->getElementCount(); ++i) {
                    result.append(py::make_tuple(
                        self.var->getElementName(i),
                        elementOffset(*self.var, i),
                        wrap(self.var->getElement(i))));
                }
                return result;
             }, "Return list of tuple (fieldName, fieldOffset, fieldValue)")
        .def("members", [](PyTypedVar& self) {
                py::list result;
                for (size_t i = 0; i < self.var->getElementCount(); ++i) {
                    result.append(py::make_tuple(
                        self.var->getElementName(i),
                        elementOffset(*self.var, i),
                        wrap(self.var->getElement(i))));
                }
                return result;
             }, "Return list of tuple (memberName, memberOffset, memberValue)")

        .def("type", [](PyTypedVar& self) { return makeTypeInfoObject(self.var->getType()); },
             "Return typeInfo instance")
        .def("deref", [](PyTypedVar& self) { return wrap(self.var->deref()); },
             "Return value by pointer")
        .def("castTo", [](PyTypedVar& self, const std::wstring& typeName) {
                return wrap(self.var->castTo(typeName));
             }, py::arg("typeName"), "Cast variable to the type")

        .def("rawBytes", [](PyTypedVar& self) {
                const auto size = self.var->getSize();
                return kdlib::loadBytes(self.var->getAddress(), static_cast<unsigned long>(size));
             }, "Return list of bytes")

        .def("setField", [](PyTypedVar& self, const std::wstring& name, const py::object& value) {
                self.var->setElement(name, kdlib::TypedValue(toVariant(value)));
             }, py::arg("name"), py::arg("value"), "Set field of structure")
        .def("setField", [](PyTypedVar& self, size_t index, const py::object& value) {
                self.var->setElement(index, kdlib::TypedValue(toVariant(value)));
             }, py::arg("index"), py::arg("value"), "Set element of array or field by index")

        .def("method", [](PyTypedVar& self, const std::wstring& name,
                          const std::wstring& prototype) {
                return wrap(self.var->getMethod(name, prototype));
             }, py::arg("name"), py::arg("prototype") = L"",
             "Return method of class as an object attribute")
        .def("hasMethod", [](PyTypedVar& self, const std::wstring& name) {
                try {
                    return self.var->getMethod(name) != nullptr;
                } catch (const kdlib::DbgException&) {
                    return false;
                }
             }, py::arg("name"), "Check if a typedVar object has the specified method")

        .def("isInteger", [](PyTypedVar& self) { return self.var->getValue().isInteger(); })
        .def("call", [](PyTypedVar& self, py::args args) {
                return callTypedVarObject(self.var, args, 0);
             })
        .def("__call__", [](PyTypedVar& self, py::args args) {
                return callTypedVarObject(self.var, args, 0);
             })

        .def("__getattr__", [](PyTypedVar& self, const std::wstring& name) -> py::object {
                try {
                    if (auto field = self.var->getElement(name))
                        return makeTypedVarObject(field);
                } catch (const kdlib::DbgException&) {
                }
                PyErr_SetString(PyExc_AttributeError, "typedVar has no such field");
                throw py::error_already_set();
             })
        .def("__getitem__", [](PyTypedVar& self, size_t index) {
                return wrap(self.var->getElement(index));
             }, py::arg("index"))
        .def("__len__", [](PyTypedVar& self) { return self.var->getElementCount(); })
        .def("__str__", [](PyTypedVar& self) { return self.var->str(); });

    typedVarClass
        .def("__setattr__", [](PyTypedVar& self, const std::wstring& name,
                               const py::object& value) {
                try {
                    self.var->setElement(name, makeTypedValueFromObject(value));
                } catch (const kdlib::DbgException&) {
                    throw py::attribute_error("cannot set typedVar attribute");
                }
             })
        .def("__setitem__", [](PyTypedVar& self, size_t index, const py::object& value) {
                self.var->setElement(index, makeTypedValueFromObject(value));
             }, py::arg("index"), py::arg("value"))
        .def("__setitem__", [](PyTypedVar& self, const std::wstring& name,
                               const py::object& value) {
                self.var->setElement(name, makeTypedValueFromObject(value));
             }, py::arg("name"), py::arg("value"))
        .def("__dir__", [](PyTypedVar& self) {
                py::list names;
                for (size_t i = 0; i < self.var->getElementCount(); ++i)
                    names.append(self.var->getElementName(i));
                return names;
             })
        .def("__iter__", [](PyTypedVar& self) {
                py::list values;
                for (size_t i = 0; i < self.var->getElementCount(); ++i)
                    values.append(wrap(self.var->getElement(i)));
                return py::iter(values);
             })
        .def("__contains__", [](PyTypedVar& self, const std::wstring& name) {
                return hasField(*self.var, name);
             })
        .def("__bool__", [](PyTypedVar& self) {
                return !pykd4::numVariantIsZero(self.var->getValue());
             });

    pykd4::addNumVariantDunders<PyTypedVar>(typedVarClass, [](PyTypedVar& self) {
        return self.var->getValue();
    });

    // Free functions: linked lists and counted arrays of typedVar.
    m.def(
        "typedVarList",
        [](unsigned long long address, const std::wstring& typeName,
           const std::wstring& fieldName) {
            return makeTypedVarListObject(kdlib::loadTypedVarList(
                static_cast<kdlib::MEMOFFSET_64>(address), typeName, fieldName));
        },
        py::arg("offset"), py::arg("typeName"), py::arg("fieldName"),
        "Return a list of typedVar instances for a linked list in the target memory");

    m.def(
        "typedVarArray",
        [](unsigned long long address, const std::wstring& typeName, size_t count) {
            return makeTypedVarListObject(kdlib::loadTypedVarArray(
                static_cast<kdlib::MEMOFFSET_64>(address), typeName, count));
        },
        py::arg("offset"), py::arg("typeName"), py::arg("count"),
        "Return a list of typedVar instances for a counted array in the target memory");

    m.def(
        "containingRecord",
        [](unsigned long long address, const std::wstring& typeName,
           const std::wstring& fieldName) {
            return wrap(kdlib::containingRecord(
                static_cast<kdlib::MEMOFFSET_64>(address), typeName, fieldName));
        },
        py::arg("offset"), py::arg("typeName"), py::arg("fieldName"),
        "Return typedVar for the record that contains the given field address");
}


