// Hand-written implementation of the pykd memory access functions.
//
// All of them map directly to kdlib memaccess helpers; kdlib raises
// MemoryException on invalid addresses, which the translator exposes as
// pykd.MemoryException.

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <kdlib/kdlib.h>

#include <string>
#include <vector>

namespace py = pybind11;

namespace {

kdlib::MEMOFFSET_64 offsetOf(unsigned long long value)
{
    return static_cast<kdlib::MEMOFFSET_64>(value);
}

}  // namespace

void register_memory(py::module_& m)
{
    m.def(
        "addr64",
        [](unsigned long long offset) {
            return static_cast<unsigned long long>(kdlib::addr64(offsetOf(offset)));
        },
        py::arg("offset"),
        "Extend address to 64 bits formats");

    m.def(
        "loadBytes",
        [](unsigned long long offset, unsigned long count, bool phyAddr) {
            return kdlib::loadBytes(offsetOf(offset), count, phyAddr);
        },
        py::arg("offset"), py::arg("count"), py::arg("phyAddr") = false,
        "Load byte array from the target memory");

    m.def(
        "loadWords",
        [](unsigned long long offset, unsigned long count, bool phyAddr) {
            return kdlib::loadWords(offsetOf(offset), count, phyAddr);
        },
        py::arg("offset"), py::arg("count"), py::arg("phyAddr") = false,
        "Load word array from the target memory");

    m.def(
        "loadDWords",
        [](unsigned long long offset, unsigned long count, bool phyAddr) {
            return kdlib::loadDWords(offsetOf(offset), count, phyAddr);
        },
        py::arg("offset"), py::arg("count"), py::arg("phyAddr") = false,
        "Load double word array from the target memory");

    m.def(
        "loadQWords",
        [](unsigned long long offset, unsigned long count, bool phyAddr) {
            return kdlib::loadQWords(offsetOf(offset), count, phyAddr);
        },
        py::arg("offset"), py::arg("count"), py::arg("phyAddr") = false,
        "Load quad word array from the target memory");

    m.def(
        "loadSignBytes",
        [](unsigned long long offset, unsigned long count, bool phyAddr) {
            const auto values = kdlib::loadSignBytes(offsetOf(offset), count, phyAddr);
            // pybind11 casts `char` into a one-character str; pykd returns ints.
            return std::vector<int>(values.begin(), values.end());
        },
        py::arg("offset"), py::arg("count"), py::arg("phyAddr") = false,
        "Load signed byte array from the target memory");

    m.def(
        "loadSignWords",
        [](unsigned long long offset, unsigned long count, bool phyAddr) {
            return kdlib::loadSignWords(offsetOf(offset), count, phyAddr);
        },
        py::arg("offset"), py::arg("count"), py::arg("phyAddr") = false,
        "Load signed word array from the target memory");

    m.def(
        "loadSignDWords",
        [](unsigned long long offset, unsigned long count, bool phyAddr) {
            return kdlib::loadSignDWords(offsetOf(offset), count, phyAddr);
        },
        py::arg("offset"), py::arg("count"), py::arg("phyAddr") = false,
        "Load signed double word array from the target memory");

    m.def(
        "loadSignQWords",
        [](unsigned long long offset, unsigned long count, bool phyAddr) {
            return kdlib::loadSignQWords(offsetOf(offset), count, phyAddr);
        },
        py::arg("offset"), py::arg("count"), py::arg("phyAddr") = false,
        "Load signed quad word array from the target memory");

    m.def(
        "loadFloats",
        [](unsigned long long offset, unsigned long count, bool phyAddr) {
            return kdlib::loadFloats(offsetOf(offset), count, phyAddr);
        },
        py::arg("offset"), py::arg("count"), py::arg("phyAddr") = false,
        "Load float array from the target memory");

    m.def(
        "loadDoubles",
        [](unsigned long long offset, unsigned long count, bool phyAddr) {
            return kdlib::loadDoubles(offsetOf(offset), count, phyAddr);
        },
        py::arg("offset"), py::arg("count"), py::arg("phyAddr") = false,
        "Load double array from the target memory");

    m.def(
        "loadChars",
        [](unsigned long long offset, unsigned long count, bool phyAddr) {
            return kdlib::loadChars(offsetOf(offset), count, phyAddr);
        },
        py::arg("offset"), py::arg("count"), py::arg("phyAddr") = false,
        "Load character array from the target memory");

    m.def(
        "loadWChars",
        [](unsigned long long offset, unsigned long count, bool phyAddr) {
            return kdlib::loadWChars(offsetOf(offset), count, phyAddr);
        },
        py::arg("offset"), py::arg("count"), py::arg("phyAddr") = false,
        "Load wide character array from the target memory");

    m.def(
        "loadCStr",
        [](unsigned long long offset) { return kdlib::loadCStr(offsetOf(offset)); },
        py::arg("offset"), "Load zero terminated string from the target memory");

    m.def(
        "loadWStr",
        [](unsigned long long offset) { return kdlib::loadWStr(offsetOf(offset)); },
        py::arg("offset"), "Load zero terminated wide string from the target memory");

    // ANSI_STRING / UNICODE_STRING: Length, MaximumLength, Buffer.
    m.def(
        "loadAnsiString",
        [](unsigned long long offset) {
            const kdlib::MEMOFFSET_64 address = offsetOf(offset);
            const unsigned short length = kdlib::ptrWord(address);
            const unsigned short maximumLength = kdlib::ptrWord(address + 2);
            const kdlib::MEMOFFSET_64 buffer = kdlib::ptrPtr(address + kdlib::ptrSize());
            if (maximumLength < length)
                throw kdlib::DbgException("Corrupted ANSI_STRING structure");
            if (length == 0)
                return std::string();
            return kdlib::loadChars(buffer, length);
        },
        py::arg("offset"), "Load ANSI_STRING structure from the target memory");

    m.def(
        "loadUnicodeString",
        [](unsigned long long offset) {
            const kdlib::MEMOFFSET_64 address = offsetOf(offset);
            const unsigned short length = kdlib::ptrWord(address);
            const unsigned short maximumLength = kdlib::ptrWord(address + 2);
            const kdlib::MEMOFFSET_64 buffer = kdlib::ptrPtr(address + kdlib::ptrSize());
            if (maximumLength < length)
                throw kdlib::DbgException("Corrupted UNICODE_STRING structure");
            if (length == 0)
                return std::wstring();
            return kdlib::loadWChars(buffer, length / 2);
        },
        py::arg("offset"), "Load UNICODE_STRING structure from the target memory");

    m.def(
        "loadPtrs",
        [](unsigned long long offset, unsigned long count) {
            return kdlib::loadPtrs(offsetOf(offset), count);
        },
        py::arg("offset"), py::arg("count"), "Load pointer array from the target memory");

    m.def(
        "loadPtrList",
        [](unsigned long long offset) { return kdlib::loadPtrList(offsetOf(offset)); },
        py::arg("offset"), "Load linked list of pointers from the target memory");

    m.def(
        "compareMemory",
        [](unsigned long long offset1, unsigned long long offset2, unsigned long long length,
           bool phyAddr) {
            return kdlib::compareMemory(offsetOf(offset1), offsetOf(offset2),
                                        static_cast<size_t>(length), phyAddr);
        },
        py::arg("offset1"), py::arg("offset2"), py::arg("length"), py::arg("phyAddr") = false,
        "Compare two memory regions");
}
