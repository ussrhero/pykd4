// Hand-written implementation of pykd symbol, source and extension functions
// (batch 4 of docs/PORTING.md).

#include <pybind11/pybind11.h>

#include <kdlib/kdlib.h>

#include <sstream>
#include <string>

namespace py = pybind11;

namespace {

struct PySyntheticSymbol
{
    kdlib::SyntheticSymbol symbol;
};

PySyntheticSymbol wrap(const kdlib::SyntheticSymbol& symbol)
{
    return PySyntheticSymbol{symbol};
}

std::wstring findSymbolImpl(kdlib::MEMOFFSET_64 offset, bool showDisplacement)
{
    try {
        auto module = kdlib::loadModule(offset);
        try {
            kdlib::MEMDISPLACEMENT displacement = 0;
            const auto name = module->findSymbol(offset, displacement);

            std::wstringstream stream;
            stream << module->getName() << L'!' << name;
            if (!showDisplacement || displacement == 0)
                return stream.str();

            if (displacement > 0)
                stream << L'+' << std::hex << displacement;
            else
                stream << L'-' << std::hex << -displacement;
            return stream.str();
        } catch (const kdlib::DbgException&) {
            std::wstringstream stream;
            stream << module->getName();
            if (showDisplacement)
                stream << L'+' << std::hex << (offset - module->getBase());
            return stream.str();
        }
    } catch (const kdlib::DbgException&) {
        std::wstringstream stream;
        stream << std::hex << offset;
        return stream.str();
    }
}

}  // namespace

void register_symbols(py::module_& m)
{
    py::class_<PySyntheticSymbol>(m, "syntheticSymbol", "Synthetic symbol")
        .def_property_readonly("moduleBase", [](PySyntheticSymbol& self) {
            return static_cast<unsigned long long>(self.symbol.moduleBase);
        })
        .def_property_readonly("symbolId", [](PySyntheticSymbol& self) {
            return static_cast<unsigned long>(self.symbol.symbolId);
        })
        .def("__str__", [](PySyntheticSymbol& self) {
            return "synthetic symbol 0x" + std::to_string(self.symbol.symbolId) +
                   " in module 0x" + std::to_string(self.symbol.moduleBase);
        });

    m.def(
        "findSymbol",
        [](unsigned long long offset, bool showDisplacement) {
            return findSymbolImpl(static_cast<kdlib::MEMOFFSET_64>(offset), showDisplacement);
        },
        py::arg("offset"), py::arg("showDisplacement") = true,
        "Return symbol name for the given address");

    m.def(
        "findSymbolAndDisp",
        [](unsigned long long offset) {
            const auto address = static_cast<kdlib::MEMOFFSET_64>(offset);
            kdlib::MEMDISPLACEMENT displacement = 0;

            const auto symbolName = kdlib::findSymbol(address, displacement);
            const auto moduleName = kdlib::getModuleName(kdlib::findModuleBase(address));
            return py::make_tuple(moduleName, symbolName, displacement);
        },
        py::arg("offset"), "Return tuple (moduleName, symbolName, displacement)");

    m.def(
        "getOffset",
        [](const std::wstring& name) {
            return static_cast<unsigned long long>(kdlib::getSymbolOffset(name));
        },
        py::arg("name"), "Return symbol offset");

    m.def(
        "sizeof",
        [](const std::wstring& name) { return kdlib::getSymbolSize(name); },
        py::arg("name"), "Return symbol size");

    m.def(
        "getSourceFile",
        [](long long offset) {
            return kdlib::getSourceFile(static_cast<kdlib::MEMOFFSET_64>(offset));
        },
        py::arg("offset") = 0, "Return source file name");
    m.def(
        "getSourceFileFromSrcSrv",
        [](long long offset) {
            return kdlib::getSourceFileFromSrcSrv(static_cast<kdlib::MEMOFFSET_64>(offset));
        },
        py::arg("offset") = 0, "Return source file name from srcsrv");
    m.def(
        "getSourceLine",
        [](long long offset) {
            std::wstring fileName;
            unsigned long line = 0;
            long displacement = 0;
            kdlib::getSourceLine(fileName, line, displacement,
                                 static_cast<kdlib::MEMOFFSET_64>(offset));
            return py::make_tuple(fileName, line, displacement);
        },
        py::arg("offset") = 0, "Return tuple (fileName, lineNumber, displacement)");

    m.def("getSymbolPath", []() { return kdlib::getSymbolPath(); });
    m.def("setSymbolPath", [](const std::wstring& path) { kdlib::setSymbolPath(path); },
          py::arg("path"));
    m.def("appendSymbolPath", [](const std::wstring& path) { kdlib::appendSymbolPath(path); },
          py::arg("path"));
    m.def("setSymSrvDir", [](const std::wstring& path) { kdlib::setSymSrvDir(path); },
          py::arg("path"));

    m.def("getSrcPath", []() { return kdlib::getSrcPath(); });
    m.def("setSrcPath", [](const std::wstring& path) { kdlib::setSrcPath(path); },
          py::arg("path"));
    m.def("appendSrcPath", [](const std::wstring& path) { kdlib::appendSrcPath(path); },
          py::arg("path"));

    m.def("getExtensionSearchPath", []() { return kdlib::getExtensionSearchPath(); });
    m.def("loadExt", [](const std::wstring& path) {
            return static_cast<unsigned long>(kdlib::loadExtension(path));
         }, py::arg("path"));
    m.def("removeExt", [](unsigned long handle) {
            kdlib::removeExtension(static_cast<kdlib::EXTENSION_ID>(handle));
         }, py::arg("id"));
    m.def("callExt", [](unsigned long handle, const std::wstring& command,
                        const std::wstring& params) {
            return kdlib::callExtension(static_cast<kdlib::EXTENSION_ID>(handle), command, params);
         }, py::arg("id"), py::arg("command"), py::arg("params"));

    m.def("addSyntheticSymbol",
          [](unsigned long long offset, unsigned long size, const std::wstring& name) {
              return wrap(kdlib::addSyntheticSymbol(
                  static_cast<kdlib::MEMOFFSET_64>(offset), size, name));
          },
          py::arg("offset"), py::arg("size"), py::arg("name"));
    m.def("removeSyntheticSymbol",
          [](PySyntheticSymbol& symbol) { kdlib::removeSyntheticSymbol(symbol.symbol); },
          py::arg("syntheticSymbol"));
    m.def("addSyntheticModule",
          [](unsigned long long base, unsigned long size, const std::wstring& name,
             const std::wstring& path) {
              kdlib::addSyntheticModule(static_cast<kdlib::MEMOFFSET_64>(base), size, name, path);
          },
          py::arg("base"), py::arg("size"), py::arg("name"), py::arg("path") = L"");
    m.def("removeSyntheticModule",
          [](unsigned long long base) {
              kdlib::removeSyntheticModule(static_cast<kdlib::MEMOFFSET_64>(base));
          },
          py::arg("base"));
}
