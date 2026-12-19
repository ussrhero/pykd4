// Hand-written implementation of pykd symbol/type providers (batch 4b).
//
// Provider and iterator semantics follow the reference pykd:
//  - symbolIterator yields (name, offset, typeInfo)
//  - typeInfoProviderIterator yields typeInfo
//  - both implement __iter__/__next__ and raise StopIteration at the end.

#include <pybind11/pybind11.h>

#include "gil.h"

#include <kdlib/kdlib.h>

#include <string>

namespace py = pybind11;

// Implemented in src/typeinfo_impl.cpp.
py::object makeTypeInfoObject(const kdlib::TypeInfoPtr& type);

namespace {

struct PySymbolProvider
{
    kdlib::SymbolProviderPtr provider;
};

struct PySymbolIterator
{
    kdlib::SymbolEnumeratorPtr enumerator;
};

struct PyTypeInfoProvider
{
    kdlib::TypeInfoProviderPtr provider;
};

struct PyTypeIterator
{
    kdlib::TypeInfoEnumeratorPtr enumerator;
};

}  // namespace

// Used by evalExpr(typeProvider) in src/expr_impl.cpp.
kdlib::TypeInfoProviderPtr getTypeInfoProviderPtr(py::handle object)
{
    return py::cast<PyTypeInfoProvider&>(object).provider;
}

void register_providers(py::module_& m)
{
    py::class_<PySymbolIterator>(m, "symbolIterator", "Iterator for symbols")
        .def("__iter__", [](PySymbolIterator& self) -> PySymbolIterator& { return self; },
             py::return_value_policy::reference_internal)
        .def("__next__", [](PySymbolIterator& self) -> py::object {
                if (!self.enumerator->Next())
                    throw py::stop_iteration();

                const auto name = self.enumerator->getName();
                const auto offset = self.enumerator->getOffset();
                const auto type = self.enumerator->getType();
                return py::make_tuple(name, static_cast<unsigned long long>(offset),
                                      makeTypeInfoObject(type));
             });

    py::class_<PyTypeIterator>(m, "typeInfoProviderIterator", "Iterator for type provider")
        .def("__iter__", [](PyTypeIterator& self) -> PyTypeIterator& { return self; },
             py::return_value_policy::reference_internal)
        .def("__next__", [](PyTypeIterator& self) -> py::object {
                const auto type = self.enumerator->Next();
                if (!type)
                    throw py::stop_iteration();
                return makeTypeInfoObject(type);
             });

    py::class_<PySymbolProvider>(m, "symbolProvider",
                                 "Get abstract access to different type info sources")
        .def("iter", [](PySymbolProvider& self, const std::wstring& mask) {
                return PySymbolIterator{self.provider->getSymbolEnumerator(mask)};
             }, py::arg("arg2") = L"", "Return symbol iterator with the specified mask")
        .def("__iter__", [](PySymbolProvider& self) {
                return PySymbolIterator{self.provider->getSymbolEnumerator()};
             });

    py::class_<PyTypeInfoProvider>(m, "typeInfoProvider",
                                    "Get abstract access to different type info sources")
        .def("getTypeByName", [](PyTypeInfoProvider& self, const std::wstring& name) {
                return makeTypeInfoObject(self.provider->getTypeByName(name));
             }, py::arg("arg2"), "Get type info by its name")
        .def("typeIterator", [](PyTypeInfoProvider& self, const std::wstring& mask) {
                return PyTypeIterator{self.provider->getTypeEnumerator(mask)};
             }, py::arg("arg2") = L"", "Return type iterator with the specified mask")
        .def("__iter__", [](PyTypeInfoProvider& self) {
                return PyTypeIterator{self.provider->getTypeEnumerator()};
             })
        .def("__getattr__", [](PyTypeInfoProvider& self, const std::wstring& name) -> py::object {
                try {
                    return makeTypeInfoObject(self.provider->getTypeByName(name));
                } catch (const kdlib::DbgException&) {
                    throw py::attribute_error("no such type");
                }
             });

    m.def("getSymbolProviderFromSource",
          [](const std::wstring& source, const std::wstring& options) {
              kdlib::SymbolProviderPtr provider;
              {
                  pykd4::AutoRestorePyState release;
                  provider = kdlib::getSymbolProviderFromSource(source, options);
              }
              return PySymbolProvider{provider};
          },
          py::arg("sourceCode"), py::arg("compileOptions") = L"",
          "Return a symbol provider for the given source code");

    m.def("getTypeInfoProviderFromSource",
          [](const std::wstring& source, const std::wstring& options) {
              kdlib::TypeInfoProviderPtr provider;
              {
                  pykd4::AutoRestorePyState release;
                  provider = kdlib::getTypeInfoProviderFromSource(source, options);
              }
              return PyTypeInfoProvider{provider};
          },
          py::arg("sourceCode"), py::arg("compileOptions") = L"",
          "Return a type info provider for the given source code");

    m.def("getTypeInfoProviderFromPdb",
          [](const std::wstring& pdbFile, unsigned long long loadBase) {
              kdlib::TypeInfoProviderPtr provider;
              {
                  pykd4::AutoRestorePyState release;
                  provider = kdlib::getTypeInfoProviderFromPdb(
                      pdbFile, static_cast<kdlib::MEMOFFSET_64>(loadBase));
              }
              return PyTypeInfoProvider{provider};
          },
          py::arg("filePath"), py::arg("baseOffset") = 0,
          "Return a type info provider for the given PDB file");
}
