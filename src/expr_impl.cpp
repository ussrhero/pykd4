// Hand-written implementation of pykd.expr / pykd.evalExpr (batch 6b).

#include <pybind11/pybind11.h>

#include <kdlib/kdlib.h>

#include <string>

namespace py = pybind11;

// Implemented in src/typedvar_impl.cpp.
py::object makeTypedVarObject(const kdlib::TypedVarPtr& var);

namespace {

[[noreturn]] void notImplemented(const char* what)
{
    PyErr_Format(PyExc_NotImplementedError, "%s is not implemented yet", what);
    throw py::error_already_set();
}

py::object numVariantToPython(const kdlib::NumVariant& value)
{
    if (value.isInteger()) {
        if (value.isSigned())
            return py::int_(value.asLongLong());
        return py::int_(value.asULongLong());
    }
    return py::float_(value.asDouble());
}

}  // namespace

void register_expr(py::module_& m)
{
    m.def("expr", [](const std::wstring& expression, bool cplusplus) {
            return numVariantToPython(kdlib::evaluate(expression, cplusplus));
         },
         py::arg("expression"), py::arg("cplusplus") = false,
         "Evaluate a WinDbg expression and return its numeric value");

    m.def("evalExpr",
          [](const std::wstring& expression, const py::object& scope,
             const py::object& typeProvider) {
              if (!scope.is_none())
                  notImplemented("evalExpr with a custom scope");
              if (!typeProvider.is_none())
                  notImplemented("evalExpr with a custom type provider");

              return makeTypedVarObject(kdlib::evalExpr(expression).get());
          },
          py::arg("expression"), py::arg("scope") = py::none(),
          py::arg("typeProvider") = py::none(),
          "Evaluate a C++ expression and return a typedVar");
}
