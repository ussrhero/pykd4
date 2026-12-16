// Hand-written implementation of pykd.expr / pykd.evalExpr (batch 6b).

#include <pybind11/pybind11.h>

#include "gil.h"

#include <kdlib/kdlib.h>

#include <string>

namespace py = pybind11;

// Implemented in src/typedvar_impl.cpp.
py::object makeTypedVarObject(const kdlib::TypedVarPtr& var);

// Implemented in src/call_impl.cpp.
kdlib::TypedValue makeTypedValue(py::handle object);

// Implemented in src/providers_impl.cpp.
kdlib::TypeInfoProviderPtr getTypeInfoProviderPtr(py::handle object);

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

// kdlib::Scope backed by a Python mapping (dict or any object with __getitem__).
class PyScope : public kdlib::Scope
{
public:
    explicit PyScope(py::object scope) : m_scope(std::move(scope)) {}

    kdlib::TypedValue get(const std::wstring& varName) const override
    {
        pykd4::AutoAcquirePyState gil;
        return makeTypedValue(m_scope[py::cast(varName)]);
    }

    bool find(const std::wstring& varName, kdlib::TypedValue& value) const override
    {
        pykd4::AutoAcquirePyState gil;
        try {
            value = makeTypedValue(m_scope[py::cast(varName)]);
            return true;
        } catch (const py::error_already_set&) {
            return false;
        }
    }

private:
    py::object m_scope;
};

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
              kdlib::ScopePtr scopePtr =
                  scope.is_none() ? kdlib::getDefaultScope()
                                  : kdlib::ScopePtr(new PyScope(scope));
              kdlib::TypeInfoProviderPtr provider =
                  typeProvider.is_none() ? kdlib::getDefaultTypeInfoProvider()
                                         : getTypeInfoProviderPtr(typeProvider);

              return makeTypedVarObject(kdlib::evalExpr(expression, scopePtr, provider).get());
          },
          py::arg("expression"), py::arg("scope") = py::none(),
          py::arg("typeProvider") = py::none(),
          "Evaluate a C++ expression and return a typedVar");
}
