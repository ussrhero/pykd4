// Hand-written implementation of pykd.typedVar (batch 2, read-only core).
//
// Wraps kdlib::TypedVarPtr. Construction, address/size/type, field access,
// deref/cast, raw bytes and str are implemented. setField is implemented for
// numeric values; call() still needs the call-engine batch.

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <kdlib/kdlib.h>

#include "enum_result.h"
#include "gil.h"
#include "num_dunders.h"
#include "numvariant.h"

#include <cstring>
#include <string>
#include <utility>
#include <vector>

namespace py = pybind11;

// Implemented in src/typeinfo_impl.cpp.
py::object makeTypeInfoObject(const kdlib::TypeInfoPtr& type);
kdlib::TypeInfoPtr getTypeInfoPtr(py::handle object);

// Implemented in src/call_impl.cpp.
py::object callTypedVarObject(const kdlib::TypedVarPtr& function, py::args args, size_t start);

namespace {

[[noreturn]] void notImplemented(const char* what)
{
    PyErr_Format(PyExc_NotImplementedError, "%s is not implemented yet", what);
    throw py::error_already_set();
}

struct PyTypedVar : pykd4::PyNumVariant
{
    kdlib::TypedVarPtr var;

    explicit PyTypedVar(kdlib::TypedVarPtr var_) : var(std::move(var_)) {}

    kdlib::NumVariant getValue() const override { return var->getValue(); }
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

// Backs typedVar objects created from a Python sequence (list/bytearray/...).
// Reads and writes go through the Python object, so mutating the typedVar is
// reflected back into a mutable sequence, matching the reference accessor.
class PythonSequenceAccessor : public kdlib::DataAccessor
{
public:
    PythonSequenceAccessor(py::object sequence, size_t startPos = 0)
        : sequence_(std::move(sequence)), startPos_(startPos) {}

    size_t getLength() const override
    {
        try {
            pykd4::AutoAcquirePyState gil;
            return static_cast<size_t>(py::len(sequence_));
        } catch (const py::error_already_set&) {
            throw kdlib::DbgException("python accessor error");
        }
    }

    unsigned char readByte(size_t pos = 0) const override
    {
        return readValue<unsigned char>(pos);
    }
    void writeByte(unsigned char value, size_t pos = 0) override
    {
        writeValue(value, pos);
    }

    char readSignByte(size_t pos = 0) const override
    {
        return readValue<char>(pos);
    }
    void writeSignByte(char value, size_t pos = 0) override
    {
        writeValue(value, pos);
    }

    unsigned short readWord(size_t pos = 0) const override
    {
        return readValue<unsigned short>(pos);
    }
    void writeWord(unsigned short value, size_t pos = 0) override
    {
        writeValue(value, pos);
    }

    short readSignWord(size_t pos = 0) const override
    {
        return readValue<short>(pos);
    }
    void writeSignWord(short value, size_t pos = 0) override
    {
        writeValue(value, pos);
    }

    unsigned long readDWord(size_t pos = 0) const override
    {
        return readValue<unsigned long>(pos);
    }
    void writeDWord(unsigned long value, size_t pos = 0) override
    {
        writeValue(value, pos);
    }

    long readSignDWord(size_t pos = 0) const override
    {
        return readValue<long>(pos);
    }
    void writeSignDWord(long value, size_t pos = 0) override
    {
        writeValue(value, pos);
    }

    unsigned long long readQWord(size_t pos = 0) const override
    {
        return readValue<unsigned long long>(pos);
    }
    void writeQWord(unsigned long long value, size_t pos = 0) override
    {
        writeValue(value, pos);
    }

    long long readSignQWord(size_t pos = 0) const override
    {
        return readValue<long long>(pos);
    }
    void writeSignQWord(long long value, size_t pos = 0) override
    {
        writeValue(value, pos);
    }

    float readFloat(size_t pos = 0) const override
    {
        return readValue<float>(pos);
    }
    void writeFloat(float value, size_t pos = 0) override
    {
        writeValue(value, pos);
    }

    double readDouble(size_t pos = 0) const override
    {
        return readValue<double>(pos);
    }
    void writeDouble(double value, size_t pos = 0) override
    {
        writeValue(value, pos);
    }

    void readBytes(std::vector<unsigned char>& dataRange, size_t count,
                   size_t pos = 0) const override
    {
        readValues(dataRange, count, pos);
    }
    void writeBytes(const std::vector<unsigned char>& dataRange,
                    size_t pos = 0) override
    {
        writeValues(dataRange, pos);
    }

    void readWords(std::vector<unsigned short>& dataRange, size_t count,
                   size_t pos = 0) const override
    {
        readValues(dataRange, count, pos);
    }
    void writeWords(const std::vector<unsigned short>& dataRange,
                    size_t pos = 0) override
    {
        writeValues(dataRange, pos);
    }

    void readDWords(std::vector<unsigned long>& dataRange, size_t count,
                    size_t pos = 0) const override
    {
        readValues(dataRange, count, pos);
    }
    void writeDWords(const std::vector<unsigned long>& dataRange,
                     size_t pos = 0) override
    {
        writeValues(dataRange, pos);
    }

    void readQWords(std::vector<unsigned long long>& dataRange, size_t count,
                    size_t pos = 0) const override
    {
        readValues(dataRange, count, pos);
    }
    void writeQWords(const std::vector<unsigned long long>& dataRange,
                     size_t pos = 0) override
    {
        writeValues(dataRange, pos);
    }

    void readSignBytes(std::vector<char>& dataRange, size_t count,
                       size_t pos = 0) const override
    {
        readValues(dataRange, count, pos);
    }
    void writeSignBytes(const std::vector<char>& dataRange,
                        size_t pos = 0) override
    {
        writeValues(dataRange, pos);
    }

    void readSignWords(std::vector<short>& dataRange, size_t count,
                       size_t pos = 0) const override
    {
        readValues(dataRange, count, pos);
    }
    void writeSignWords(const std::vector<short>& dataRange,
                        size_t pos = 0) override
    {
        writeValues(dataRange, pos);
    }

    void readSignDWords(std::vector<long>& dataRange, size_t count,
                        size_t pos = 0) const override
    {
        readValues(dataRange, count, pos);
    }
    void writeSignDWords(const std::vector<long>& dataRange,
                         size_t pos = 0) override
    {
        writeValues(dataRange, pos);
    }

    void readSignQWords(std::vector<long long>& dataRange, size_t count,
                        size_t pos = 0) const override
    {
        readValues(dataRange, count, pos);
    }
    void writeSignQWords(const std::vector<long long>& dataRange,
                         size_t pos = 0) override
    {
        writeValues(dataRange, pos);
    }

    void readFloats(std::vector<float>& dataRange, size_t count,
                    size_t pos = 0) const override
    {
        readValues(dataRange, count, pos);
    }
    void writeFloats(const std::vector<float>& dataRange,
                     size_t pos = 0) override
    {
        writeValues(dataRange, pos);
    }

    void readDoubles(std::vector<double>& dataRange, size_t count,
                     size_t pos = 0) const override
    {
        readValues(dataRange, count, pos);
    }
    void writeDoubles(const std::vector<double>& dataRange,
                      size_t pos = 0) override
    {
        writeValues(dataRange, pos);
    }

    kdlib::DataAccessorPtr copy(size_t startOffset = 0, size_t length = -1) override
    {
        (void)length;
        pykd4::AutoAcquirePyState gil;
        return kdlib::DataAccessorPtr(
            new PythonSequenceAccessor(sequence_, startPos_ + startOffset));
    }

    std::wstring getLocationAsStr() const override
    {
        return L"python byte sequence";
    }

    kdlib::MEMOFFSET_64 getAddress() const override
    {
        throw kdlib::DbgException("python accessor error");
    }

    kdlib::VarStorage getStorageType() const override
    {
        throw kdlib::DbgException("python accessor error");
    }

    std::wstring getRegisterName() const override
    {
        throw kdlib::DbgException("python accessor error");
    }

private:
    template <typename T>
    T readValue(size_t pos) const
    {
        try {
            pykd4::AutoAcquirePyState gil;
            unsigned long long raw = 0;
            const size_t base = startPos_ + pos * sizeof(T);
            for (size_t i = sizeof(T); i > 0; --i) {
                py::object item = sequence_[py::int_(base + i - 1)];
                raw = (raw << 8) + item.cast<unsigned char>();
            }
            T result;
            std::memcpy(&result, &raw, sizeof(T));
            return result;
        } catch (const py::error_already_set&) {
            throw kdlib::DbgException("python accessor error");
        }
    }

    template <typename T>
    void writeValue(T value, size_t pos)
    {
        try {
            pykd4::AutoAcquirePyState gil;
            unsigned long long raw = 0;
            std::memcpy(&raw, &value, sizeof(T));
            const size_t base = startPos_ + pos * sizeof(T);
            for (size_t i = 0; i < sizeof(T); ++i) {
                sequence_[py::int_(base + i)] =
                    py::int_(static_cast<unsigned char>((raw >> (8 * i)) & 0xFF));
            }
        } catch (const py::error_already_set&) {
            throw kdlib::DbgException("python accessor error");
        }
    }

    template <typename T>
    void readValues(std::vector<T>& dataRange, size_t count, size_t pos) const
    {
        dataRange.resize(count);
        for (size_t i = 0; i < count; ++i)
            dataRange[i] = readValue<T>(pos + i);
    }

    template <typename T>
    void writeValues(const std::vector<T>& dataRange, size_t pos)
    {
        for (size_t i = 0; i < dataRange.size(); ++i)
            writeValue(dataRange[i], pos + i);
    }

    py::object sequence_;
    size_t startPos_;
};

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

    // Reference pykd extracts MEMOFFSET_64 first: for an aggregate typedVar
    // __int__ is its address, so module.typedVar(type, otherTypedVar) copies
    // from that address instead of treating the object as a byte sequence.
    if (py::isinstance<PyTypedVar>(storage)) {
        PyObject* integer = PyNumber_Long(storage.ptr());
        if (!integer)
            throw py::error_already_set();
        const unsigned long long address =
            py::reinterpret_steal<py::object>(integer).cast<unsigned long long>();
        return kdlib::loadTypedVar(type, static_cast<kdlib::MEMOFFSET_64>(address));
    }

    if (py::isinstance<py::str>(storage))
        throw py::type_error("storage must be an address, bytes or a sequence of ints");

    if (!py::isinstance<py::sequence>(storage))
        throw py::type_error("storage must be an address, bytes or a sequence of ints");

    if (py::len(storage) == 0)
        throw py::value_error("empty data storage");

    return kdlib::loadTypedVar(
        type, kdlib::DataAccessorPtr(
                  new PythonSequenceAccessor(py::reinterpret_borrow<py::object>(storage))));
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
    auto typedVarClass = py::class_<PyTypedVar, pykd4::PyNumVariant>(m, "typedVar",
        "Class of non-primitive type object, child class of typeClass")
        .def(py::init([](const std::wstring& name) { return wrap(kdlib::loadTypedVar(name)); }),
             py::arg("arg2"))
        .def(py::init([](const std::wstring& typeName, unsigned long long address) {
                 return wrap(kdlib::loadTypedVar(typeName,
                                                 static_cast<kdlib::MEMOFFSET_64>(address)));
             }),
             py::arg("arg2"), py::arg("arg3"))
        .def(py::init([](const std::wstring& name, const std::wstring& prototype) {
                 return wrap(kdlib::loadTypedVar(name, prototype));
             }),
             py::arg("arg2"), py::arg("arg3"))
        .def(py::init([](const std::wstring& typeName, const py::object& dataStorage) {
                 if (py::isinstance<py::int_>(dataStorage) &&
                     !py::isinstance<py::bool_>(dataStorage))
                     return wrap(kdlib::loadTypedVar(
                         typeName, static_cast<kdlib::MEMOFFSET_64>(
                                       dataStorage.cast<unsigned long long>())));
                 return wrap(loadTypedVarFromStorage(
                     kdlib::loadType(typeName), dataStorage));
             }),
             py::arg("arg2"), py::arg("arg3"))
        .def(py::init([](py::handle typeInfo, const py::object& dataStorage) {
                 return wrap(loadTypedVarFromStorage(
                     getTypeInfoPtr(typeInfo), dataStorage));
             }),
             py::arg("arg2"), py::arg("arg3"))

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
        .def("getLocation", [](PyTypedVar& self) -> py::tuple {
                const kdlib::VarStorage storage = self.var->getStorage();
                py::object location = pykd4::enumFromValue(
                    "Location", static_cast<long long>(storage));
                if (storage == kdlib::RegisterVar)
                    return py::make_tuple(location, self.var->getRegisterName());
                return py::make_tuple(location,
                                      static_cast<unsigned long long>(self.var->getAddress()));
             }, "Return location of the variable as (storage, address/register)")

        .def("field", [](PyTypedVar& self, const std::wstring& name) {
                return wrap(self.var->getElement(name));
             }, py::arg("arg2"), "Return field of structure")
        .def("field", [](PyTypedVar& self, size_t index) {
                return wrap(self.var->getElement(index));
             }, py::arg("arg2"), "Return field of structure or element of array")
        .def("fieldName", [](PyTypedVar& self, size_t index) {
                return self.var->getElementName(index);
             }, py::arg("arg2"), "Return name of a field by index")
        .def("fieldOffset", [](PyTypedVar& self, const std::wstring& name) {
                return elementOffset(*self.var, name);
             }, py::arg("arg2"), "Return target field offset")
        .def("getNumberFields", [](PyTypedVar& self) { return self.var->getElementCount(); })
        .def("hasField", [](PyTypedVar& self, const std::wstring& name) {
                return hasField(*self.var, name);
             }, py::arg("arg2"), "Check if a typedVar object has the specified field")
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
             }, py::arg("arg2"), "Cast variable to the type")
        .def("castTo", [](PyTypedVar& self, py::handle typeInfo) {
                auto type = getTypeInfoPtr(typeInfo);
                return wrap(self.var->castTo(type));
             }, py::arg("arg2"), "Cast variable to the type")

        .def("rawBytes", [](PyTypedVar& self) {
                const auto size = self.var->getSize();
                const auto accessor = kdlib::getCacheAccessor(size);
                self.var->writeBytes(accessor);
                std::vector<unsigned char> bytes;
                accessor->readBytes(bytes, size);
                py::list result;
                for (const auto value : bytes)
                    result.append(static_cast<unsigned int>(value));
                return result;
             }, "Return list of bytes")

        .def("setField", [](PyTypedVar& self, const std::wstring& name, const py::object& value) {
                self.var->setElement(name, kdlib::TypedValue(toVariant(value)));
             }, py::arg("arg2"), py::arg("arg3"), "Set field of structure")
        .def("setField", [](PyTypedVar& self, size_t index, const py::object& value) {
                self.var->setElement(index, kdlib::TypedValue(toVariant(value)));
             }, py::arg("arg2"), py::arg("arg3"), "Set element of array or field by index")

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
             }, py::arg("arg2"), "Check if a typedVar object has the specified method")

        .def("call", [](PyTypedVar& self, py::args args) {
                return callTypedVarObject(self.var, args, 0);
             })
        .def("__call__", [](PyTypedVar& self, py::args args) {
                return callTypedVarObject(self.var, args, 0);
             })

        .def("__getattr__", [](PyTypedVar& self, const std::wstring& name) -> py::object {
                if (name == L"__name__") {
                    PyErr_SetString(PyExc_AttributeError, "no __name__ attribute");
                    throw py::error_already_set();
                }
                try {
                    if (auto field = self.var->getElement(name))
                        return makeTypedVarObject(field);
                } catch (const kdlib::DbgException&) {
                }
                try {
                    if (auto method = self.var->getMethod(name))
                        return makeTypedVarObject(method);
                } catch (const kdlib::DbgException&) {
                }
                PyErr_SetString(PyExc_AttributeError, "typedVar has no such field");
                throw py::error_already_set();
             })
        .def("__getitem__", [](PyTypedVar& self, size_t index) {
                return wrap(self.var->getElement(index));
             }, py::arg("index"))
        .def("__getitem__", [](PyTypedVar& self, const std::wstring& name) -> py::object {
                try {
                    if (auto field = self.var->getElement(name))
                        return makeTypedVarObject(field);
                } catch (const kdlib::DbgException&) {
                }
                try {
                    if (auto method = self.var->getMethod(name))
                        return makeTypedVarObject(method);
                } catch (const kdlib::DbgException&) {
                }
                PyErr_SetString(PyExc_KeyError, "typed var has no such field");
                throw py::error_already_set();
             }, py::arg("name"))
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

    // Free functions: linked lists and counted arrays of typedVar.
    m.def(
        "typedVarList",
        [](unsigned long long address, const std::wstring& typeName,
           const std::wstring& fieldName) {
            return makeTypedVarListObject(kdlib::loadTypedVarList(
                static_cast<kdlib::MEMOFFSET_64>(address), typeName, fieldName));
        },
        py::arg("arg1"), py::arg("arg2"), py::arg("arg3"),
        "Return a list of typedVar instances for a linked list in the target memory");

    m.def(
        "typedVarList",
        [](unsigned long long address, py::handle typeInfo,
           const std::wstring& fieldName) {
            auto type = getTypeInfoPtr(typeInfo);
            return makeTypedVarListObject(kdlib::loadTypedVarList(
                static_cast<kdlib::MEMOFFSET_64>(address), type, fieldName));
        },
        py::arg("arg1"), py::arg("arg2"), py::arg("arg3"),
        "Return a list of typedVar instances for a linked list in the target memory");

    m.def(
        "typedVarArray",
        [](unsigned long long address, const std::wstring& typeName, size_t count) {
            return makeTypedVarListObject(kdlib::loadTypedVarArray(
                static_cast<kdlib::MEMOFFSET_64>(address), typeName, count));
        },
        py::arg("arg1"), py::arg("arg2"), py::arg("arg3"),
        "Return a list of typedVar instances for a counted array in the target memory");

    m.def(
        "typedVarArray",
        [](unsigned long long address, py::handle typeInfo, size_t count) {
            auto type = getTypeInfoPtr(typeInfo);
            return makeTypedVarListObject(kdlib::loadTypedVarArray(
                static_cast<kdlib::MEMOFFSET_64>(address), type, count));
        },
        py::arg("arg1"), py::arg("arg2"), py::arg("arg3"),
        "Return a list of typedVar instances for a counted array in the target memory");

    m.def(
        "containingRecord",
        [](unsigned long long address, const std::wstring& typeName,
           const std::wstring& fieldName) {
            return wrap(kdlib::containingRecord(
                static_cast<kdlib::MEMOFFSET_64>(address), typeName, fieldName));
        },
        py::arg("arg1"), py::arg("arg2"), py::arg("arg3"),
        "Return typedVar for the record that contains the given field address");

    m.def(
        "containingRecord",
        [](unsigned long long address, py::handle typeInfo,
           const std::wstring& fieldName) {
            auto type = getTypeInfoPtr(typeInfo);
            return wrap(kdlib::containingRecord(
                static_cast<kdlib::MEMOFFSET_64>(address), type, fieldName));
        },
        py::arg("arg1"), py::arg("arg2"), py::arg("arg3"),
        "Return typedVar for the record that contains the given field address");
}
