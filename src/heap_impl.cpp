// Hand-written implementation of pykd tagged heap, target heap and
// typedVarIterator (batch 10).

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <kdlib/kdlib.h>

#include <cstdio>
#include <string>
#include <vector>

namespace py = pybind11;

// Implemented in src/typedvar_impl.cpp.
py::object makeTypedVarObject(const kdlib::TypedVarPtr& var);
kdlib::TypedVarPtr getTypedVarPtr(py::handle object);

namespace {

std::wstring guidToString(const kdlib::TaggedId& id)
{
    wchar_t buffer[64];
    std::swprintf(buffer, sizeof(buffer) / sizeof(buffer[0]),
                  L"%08lX-%04hX-%04hX-%02hhX%02hhX-%02hhX%02hhX%02hhX%02hhX%02hhX%02hhX",
                  id.Data1, id.Data2, id.Data3, id.Data4[0], id.Data4[1], id.Data4[2],
                  id.Data4[3], id.Data4[4], id.Data4[5], id.Data4[6], id.Data4[7]);
    return buffer;
}

kdlib::TaggedId guidFromString(const std::wstring& text)
{
    kdlib::TaggedId id{};
    const int fields = std::swscanf(
        text.c_str(), L"%08lX-%04hX-%04hX-%02hhX%02hhX-%02hhX%02hhX%02hhX%02hhX%02hhX%02hhX",
        &id.Data1, &id.Data2, &id.Data3, &id.Data4[0], &id.Data4[1], &id.Data4[2],
        &id.Data4[3], &id.Data4[4], &id.Data4[5], &id.Data4[6], &id.Data4[7]);
    if (fields != 11)
        throw py::value_error("invalid tagged id");
    return id;
}

struct PyTargetHeap
{
    kdlib::TargetHeapPtr heap;
};

struct PyHeapIterator
{
    kdlib::TargetHeapEnumPtr enumerator;
};

struct PyTypedVarIterator
{
    py::list values;
    size_t index = 0;
};

}  // namespace

// Used by targetProcess::getManagedHeap() in src/process_impl.cpp.
py::object makeTargetHeapObject(const kdlib::TargetHeapPtr& heap)
{
    return py::cast(PyTargetHeap{heap});
}

void register_heap(py::module_& m)
{
    py::class_<PyHeapIterator>(m, "targetHeapIterator", "Iterator for typedVar array")
        .def("__iter__", [](PyHeapIterator& self) -> PyHeapIterator& { return self; },
             py::return_value_policy::reference_internal)
        .def("__len__", [](PyHeapIterator& self) { return self.enumerator->getCount(); })
        .def("__next__", [](PyHeapIterator& self) {
                kdlib::MEMOFFSET_64 address = 0;
                std::wstring name;
                size_t size = 0;
                if (!self.enumerator->next(address, name, size))
                    throw py::stop_iteration();
                return py::make_tuple(static_cast<unsigned long long>(address), name, size);
             })
        .def("next", [](PyHeapIterator& self) {
                kdlib::MEMOFFSET_64 address = 0;
                std::wstring name;
                size_t size = 0;
                if (!self.enumerator->next(address, name, size))
                    throw py::stop_iteration();
                return py::make_tuple(static_cast<unsigned long long>(address), name, size);
             });

    py::class_<PyTargetHeap>(m, "targetHeap", "Class representing heap in the target process")
        .def("entries", [](PyTargetHeap& self, const std::wstring& typeName, size_t minSize,
                           size_t maxSize) {
                return PyHeapIterator{self.heap->getEnum(typeName, minSize, maxSize)};
             },
             py::arg("typeName") = L"", py::arg("minSize") = 0,
             py::arg("maxSize") = static_cast<size_t>(-1),
             "Return heap's entries iterator object");

    py::class_<PyTypedVarIterator>(m, "typedVarIterator", "Iterator for typedVar array")
        .def(py::init([](const py::iterable& values) {
                 py::list list;
                 for (const auto& value : values) {
                     getTypedVarPtr(value);  // validates the element type
                     list.append(value);
                 }
                 return PyTypedVarIterator{list, 0};
             }),
             py::arg("values"))
        .def("__iter__", [](PyTypedVarIterator& self) -> PyTypedVarIterator& { return self; },
             py::return_value_policy::reference_internal)
        .def("__next__", [](PyTypedVarIterator& self) -> py::object {
                if (self.index >= static_cast<size_t>(py::len(self.values)))
                    throw py::stop_iteration();
                return self.values[self.index++];
             })
        .def("next", [](PyTypedVarIterator& self) -> py::object {
                if (self.index >= static_cast<size_t>(py::len(self.values)))
                    throw py::stop_iteration();
                return self.values[self.index++];
             });

    m.def("enumTagged", []() {
            py::list result;
            for (const auto& id : kdlib::enumTagged())
                result.append(guidToString(id));
            return result;
         });

    m.def("loadTaggedBuffer", [](const std::wstring& id) {
            const auto buffer = kdlib::loadTaggedBuffer(guidFromString(id));
            py::list result;
            for (const auto byte : buffer)
                result.append(static_cast<int>(byte));
            return result;
         }, py::arg("id"));
}
