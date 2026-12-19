// Hand-written implementation of pykd.numVariant.
//
// The reference pykd registers numVariant without a public constructor and
// implements arithmetic by converting the value to a Python int/float and then
// letting Python do the operation. pykd4 keeps the same semantics and also
// allows construction from int/float/bool (a superset: the legacy tests expect
// it, the reference simply never enabled it).

#include <pybind11/pybind11.h>

#include <kdlib/kdlib.h>

#include "numvariant.h"

namespace py = pybind11;

namespace {

using pykd4::PyNumVariant;

[[noreturn]] void raiseOverflow(const char* message)
{
    PyErr_SetString(PyExc_OverflowError, message);
    throw py::error_already_set();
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
            raiseOverflow("int too big to convert");
        }
        variant.setULongLong(unsignedValue);
        return variant;
    }

    throw py::type_error("failed convert argument");
}

py::object toPython(const PyNumVariant& self)
{
    const kdlib::NumVariant value = self.getValue();
    if (value.isInteger()) {
        if (value.isSigned())
            return py::int_(value.asLongLong());
        return py::int_(value.asULongLong());
    }
    return py::float_(value.asDouble());
}

template <class BinaryOp>
py::object binary(const PyNumVariant& self, const py::object& other, BinaryOp op, bool reverse)
{
    py::object left = toPython(self);
    PyObject* result = reverse ? op(other.ptr(), left.ptr()) : op(left.ptr(), other.ptr());
    if (!result)
        throw py::error_already_set();
    return py::reinterpret_steal<py::object>(result);
}

template <class UnaryOp>
py::object unary(const PyNumVariant& self, UnaryOp op)
{
    py::object value = toPython(self);
    PyObject* result = op(value.ptr());
    if (!result)
        throw py::error_already_set();
    return py::reinterpret_steal<py::object>(result);
}

py::object richCompare(const PyNumVariant& self, const py::object& other, int operation)
{
    py::object value = toPython(self);
    PyObject* result = PyObject_RichCompare(value.ptr(), other.ptr(), operation);
    if (!result)
        throw py::error_already_set();
    return py::reinterpret_steal<py::object>(result);
}

}  // namespace

// Used by popStack() in src/stack_impl.cpp.
py::object makeNumVariantObject(const kdlib::NumVariant& value)
{
    return py::cast(PyNumVariant{value});
}

void register_variant(py::module_& m)
{
    py::class_<PyNumVariant>(m, "numVariant", "Numeric value: integer or floating point")
        .def(py::init([](const py::object& value) { return PyNumVariant{toVariant(value)}; }),
             py::arg("value"))

        .def("isInteger", [](PyNumVariant& self) { return self.getValue().isInteger(); },
             "Return True for integer values")

        .def("__eq__", [](PyNumVariant& self, const py::object& other) {
                return richCompare(self, other, Py_EQ);
             }, py::is_operator())
        .def("__ne__", [](PyNumVariant& self, const py::object& other) {
                return richCompare(self, other, Py_NE);
             }, py::is_operator())
        .def("__lt__", [](PyNumVariant& self, const py::object& other) {
                return richCompare(self, other, Py_LT);
             }, py::is_operator())
        .def("__gt__", [](PyNumVariant& self, const py::object& other) {
                return richCompare(self, other, Py_GT);
             }, py::is_operator())
        .def("__le__", [](PyNumVariant& self, const py::object& other) {
                return richCompare(self, other, Py_LE);
             }, py::is_operator())
        .def("__ge__", [](PyNumVariant& self, const py::object& other) {
                return richCompare(self, other, Py_GE);
             }, py::is_operator())

        .def("__add__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_Add, false);
             }, py::is_operator())
        .def("__radd__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_Add, true);
             }, py::is_operator())
        .def("__sub__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_Subtract, false);
             }, py::is_operator())
        .def("__rsub__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_Subtract, true);
             }, py::is_operator())
        .def("__mul__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_Multiply, false);
             }, py::is_operator())
        .def("__rmul__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_Multiply, true);
             }, py::is_operator())
        .def("__truediv__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_TrueDivide, false);
             }, py::is_operator())
        .def("__rtruediv__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_TrueDivide, true);
             }, py::is_operator())
        .def("__floordiv__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_FloorDivide, false);
             }, py::is_operator())
        .def("__rfloordiv__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_FloorDivide, true);
             }, py::is_operator())
        .def("__mod__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_Remainder, false);
             }, py::is_operator())
        .def("__rmod__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_Remainder, true);
             }, py::is_operator())
        .def("__lshift__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_Lshift, false);
             }, py::is_operator())
        .def("__rlshift__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_Lshift, true);
             }, py::is_operator())
        .def("__rshift__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_Rshift, false);
             }, py::is_operator())
        .def("__rrshift__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_Rshift, true);
             }, py::is_operator())
        .def("__and__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_And, false);
             }, py::is_operator())
        .def("__rand__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_And, true);
             }, py::is_operator())
        .def("__or__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_Or, false);
             }, py::is_operator())
        .def("__ror__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_Or, true);
             }, py::is_operator())
        .def("__xor__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_Xor, false);
             }, py::is_operator())
        .def("__rxor__", [](PyNumVariant& self, const py::object& other) {
                return binary(self, other, PyNumber_Xor, true);
             }, py::is_operator())

        .def("__neg__", [](PyNumVariant& self) { return unary(self, PyNumber_Negative); },
             py::is_operator())
        .def("__pos__", [](PyNumVariant& self) { return unary(self, PyNumber_Positive); },
             py::is_operator())
        .def("__invert__", [](PyNumVariant& self) { return unary(self, PyNumber_Invert); },
             py::is_operator())

        .def("__bool__", [](PyNumVariant& self) {
                py::object value = toPython(self);
                const int result = PyObject_IsTrue(value.ptr());
                if (result < 0)
                    throw py::error_already_set();
                return result != 0;
             })
        .def("__int__", [](PyNumVariant& self) { return unary(self, PyNumber_Long); })
        .def("__float__", [](PyNumVariant& self) { return unary(self, PyNumber_Float); })
        .def("__index__", [](PyNumVariant& self) { return unary(self, PyNumber_Index); })
        .def("__hash__", [](PyNumVariant& self) {
                py::object value = toPython(self);
                const Py_hash_t hash = PyObject_Hash(value.ptr());
                if (hash == -1 && PyErr_Occurred())
                    throw py::error_already_set();
                return static_cast<long long>(hash);
             })
        .def("__str__", [](PyNumVariant& self) { return self.getValue().asStr(); })
        .def("__repr__", [](PyNumVariant& self) { return self.getValue().asStr(); });
}
