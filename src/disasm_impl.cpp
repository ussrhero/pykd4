// Hand-written implementation of pykd.disasm (batch 8b).

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <kdlib/kdlib.h>

#include <string>

namespace py = pybind11;

namespace {

struct PyDisasm
{
    kdlib::Disasm disasm;
};

}  // namespace

void register_disasm(py::module_& m)
{
    py::class_<PyDisasm>(m, "disasm", "Class disassemble a processor instructions")
        .def(py::init([]() {
                 return PyDisasm{kdlib::Disasm(kdlib::getInstructionOffset())};
             }))
        .def(py::init([](unsigned long long offset) {
                 return PyDisasm{kdlib::Disasm(static_cast<kdlib::MEMOFFSET_64>(offset))};
             }),
             py::arg("arg2"))

        .def("disasm", [](PyDisasm& self) { return self.disasm.disassemble(); },
             "Disassemble the next instruction")
        .def("disasm", [](PyDisasm& self, unsigned long long offset) {
                 return self.disasm.jump(static_cast<kdlib::MEMOFFSET_64>(offset));
             }, py::arg("arg2"), "Disassemble from the specified offset")
        .def("asm", [](PyDisasm& self, const std::wstring& instruction) {
                 return self.disasm.assembly(instruction);
             }, py::arg("arg2"), "Insert assembled instruction")
        .def("begin", [](PyDisasm& self) {
                 return static_cast<unsigned long long>(self.disasm.begin());
             })
        .def("current", [](PyDisasm& self) {
                 return static_cast<unsigned long long>(self.disasm.current());
             })
        .def("length", [](PyDisasm& self) { return self.disasm.length(); })
        .def("instruction", [](PyDisasm& self) { return self.disasm.instruction(); })
        .def("opcode", [](PyDisasm& self) { return self.disasm.opcode(); })
        .def("opmnemo", [](PyDisasm& self) { return self.disasm.opmnemo(); })
        .def("ea", [](PyDisasm& self) {
                 return static_cast<unsigned long long>(self.disasm.ea());
             })
        .def("reset", [](PyDisasm& self) { return self.disasm.reset(); })
        .def("findOffset", [](PyDisasm& self, long long delta) {
                 return static_cast<unsigned long long>(self.disasm.getNearInstruction(delta));
             }, py::arg("arg2"))
        .def("jump", [](PyDisasm& self, unsigned long long offset) {
                 return self.disasm.jump(static_cast<kdlib::MEMOFFSET_64>(offset));
             }, py::arg("arg2"))
        .def("jumprel", [](PyDisasm& self, long long delta) {
                 return self.disasm.jumprel(delta);
             }, py::arg("arg2"))
        .def("__str__", [](PyDisasm& self) { return self.disasm.instruction(); });
}
