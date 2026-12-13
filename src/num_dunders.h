// Shared registration of numVariant-style special methods for classes that
// inherit kdlib::NumConvertable in the reference API (module, typeInfo,
// typedVar).

#pragma once

#include <pybind11/pybind11.h>

#include <kdlib/kdlib.h>

namespace py = pybind11;

namespace pykd4 {

inline py::object numVariantToPython(const kdlib::NumVariant& value)
{
    if (value.isInteger()) {
        if (value.isSigned())
            return py::int_(value.asLongLong());
        return py::int_(value.asULongLong());
    }
    return py::float_(value.asDouble());
}

inline bool numVariantIsZero(const kdlib::NumVariant& value)
{
    if (value.isInteger()) {
        if (value.isSigned())
            return value.asLongLong() == 0;
        return value.asULongLong() == 0;
    }
    return value.asDouble() == 0.0;
}

inline py::object checked(PyObject* object)
{
    if (!object)
        throw py::error_already_set();
    return py::reinterpret_steal<py::object>(object);
}

template <typename PyT, typename Class, typename Getter>
void addNumVariantDunders(Class& cls, Getter getValue)
{
    const auto valueOf = [getValue](PyT& self) {
        return numVariantToPython(getValue(self));
    };

    const auto rich = [valueOf](PyT& self, const py::object& other, int operation) {
        return checked(PyObject_RichCompare(valueOf(self).ptr(), other.ptr(), operation));
    };
    const auto binary = [valueOf](PyT& self, const py::object& other, PyObject* (*op)(PyObject*,
                                                                                   PyObject*),
                                  bool reverse) {
        py::object value = valueOf(self);
        return checked(reverse ? op(other.ptr(), value.ptr()) : op(value.ptr(), other.ptr()));
    };
    const auto unary = [valueOf](PyT& self, PyObject* (*op)(PyObject*)) {
        py::object value = valueOf(self);
        return checked(op(value.ptr()));
    };

    cls.def("__eq__", [valueOf](PyT& self, const py::object& other) -> py::object {
        try {
            return checked(PyObject_RichCompare(valueOf(self).ptr(), other.ptr(), Py_EQ));
        } catch (const kdlib::DbgException&) {
            return py::bool_(false);
        }
    }, py::is_operator());
    cls.def("__ne__", [valueOf](PyT& self, const py::object& other) -> py::object {
        try {
            return checked(PyObject_RichCompare(valueOf(self).ptr(), other.ptr(), Py_NE));
        } catch (const kdlib::DbgException&) {
            return py::bool_(true);
        }
    }, py::is_operator());
    cls.def("__lt__", [rich](PyT& self, const py::object& other) {
        return rich(self, other, Py_LT);
    }, py::is_operator());
    cls.def("__gt__", [rich](PyT& self, const py::object& other) {
        return rich(self, other, Py_GT);
    }, py::is_operator());
    cls.def("__le__", [rich](PyT& self, const py::object& other) {
        return rich(self, other, Py_LE);
    }, py::is_operator());
    cls.def("__ge__", [rich](PyT& self, const py::object& other) {
        return rich(self, other, Py_GE);
    }, py::is_operator());

    cls.def("__add__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_Add, false);
    }, py::is_operator());
    cls.def("__radd__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_Add, true);
    }, py::is_operator());
    cls.def("__sub__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_Subtract, false);
    }, py::is_operator());
    cls.def("__rsub__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_Subtract, true);
    }, py::is_operator());
    cls.def("__mul__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_Multiply, false);
    }, py::is_operator());
    cls.def("__rmul__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_Multiply, true);
    }, py::is_operator());
    cls.def("__truediv__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_TrueDivide, false);
    }, py::is_operator());
    cls.def("__rtruediv__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_TrueDivide, true);
    }, py::is_operator());
    cls.def("__floordiv__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_FloorDivide, false);
    }, py::is_operator());
    cls.def("__rfloordiv__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_FloorDivide, true);
    }, py::is_operator());
    cls.def("__mod__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_Remainder, false);
    }, py::is_operator());
    cls.def("__rmod__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_Remainder, true);
    }, py::is_operator());
    cls.def("__lshift__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_Lshift, false);
    }, py::is_operator());
    cls.def("__rlshift__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_Lshift, true);
    }, py::is_operator());
    cls.def("__rshift__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_Rshift, false);
    }, py::is_operator());
    cls.def("__rrshift__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_Rshift, true);
    }, py::is_operator());
    cls.def("__and__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_And, false);
    }, py::is_operator());
    cls.def("__rand__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_And, true);
    }, py::is_operator());
    cls.def("__or__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_Or, false);
    }, py::is_operator());
    cls.def("__ror__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_Or, true);
    }, py::is_operator());
    cls.def("__xor__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_Xor, false);
    }, py::is_operator());
    cls.def("__rxor__", [binary](PyT& self, const py::object& other) {
        return binary(self, other, PyNumber_Xor, true);
    }, py::is_operator());

    cls.def("__neg__", [unary](PyT& self) { return unary(self, PyNumber_Negative); },
            py::is_operator());
    cls.def("__pos__", [unary](PyT& self) { return unary(self, PyNumber_Positive); },
            py::is_operator());
    cls.def("__invert__", [unary](PyT& self) { return unary(self, PyNumber_Invert); },
            py::is_operator());

    cls.def("__int__", [unary](PyT& self) { return unary(self, PyNumber_Long); });
    cls.def("__float__", [unary](PyT& self) { return unary(self, PyNumber_Float); });
    cls.def("__index__", [unary](PyT& self) { return unary(self, PyNumber_Index); });
    cls.def("__hash__", [valueOf](PyT& self) {
        const Py_hash_t hash = PyObject_Hash(valueOf(self).ptr());
        if (hash == -1 && PyErr_Occurred())
            throw py::error_already_set();
        return static_cast<long long>(hash);
    });

    cls.def("__bool__", [getValue](PyT& self) { return !numVariantIsZero(getValue(self)); });
}

}  // namespace pykd4
