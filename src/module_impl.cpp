// Hand-written implementation of pykd.module (ported from the reference pykd).
//
// The class wraps a kdlib::ModulePtr. Methods whose result types are already
// implemented (addresses, names, symbols, versions) work; methods that need
// typedVar/typeInfo return NotImplementedError for now. Every public member of
// the reference class is registered, so the API parity test stays green.

#include <pybind11/pybind11.h>

#include <kdlib/kdlib.h>

#include "numvariant.h"

#include <iomanip>
#include <set>
#include <sstream>
#include <string>
#include <utility>

namespace py = pybind11;

// Implemented in src/typeinfo_impl.cpp.
py::object makeTypeInfoObject(const kdlib::TypeInfoPtr& type);
kdlib::TypeInfoPtr getTypeInfoPtr(py::handle object);

// Implemented in src/typedvar_impl.cpp.
py::object makeTypedVarObject(const kdlib::TypedVarPtr& var);
py::list makeTypedVarListObject(const kdlib::TypedVarList& vars);
kdlib::TypedVarPtr loadTypedVarFromStorage(const kdlib::TypeInfoPtr& type, py::handle storage);

namespace {

[[noreturn]] void notImplemented(const char* what)
{
    PyErr_Format(PyExc_NotImplementedError, "%s is not implemented yet", what);
    throw py::error_already_set();
}

struct PyModule : pykd4::PyNumVariant
{
    kdlib::ModulePtr module;

    explicit PyModule(kdlib::ModulePtr module_) : module(std::move(module_)) {}

    kdlib::NumVariant getValue() const override { return module->getValue(); }
};

struct PyFixedFileInfo
{
    kdlib::FixedFileInfo info{};
};

bool containsSymbol(kdlib::Module& module, const std::wstring& name)
{
    if (!module.enumSymbols(name).empty())
        return true;
    return !module.enumTypes(name).empty();
}

}  // namespace

// Used by targetProcess::modules()/getModule*() in src/process_impl.cpp.
py::object makeModuleObject(const kdlib::ModulePtr& module)
{
    return py::cast(PyModule{module});
}

void register_module(py::module_& m)
{
    auto moduleClass = py::class_<PyModule, pykd4::PyNumVariant>(
        m, "module", "Class representing executable module")
        // module(name) and module(offset) are the two reference constructors.
        .def(
            py::init([](const std::wstring& name) { return PyModule{kdlib::loadModule(name)}; }),
            py::arg("arg2"))
        .def(
            py::init([](unsigned long long offset) {
                return PyModule{kdlib::loadModule(static_cast<kdlib::MEMOFFSET_64>(offset))};
            }),
            py::arg("arg2"))

        .def("begin", [](PyModule& self) { return static_cast<unsigned long long>(self.module->getBase()); },
             "Return start address of the module")
        .def("end", [](PyModule& self) { return static_cast<unsigned long long>(self.module->getEnd()); },
             "Return end address of the module")
        .def("size", [](PyModule& self) { return static_cast<unsigned long long>(self.module->getSize()); },
             "Return size of the module")
        .def("name", [](PyModule& self) { return self.module->getName(); }, "Return name of the module")
        .def("image", [](PyModule& self) { return self.module->getImageName(); },
             "Return name of the image of the module")
        .def("symfile", [](PyModule& self) { return self.module->getSymFile(); },
             "Return the full path to the module's symbol information")
        .def("reload", [](PyModule& self) { self.module->reloadSymbols(); },
             "(Re)load symbols for the module")

        .def("offset", [](PyModule& self, const std::wstring& symbol) {
                return static_cast<unsigned long long>(self.module->getSymbolVa(symbol));
             },
             py::arg("arg2"), "Return offset of the symbol")
        .def("rva", [](PyModule& self, const std::wstring& symbol) {
                return static_cast<unsigned long>(self.module->getSymbolRva(symbol));
             },
             py::arg("arg2"), "Return rva of the symbol")
        .def("sizeof", [](PyModule& self, const std::wstring& symbol) {
                return static_cast<unsigned long long>(self.module->getSymbolSize(symbol));
             },
             py::arg("arg2"), "Return a size of the type or variable")
        .def("hasSymbol", [](PyModule& self, const std::wstring& symbol) {
                return containsSymbol(*self.module, symbol);
             },
             py::arg("arg2"), "Check if a module has the specified symbol")

        .def("findSymbol", [](PyModule& self, unsigned long long offset, bool showDisplacement) {
                kdlib::MEMDISPLACEMENT displacement = 0;
                std::wstring symbol = self.module->findSymbol(offset, displacement);
                if (!showDisplacement || displacement == 0)
                    return symbol;

                std::wstringstream stream;
                stream << symbol;
                if (displacement > 0)
                    stream << L'+' << std::hex << displacement;
                else
                    stream << L'-' << std::hex << -displacement;
                return stream.str();
             },
             py::arg("offset"), py::arg("showDisplacement") = true,
             "Return symbol name by virtual address")
        .def("findSymbolAndDisp", [](PyModule& self, unsigned long long offset) {
                kdlib::MEMDISPLACEMENT displacement = 0;
                std::wstring symbol = self.module->findSymbol(offset, displacement);
                return py::make_tuple(symbol, displacement);
             },
             py::arg("arg2"), "Return tuple(symbol_name, displacement) by virtual address")

        .def("enumSymbols", [](PyModule& self, const std::wstring& mask) {
                py::list result;
                std::set<std::pair<std::wstring, unsigned long long>> seen;
                for (const auto& item : self.module->enumSymbols(mask)) {
                    const auto offset = static_cast<unsigned long long>(item.second);
                    if (!seen.emplace(item.first, offset).second)
                        continue;
                    result.append(py::make_tuple(item.first, offset));
                }
                return result;
             },
             py::arg("mask") = L"*", "Return list of tuple ( symbolname, offset )")
        .def("enumTypes", [](PyModule& self, const std::wstring& mask) {
                py::list result;
                for (const auto& name : self.module->enumTypes(mask))
                    result.append(name);
                return result;
             },
             py::arg("mask") = L"*", "Return list of types name")

        .def("checksum", [](PyModule& self) { return self.module->getCheckSum(); },
             "Return a image file checksum: IMAGE_OPTIONAL_HEADER.CheckSum")
        .def("timestamp", [](PyModule& self) { return self.module->getTimeDataStamp(); },
             "Return a low 32 bits of the time stamp of the image")
        .def("unloaded", [](PyModule& self) { return self.module->isUnloaded(); },
             "Returns a flag that the module was unloaded")
        .def("um", [](PyModule& self) { return self.module->isUserMode(); },
             "Returns a flag that the module is a user-mode module")

        .def("queryVersion", [](PyModule& self, const std::string& value) {
                return self.module->getVersionInfo(value);
             },
             py::arg("arg2"), "Return string from the module's version resources")
        .def("getVersion", [](PyModule& self) {
                unsigned long major = 0, minor = 0, revision = 0, build = 0;
                self.module->getFileVersion(major, minor, revision, build);
                return py::make_tuple(major, minor, revision, build);
             },
             "Return tuple of the module's file version")

        // --- not ported yet: need typeInfo / typedVar / FixedFileInfo ---
        .def("type", [](PyModule& self, const std::wstring& name) {
                return makeTypeInfoObject(kdlib::loadType(self.module->getSymbolScope(), name));
             },
             py::arg("arg2"), "Return typeInfo class by type name")
        .def("typedVar", [](PyModule& self, unsigned long long offset) {
                return makeTypedVarObject(self.module->getTypedVarByAddr(
                    static_cast<kdlib::MEMOFFSET_64>(offset)));
             },
             py::arg("arg2"), "Return a typedVar class instance by address")
        .def("typedVar", [](PyModule& self, const std::wstring& symbolName) {
                return makeTypedVarObject(self.module->getTypedVarByName(symbolName));
             },
             py::arg("arg2"), "Return a typedVar class instance by symbol name")
        .def("typedVar", [](PyModule& self, const std::wstring& symbolName,
                            const std::wstring& prototype) {
                return makeTypedVarObject(
                    self.module->getTypedVarWithPrototype(symbolName, prototype));
             },
             py::arg("arg2"), py::arg("arg3"),
             "Return a typedVar class instance with the given prototype")
        .def("typedVar", [](PyModule& self, const std::wstring& typeName,
                            const py::object& storage) {
                const auto type = kdlib::loadType(self.module->getSymbolScope(), typeName);
                return makeTypedVarObject(loadTypedVarFromStorage(type, storage));
             },
             py::arg("arg2"), py::arg("arg3"),
             "Load a typedVar of the given type from an address or a data buffer")
        .def("typedVarList", [](PyModule& self, unsigned long long offset,
                                const std::wstring& typeName, const std::wstring& fieldName) {
                return makeTypedVarListObject(self.module->loadTypedVarList(
                    static_cast<kdlib::MEMOFFSET_64>(offset), typeName, fieldName));
             },
             py::arg("arg2"), py::arg("arg3"), py::arg("arg4"),
             "Return a list of typedVar instances for a linked list in the target memory")
        .def("typedVarArray", [](PyModule& self, unsigned long long offset,
                                 const std::wstring& typeName, size_t count) {
                return makeTypedVarListObject(self.module->loadTypedVarArray(
                    static_cast<kdlib::MEMOFFSET_64>(offset), typeName, count));
             },
             py::arg("arg2"), py::arg("arg3"), py::arg("arg4"),
             "Return a list of typedVar instances for a counted array in the target memory")
        .def("containingRecord", [](PyModule& self, unsigned long long offset,
                                    const std::wstring& typeName, const std::wstring& fieldName) {
                return makeTypedVarObject(self.module->containingRecord(
                    static_cast<kdlib::MEMOFFSET_64>(offset), typeName, fieldName));
             },
             py::arg("arg2"), py::arg("arg3"), py::arg("arg4"),
             "Return typedVar for the record that contains the given field address")
        .def("containingRecord", [](PyModule&, unsigned long long offset, py::handle typeInfo,
                                    const std::wstring& fieldName) {
                auto type = getTypeInfoPtr(typeInfo);
                return makeTypedVarObject(kdlib::containingRecord(
                    static_cast<kdlib::MEMOFFSET_64>(offset), type, fieldName));
             },
             py::arg("arg2"), py::arg("arg3"), py::arg("arg4"),
             "Return typedVar for the record that contains the given field address")
        .def("getFixedFileInfo", [](PyModule& self) {
                PyFixedFileInfo info;
                self.module->getFixedFileInfo(info.info);
                return info;
             },
             "Return version information for the module file")
        // Reference behaviour: attribute/item lookup returns the symbol offset,
        // then falls back to a typeInfo, then raises.
        .def("__getattr__", [](PyModule& self, const std::wstring& name) -> py::object {
                try {
                    return py::int_(self.module->getSymbolVa(name));
                } catch (const kdlib::DbgException&) {
                }
                try {
                    return makeTypeInfoObject(self.module->getTypeByName(name));
                } catch (const kdlib::DbgException&) {
                }
                PyErr_SetString(PyExc_AttributeError, "module has no such symbol or type");
                throw py::error_already_set();
             })
        .def("__getitem__", [](PyModule& self, const std::wstring& name) -> py::object {
                try {
                    return py::int_(self.module->getSymbolVa(name));
                } catch (const kdlib::DbgException&) {
                }
                try {
                    return makeTypeInfoObject(self.module->getTypeByName(name));
                } catch (const kdlib::DbgException&) {
                }
                PyErr_SetString(PyExc_KeyError, "module has no such symbol or type");
                throw py::error_already_set();
             })
        .def("__contains__", [](PyModule& self, const std::wstring& name) {
                return containsSymbol(*self.module, name);
             })
        .def("__str__", [](PyModule& self) {
                std::wstringstream stream;
                stream << L"Module: " << self.module->getName() << L'\n';
                stream << L"Start: " << std::hex << self.module->getBase()
                       << L" End: " << self.module->getEnd()
                       << L" Size: " << self.module->getSize() << L'\n';
                stream << L"Image: " << self.module->getImageName() << L'\n';
                stream << L"Symbols: " << self.module->getSymFile();
                return stream.str();
             });

    py::class_<PyFixedFileInfo>(m, "FixedFileInfo", "Version information for a file")
        .def_property_readonly("Signature", [](PyFixedFileInfo& self) {
            return static_cast<unsigned long>(self.info.Signature);
        })
        .def_property_readonly("StrucVersion", [](PyFixedFileInfo& self) {
            return static_cast<unsigned long>(self.info.StrucVersion);
        })
        .def_property_readonly("FileVersionMS", [](PyFixedFileInfo& self) {
            return static_cast<unsigned long>(self.info.FileVersionMS);
        })
        .def_property_readonly("FileVersionLS", [](PyFixedFileInfo& self) {
            return static_cast<unsigned long>(self.info.FileVersionLS);
        })
        .def_property_readonly("ProductVersionMS", [](PyFixedFileInfo& self) {
            return static_cast<unsigned long>(self.info.ProductVersionMS);
        })
        .def_property_readonly("ProductVersionLS", [](PyFixedFileInfo& self) {
            return static_cast<unsigned long>(self.info.ProductVersionLS);
        })
        .def_property_readonly("FileFlagsMask", [](PyFixedFileInfo& self) {
            return static_cast<unsigned long>(self.info.FileFlagsMask);
        })
        .def_property_readonly("FileFlags", [](PyFixedFileInfo& self) {
            return static_cast<unsigned long>(self.info.FileFlags);
        })
        .def_property_readonly("FileOS", [](PyFixedFileInfo& self) {
            return static_cast<unsigned long>(self.info.FileOS);
        })
        .def_property_readonly("FileType", [](PyFixedFileInfo& self) {
            return static_cast<unsigned long>(self.info.FileType);
        })
        .def_property_readonly("FileSubtype", [](PyFixedFileInfo& self) {
            return static_cast<unsigned long>(self.info.FileSubtype);
        })
        .def_property_readonly("FileDateMS", [](PyFixedFileInfo& self) {
            return static_cast<unsigned long>(self.info.FileDateMS);
        })
        .def_property_readonly("FileDateLS", [](PyFixedFileInfo& self) {
            return static_cast<unsigned long>(self.info.FileDateLS);
        });
}
