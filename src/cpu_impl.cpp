// Hand-written implementation of pykd.cpu, register access, CPU mode and
// stepping functions (batch 8a).

#include <pybind11/pybind11.h>

#include "enum_result.h"
#include "gil.h"

#include <kdlib/kdlib.h>

#include <string>

namespace py = pybind11;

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
            PyErr_SetString(PyExc_OverflowError, "int too big to convert");
            throw py::error_already_set();
        }
        variant.setULongLong(unsignedValue);
        return variant;
    }
    throw py::type_error("failed convert argument");
}

struct PyCPU
{
    kdlib::CPUContextPtr context;
};

PyCPU wrap(const kdlib::CPUContextPtr& context)
{
    return PyCPU{context};
}

}  // namespace

void register_cpu(py::module_& m)
{
    py::class_<PyCPU>(m, "cpu", "Class for CPU context representation")
        .def(py::init([]() { return wrap(kdlib::loadCPUContext()); }))
        .def_property_readonly("ip", [](PyCPU& self) {
            return static_cast<unsigned long long>(self.context->getIP());
        })
        .def_property_readonly("sp", [](PyCPU& self) {
            return static_cast<unsigned long long>(self.context->getSP());
        })
        .def_property_readonly("fp", [](PyCPU& self) {
            return static_cast<unsigned long long>(self.context->getFP());
        })
        .def("getCPUType", [](PyCPU& self) {
            return pykd4::enumFromValue(
                "CPUType", static_cast<long long>(self.context->getCPUType()));
        })
        .def("getCPUMode", [](PyCPU& self) {
            return pykd4::enumFromValue(
                "CPUType", static_cast<long long>(self.context->getCPUMode()));
        })
        .def("__getattr__", [](PyCPU& self, const std::wstring& name) {
            return numVariantToPython(self.context->getRegisterByName(name));
        })
        .def("__getitem__", [](PyCPU& self, unsigned long index) {
            return numVariantToPython(self.context->getRegisterByIndex(index));
        })
        .def("__len__", [](PyCPU& self) { return self.context->getRegisterNumber(); })
        .def("__str__", [](PyCPU& self) {
            return "cpu ip=0x" + std::to_string(self.context->getIP());
        });


    m.def("reg", [](const std::wstring& name) {
            return numVariantToPython(kdlib::getRegisterByName(name));
         }, py::arg("arg1"), "Return a CPU register value by name");
    m.def("reg", [](unsigned long index) {
            return numVariantToPython(kdlib::getRegisterByIndex(index));
         }, py::arg("arg1"), "Return a CPU register value by index");

    m.def("setReg", [](const std::wstring& name, const py::object& value) {
            kdlib::setRegisterByName(name, toVariant(value));
         }, py::arg("arg1"), py::arg("arg2"), "Set a CPU register by name");
    m.def("setReg", [](unsigned long index, const py::object& value) {
            kdlib::setRegisterByIndex(index, toVariant(value));
         }, py::arg("arg1"), py::arg("arg2"), "Set a CPU register by index");

    m.def("getRegisterName", [](unsigned long index) { return kdlib::getRegisterName(index); },
          py::arg("arg1"));
    m.def("getNumberRegisters", []() { return kdlib::getRegisterNumber(); });

    m.def("getCPUType", []() {
            return pykd4::enumFromValue(
                "CPUType", static_cast<long long>(kdlib::getCPUType()));
         });
    m.def("getCPUMode", []() {
            return pykd4::enumFromValue(
                "CPUType", static_cast<long long>(kdlib::getCPUMode()));
         });
    m.def("setCPUMode", [](int mode) {
            kdlib::setCPUMode(static_cast<kdlib::CPUType>(mode));
         }, py::arg("arg1"));
    m.def("switchCPUMode", []() { kdlib::switchCPUMode(); });

    m.def("rdmsr", [](unsigned long index) { return kdlib::loadMSR(index); },
          py::arg("arg1"));
    m.def("wrmsr", [](unsigned long index, unsigned long long value) {
            kdlib::setMSR(index, value);
         }, py::arg("arg1"), py::arg("arg2"));

    m.def("step", []() {
            kdlib::ExecutionStatus status;
            {
                pykd4::AutoRestorePyState release;
                status = kdlib::targetStep();
            }
            return pykd4::enumFromValue(
                "executionStatus", static_cast<long long>(status));
         });
    m.def("stepout", []() {
            kdlib::ExecutionStatus status;
            {
                pykd4::AutoRestorePyState release;
                status = kdlib::targetStepOut();
            }
            return pykd4::enumFromValue(
                "executionStatus", static_cast<long long>(status));
         });
    m.def("trace", []() {
            kdlib::ExecutionStatus status;
            {
                pykd4::AutoRestorePyState release;
                status = kdlib::targetStepIn();
            }
            return pykd4::enumFromValue(
                "executionStatus", static_cast<long long>(status));
         });
    m.def("sourceStep", []() {
            kdlib::ExecutionStatus status;
            {
                pykd4::AutoRestorePyState release;
                status = kdlib::sourceStepIn();
            }
            return pykd4::enumFromValue(
                "executionStatus", static_cast<long long>(status));
         });
    m.def("sourceStepOver", []() {
            kdlib::ExecutionStatus status;
            {
                pykd4::AutoRestorePyState release;
                status = kdlib::sourceStepOver();
            }
            return pykd4::enumFromValue(
                "executionStatus", static_cast<long long>(status));
         });
}
