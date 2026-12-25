// Hand-written implementation of pykd memory write, pointer and VA functions
// (batch 9a/9b).

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "enum_result.h"

#include <kdlib/kdlib.h>

#include <string>
#include <vector>

namespace py = pybind11;

namespace {

kdlib::MEMOFFSET_64 offsetOf(unsigned long long value)
{
    return static_cast<kdlib::MEMOFFSET_64>(value);
}

template <typename T>
std::vector<T> toVector(const py::iterable& values)
{
    std::vector<T> result;
    for (const auto& item : values)
        result.push_back(item.cast<T>());
    return result;
}

// pybind11 does not cast Python int to char implicitly.
std::vector<char> toCharVector(const py::iterable& values)
{
    std::vector<char> result;
    for (const auto& item : values)
        result.push_back(static_cast<char>(item.cast<int>()));
    return result;
}

}  // namespace

void register_memory_write(py::module_& m)
{
    m.def("writeBytes", [](unsigned long long offset, const py::iterable& values, bool phyAddr) {
            kdlib::writeBytes(offsetOf(offset), toVector<unsigned char>(values), phyAddr);
         }, py::arg("offset"), py::arg("values"), py::arg("phyAddr") = false);
    m.def("writeWords", [](unsigned long long offset, const py::iterable& values, bool phyAddr) {
            kdlib::writeWords(offsetOf(offset), toVector<unsigned short>(values), phyAddr);
         }, py::arg("offset"), py::arg("values"), py::arg("phyAddr") = false);
    m.def("writeDWords", [](unsigned long long offset, const py::iterable& values, bool phyAddr) {
            kdlib::writeDWords(offsetOf(offset), toVector<unsigned long>(values), phyAddr);
         }, py::arg("offset"), py::arg("values"), py::arg("phyAddr") = false);
    m.def("writeQWords", [](unsigned long long offset, const py::iterable& values, bool phyAddr) {
            kdlib::writeQWords(offsetOf(offset), toVector<unsigned long long>(values), phyAddr);
         }, py::arg("offset"), py::arg("values"), py::arg("phyAddr") = false);
    m.def("writeSignBytes", [](unsigned long long offset, const py::iterable& values,
                               bool phyAddr) {
            kdlib::writeSignBytes(offsetOf(offset), toCharVector(values), phyAddr);
         }, py::arg("offset"), py::arg("values"), py::arg("phyAddr") = false);
    m.def("writeSignWords", [](unsigned long long offset, const py::iterable& values,
                               bool phyAddr) {
            kdlib::writeSignWords(offsetOf(offset), toVector<short>(values), phyAddr);
         }, py::arg("offset"), py::arg("count"), py::arg("phyAddr") = false);
    m.def("writeSignDWords", [](unsigned long long offset, const py::iterable& values,
                                bool phyAddr) {
            kdlib::writeSignDWords(offsetOf(offset), toVector<long>(values), phyAddr);
         }, py::arg("offset"), py::arg("values"), py::arg("phyAddr") = false);
    m.def("writeSignQWords", [](unsigned long long offset, const py::iterable& values,
                                bool phyAddr) {
            kdlib::writeSignQWords(offsetOf(offset), toVector<long long>(values), phyAddr);
         }, py::arg("offset"), py::arg("values"), py::arg("phyAddr") = false);
    m.def("writeFloats", [](unsigned long long offset, const py::iterable& values, bool phyAddr) {
            kdlib::writeFloats(offsetOf(offset), toVector<float>(values), phyAddr);
         }, py::arg("offset"), py::arg("values"), py::arg("phyAddr") = false);
    m.def("writeDoubles", [](unsigned long long offset, const py::iterable& values, bool phyAddr) {
            kdlib::writeDoubles(offsetOf(offset), toVector<double>(values), phyAddr);
         }, py::arg("offset"), py::arg("values"), py::arg("phyAddr") = false);

    m.def("writeCStr", [](unsigned long long offset, const std::string& text) {
            kdlib::writeCStr(offsetOf(offset), text);
         }, py::arg("arg1"), py::arg("arg2"));
    m.def("writeWStr", [](unsigned long long offset, const std::wstring& text) {
            kdlib::writeWStr(offsetOf(offset), text);
         }, py::arg("arg1"), py::arg("arg2"));

    m.def("setByte", [](unsigned long long offset, unsigned char value) {
            kdlib::setByte(offsetOf(offset), value);
         }, py::arg("arg1"), py::arg("arg2"));
    m.def("setWord", [](unsigned long long offset, unsigned short value) {
            kdlib::setWord(offsetOf(offset), value);
         }, py::arg("arg1"), py::arg("arg2"));
    m.def("setDWord", [](unsigned long long offset, unsigned long value) {
            kdlib::setDWord(offsetOf(offset), value);
         }, py::arg("arg1"), py::arg("arg2"));
    m.def("setQWord", [](unsigned long long offset, unsigned long long value) {
            kdlib::setQWord(offsetOf(offset), value);
         }, py::arg("arg1"), py::arg("arg2"));
    m.def("setSignByte", [](unsigned long long offset, int value) {
            kdlib::setSignByte(offsetOf(offset), static_cast<char>(value));
         }, py::arg("arg1"), py::arg("arg2"));
    m.def("setSignWord", [](unsigned long long offset, int value) {
            kdlib::setSignWord(offsetOf(offset), static_cast<short>(value));
         }, py::arg("arg1"), py::arg("arg2"));
    m.def("setSignDWord", [](unsigned long long offset, long value) {
            kdlib::setSignDWord(offsetOf(offset), value);
         }, py::arg("arg1"), py::arg("arg2"));
    m.def("setSignQWord", [](unsigned long long offset, long long value) {
            kdlib::setSignQWord(offsetOf(offset), value);
         }, py::arg("arg1"), py::arg("arg2"));
    m.def("setFloat", [](unsigned long long offset, float value) {
            kdlib::setSingleFloat(offsetOf(offset), value);
         }, py::arg("arg1"), py::arg("arg2"));
    m.def("setDouble", [](unsigned long long offset, double value) {
            kdlib::setDoubleFloat(offsetOf(offset), value);
         }, py::arg("arg1"), py::arg("arg2"));
    m.def("setPtr", [](unsigned long long offset, unsigned long long value) {
            kdlib::setPtr(offsetOf(offset), value);
         }, py::arg("arg1"), py::arg("arg2"));

    m.def("ptrByte", [](unsigned long long offset) { return kdlib::ptrByte(offsetOf(offset)); },
          py::arg("arg1"));
    m.def("ptrWord", [](unsigned long long offset) { return kdlib::ptrWord(offsetOf(offset)); },
          py::arg("arg1"));
    m.def("ptrDWord", [](unsigned long long offset) { return kdlib::ptrDWord(offsetOf(offset)); },
          py::arg("arg1"));
    m.def("ptrQWord", [](unsigned long long offset) { return kdlib::ptrQWord(offsetOf(offset)); },
          py::arg("arg1"));
    m.def("ptrMWord", [](unsigned long long offset) { return kdlib::ptrMWord(offsetOf(offset)); },
          py::arg("arg1"));
    m.def("ptrSignByte", [](unsigned long long offset) {
            return static_cast<int>(kdlib::ptrSignByte(offsetOf(offset)));
         }, py::arg("arg1"));
    m.def("ptrSignWord", [](unsigned long long offset) {
            return static_cast<int>(kdlib::ptrSignWord(offsetOf(offset)));
         }, py::arg("arg1"));
    m.def("ptrSignDWord", [](unsigned long long offset) {
            return static_cast<long>(kdlib::ptrSignDWord(offsetOf(offset)));
         }, py::arg("arg1"));
    m.def("ptrSignQWord", [](unsigned long long offset) {
            return static_cast<long long>(kdlib::ptrSignQWord(offsetOf(offset)));
         }, py::arg("arg1"));
    m.def("ptrSignMWord", [](unsigned long long offset) {
            return static_cast<long long>(kdlib::ptrSignMWord(offsetOf(offset)));
         }, py::arg("arg1"));
    m.def("ptrFloat", [](unsigned long long offset) {
            return kdlib::ptrSingleFloat(offsetOf(offset));
         }, py::arg("arg1"));
    m.def("ptrDouble", [](unsigned long long offset) {
            return kdlib::ptrDoubleFloat(offsetOf(offset));
         }, py::arg("arg1"));
    m.def("ptrPtr", [](unsigned long long offset) {
            return static_cast<unsigned long long>(kdlib::ptrPtr(offsetOf(offset)));
         }, py::arg("arg1"));
    m.def("ptrSize", []() { return kdlib::ptrSize(); });

    m.def("isValid", [](unsigned long long offset) { return kdlib::isVaValid(offsetOf(offset)); },
          py::arg("arg1"));
    m.def("isVaRegionValid", [](unsigned long long offset, size_t length) {
            return kdlib::isVaRegionValid(offsetOf(offset), length);
         }, py::arg("arg1"), py::arg("arg2"));

    m.def("getVaProtect", [](unsigned long long offset) {
            return pykd4::enumFromValue(
                "memoryProtect",
                static_cast<long long>(kdlib::getVaProtect(offsetOf(offset))));
         }, py::arg("arg1"));
    m.def("getVaState", [](unsigned long long offset) {
            return pykd4::enumFromValue(
                "memoryState",
                static_cast<long long>(kdlib::getVaState(offsetOf(offset))));
         }, py::arg("arg1"));
    m.def("getVaType", [](unsigned long long offset) {
            return pykd4::enumFromValue(
                "memoryType",
                static_cast<long long>(kdlib::getVaType(offsetOf(offset))));
         }, py::arg("arg1"));
    m.def("getVaAttributes", [](unsigned long long offset) {
            const auto address = offsetOf(offset);
            return py::make_tuple(
                pykd4::enumFromValue(
                    "memoryProtect",
                    static_cast<long long>(kdlib::getVaProtect(address))),
                pykd4::enumFromValue(
                    "memoryState",
                    static_cast<long long>(kdlib::getVaState(address))),
                pykd4::enumFromValue(
                    "memoryType",
                    static_cast<long long>(kdlib::getVaType(address))));
         }, py::arg("arg1"));

    m.def("searchMemory",
          [](unsigned long long offset, unsigned long length, const std::string& pattern) {
              std::vector<char> bytes(pattern.begin(), pattern.end());
              return static_cast<unsigned long long>(
                  kdlib::searchMemory(offsetOf(offset), length, bytes));
          },
          py::arg("arg1"), py::arg("arg2"), py::arg("arg3"));
    m.def("searchMemory",
          [](unsigned long long offset, unsigned long length, const py::iterable& pattern) {
              return static_cast<unsigned long long>(
                  kdlib::searchMemory(offsetOf(offset), length, toCharVector(pattern)));
          },
          py::arg("arg1"), py::arg("arg2"), py::arg("arg3"));

    m.def("findMemoryRegion", [](unsigned long long offset) {
            kdlib::MEMOFFSET_64 regionOffset = 0;
            unsigned long long regionLength = 0;
            kdlib::findMemoryRegion(offsetOf(offset), regionOffset, regionLength);
            return py::make_tuple(static_cast<unsigned long long>(regionOffset), regionLength);
         }, py::arg("arg1"));
}
