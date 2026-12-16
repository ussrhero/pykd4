// Hand-written implementation of pykd call functions (batch 8c):
// callFunctionByPtr, callFunctionByAddr, callFunctionRaw and typedVar.call().

#include <pybind11/pybind11.h>

#include "gil.h"

#include <kdlib/kdlib.h>

#include <string>

namespace py = pybind11;

// Implemented in src/typedvar_impl.cpp.
kdlib::TypedVarPtr getTypedVarPtr(py::handle object);

// Implemented in src/typeinfo_impl.cpp.
kdlib::TypeInfoPtr getTypeInfoPtr(py::handle object);

namespace {

py::object numVariantToPython(const kdlib::NumVariant& value)
{
    if (value.isInteger()) {
        if (value.isSigned())
            return py::int_(value.asLongLong());
        return py::int_(value.asULongLong());
    }
    return py::float_(value.asDouble());
}

kdlib::NumVariant toVariant(py::handle object)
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

kdlib::TypedValue toTypedValue(py::handle object)
{
    try {
        return kdlib::TypedValue(getTypedVarPtr(object));
    } catch (const py::cast_error&) {
        // not a typedVar object
    }
    return kdlib::TypedValue(toVariant(object));
}

kdlib::TypedValueList toTypedValueList(py::args args, size_t start)
{
    kdlib::TypedValueList values;
    for (size_t i = start; i < args.size(); ++i)
        values.push_back(toTypedValue(args[i]));
    return values;
}

}  // namespace

// Used by evalExpr scope values in src/expr_impl.cpp.
kdlib::TypedValue makeTypedValue(py::handle object)
{
    return toTypedValue(object);
}

py::object callTypedVarObject(const kdlib::TypedVarPtr& function, py::args args, size_t start)
{
    auto func = function;
    if (func->getType()->isPointer())
        func = func->deref();

    const auto values = toTypedValueList(args, start);
    kdlib::TypedValue result;
    {
        pykd4::AutoRestorePyState release;
        result = func->call(values);
    }
    if (result.getType()->isVoid())
        return py::none();
    return numVariantToPython(result.getValue());
}

void register_call(py::module_& m)
{
    m.def("callFunctionByPtr", [](py::args args) -> py::object {
            if (args.empty())
                throw py::type_error("callFunctionByPtr expects a function object");
            return callTypedVarObject(getTypedVarPtr(args[0]), args, 1);
         });

    m.def("callFunctionByAddr", [](py::args args) -> py::object {
            if (args.size() < 2)
                throw py::type_error("callFunctionByAddr expects (typeInfo, address, ...)");

            const auto typeInfo = getTypeInfoPtr(args[0]);
            const auto address =
                args[1].cast<unsigned long long>();
            kdlib::TypedVarPtr function;
            {
                pykd4::AutoRestorePyState release;
                function = kdlib::loadTypedVar(
                    typeInfo, static_cast<kdlib::MEMOFFSET_64>(address));
            }
            return callTypedVarObject(function, args, 2);
         });

    m.def("callFunctionRaw", [](py::args args, py::kwargs kwargs) -> py::object {
            if (args.empty())
                throw py::type_error("callFunctionRaw expects an address");

            const auto address = args[0].cast<unsigned long long>();
            auto convention = kdlib::CallConv_NearC;
            if (kwargs.contains("callingConvention"))
                convention = static_cast<kdlib::CallingConventionType>(
                    kwargs["callingConvention"].cast<int>());

            const auto values = toTypedValueList(args, 1);
            kdlib::TypedValue result;
            {
                pykd4::AutoRestorePyState release;
                result = kdlib::callRaw(
                    static_cast<kdlib::MEMOFFSET_64>(address), convention, values);
            }
            if (result.getType()->isVoid())
                return py::none();
            return numVariantToPython(result.getValue());
         });
}
