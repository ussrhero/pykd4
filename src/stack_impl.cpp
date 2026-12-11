// Hand-written implementation of pykd.stackFrame and the stack functions
// (batch 5 of docs/PORTING.md).

#include <pybind11/pybind11.h>

#include <kdlib/kdlib.h>

#include <string>

namespace py = pybind11;

// Implemented in src/typedvar_impl.cpp.
py::object makeTypedVarObject(const kdlib::TypedVarPtr& var);

// Implemented in src/variant_impl.cpp.
py::object makeNumVariantObject(const kdlib::NumVariant& value);

namespace {

struct PyStackFrame
{
    kdlib::StackFramePtr frame;
};

PyStackFrame wrap(const kdlib::StackFramePtr& frame)
{
    return PyStackFrame{frame};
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

py::list paramsList(kdlib::StackFrame& frame)
{
    py::list result;
    for (unsigned long i = 0; i < frame.getTypedParamCount(); ++i) {
        result.append(py::make_tuple(frame.getTypedParamName(i),
                                     makeTypedVarObject(frame.getTypedParam(i))));
    }
    return result;
}

py::dict paramsDict(kdlib::StackFrame& frame)
{
    py::dict result;
    for (unsigned long i = 0; i < frame.getTypedParamCount(); ++i) {
        result.attr("__setitem__")(py::cast(frame.getTypedParamName(i)),
                                   makeTypedVarObject(frame.getTypedParam(i)));
    }
    return result;
}

py::list localsList(kdlib::StackFrame& frame)
{
    py::list result;
    for (unsigned long i = 0; i < frame.getLocalVarCount(); ++i) {
        result.append(py::make_tuple(frame.getLocalVarName(i),
                                     makeTypedVarObject(frame.getLocalVar(i))));
    }
    return result;
}

py::dict localsDict(kdlib::StackFrame& frame)
{
    py::dict result;
    for (unsigned long i = 0; i < frame.getLocalVarCount(); ++i) {
        result.attr("__setitem__")(py::cast(frame.getLocalVarName(i)),
                                   makeTypedVarObject(frame.getLocalVar(i)));
    }
    return result;
}

kdlib::TypedVarPtr localByName(kdlib::StackFrame& frame, const std::wstring& name)
{
    if (frame.findStaticVar(name))
        return frame.getStaticVar(name);
    return frame.getLocalVar(name);
}

}  // namespace

// Used by targetThread::stack() in src/process_impl.cpp.
py::object makeStackFrameObject(const kdlib::StackFramePtr& frame)
{
    return py::cast(wrap(frame));
}

void register_stack(py::module_& m)
{
    py::class_<PyStackFrame>(m, "stackFrame", "Class for stack's frame representation")
        .def_property_readonly("ip", [](PyStackFrame& self) {
            return static_cast<unsigned long long>(self.frame->getIP());
        }, "Instruction pointer")
        .def_property_readonly("instructionOffset", [](PyStackFrame& self) {
            return static_cast<unsigned long long>(self.frame->getIP());
        })
        .def_property_readonly("ret", [](PyStackFrame& self) {
            return static_cast<unsigned long long>(self.frame->getRET());
        }, "Return pointer")
        .def_property_readonly("returnOffset", [](PyStackFrame& self) {
            return static_cast<unsigned long long>(self.frame->getRET());
        })
        .def_property_readonly("fp", [](PyStackFrame& self) {
            return static_cast<unsigned long long>(self.frame->getFP());
        }, "Frame pointer")
        .def_property_readonly("frameOffset", [](PyStackFrame& self) {
            return static_cast<unsigned long long>(self.frame->getFP());
        })
        .def_property_readonly("sp", [](PyStackFrame& self) {
            return static_cast<unsigned long long>(self.frame->getSP());
        }, "Stack pointer")
        .def_property_readonly("stackOffset", [](PyStackFrame& self) {
            return static_cast<unsigned long long>(self.frame->getSP());
        })

        .def("getParams", [](PyStackFrame& self) { return paramsList(*self.frame); },
             "Return function parameters as a list of (name, value)")
        .def_property_readonly("params", [](PyStackFrame& self) {
            return paramsDict(*self.frame);
        }, "Return function parameters as a dict (name: value)")
        .def("getParam", [](PyStackFrame& self, const std::wstring& name) {
            return makeTypedVarObject(self.frame->getTypedParam(name));
        }, py::arg("name"), "Return function parameter by name")

        .def("getLocals", [](PyStackFrame& self) { return localsList(*self.frame); },
             "Return function local variables as a list of (name, value)")
        .def_property_readonly("locals", [](PyStackFrame& self) {
            return localsDict(*self.frame);
        }, "Return function local variables as a dict (name: value)")
        .def("getLocal", [](PyStackFrame& self, const std::wstring& name) {
            return makeTypedVarObject(localByName(*self.frame, name));
        }, py::arg("name"), "Return the function local variable by name")

        .def("switchTo", [](PyStackFrame& self) { self.frame->switchTo(); },
             "Make this frame a current")
        .def("isInline", [](PyStackFrame& self) { return self.frame->isInline(); },
             "This virtual frame of inlined function")
        .def("findSymbol", [](PyStackFrame& self) {
            kdlib::MEMDISPLACEMENT displacement = 0;
            const auto symbolName = self.frame->findSymbol(displacement);
            const auto moduleName = kdlib::getModuleName(kdlib::findModuleBase(self.frame->getIP()));
            return py::make_tuple(moduleName, symbolName, displacement);
        }, "Return symbol for frame's instruction pointer")
        .def("getSourceLine", [](PyStackFrame& self) {
            std::wstring fileName;
            unsigned long line = 0;
            self.frame->getSourceLine(fileName, line);
            return py::make_tuple(fileName, line);
        }, "Return source line for stack frame's function")
        .def("__str__", [](PyStackFrame& self) {
            return "frame " + std::to_string(self.frame->getNumber()) +
                   " at 0x" + std::to_string(self.frame->getIP());
        });

    m.def("getStack", [](bool inlineFrames) {
            py::list result;
            const auto stack = kdlib::getStack(inlineFrames);
            for (unsigned long i = 0; i < stack->getFrameCount(); ++i)
                result.append(wrap(stack->getFrame(i)));
            return result;
         }, py::arg("inlineFrames") = false, "Return list of stack frames");
    m.def("getFrame", []() { return wrap(kdlib::getCurrentStackFrame()); },
          "Return the current stack frame");
    m.def("getFrameNumber", []() { return kdlib::getCurrentStackFrameNumber(); });
    m.def("setFrame", [](PyStackFrame& frame) { kdlib::setCurrentStackFrame(frame.frame); },
          py::arg("frame"));
    m.def("setFrame", [](unsigned long index) { kdlib::setCurrentStackFrameByIndex(index); },
          py::arg("index"));
    m.def("resetFrame", []() { kdlib::resetCurrentStackFrame(); });

    m.def("getLocals", []() { return localsList(*kdlib::getCurrentStackFrame()); });
    m.def("getLocal", [](const std::wstring& name) {
            return makeTypedVarObject(localByName(*kdlib::getCurrentStackFrame(), name));
         }, py::arg("name"));
    m.def("getParams", []() { return paramsList(*kdlib::getCurrentStackFrame()); });
    m.def("getParam", [](const std::wstring& name) {
            return makeTypedVarObject(kdlib::getCurrentStackFrame()->getTypedParam(name));
         }, py::arg("name"));

    m.def("stackAlloc", [](unsigned long count) {
            return static_cast<unsigned long long>(kdlib::stackAlloc(static_cast<unsigned short>(count)));
         }, py::arg("byteCount"));
    m.def("stackFree", [](unsigned long count) {
            return static_cast<unsigned long long>(kdlib::stackFree(static_cast<unsigned short>(count)));
         }, py::arg("byteCount"));
    m.def("pushStack", [](const py::object& value) { kdlib::pushInStack(toVariant(value)); },
          py::arg("value"));
    m.def("popStack", []() {
            kdlib::NumVariant value;
            kdlib::popFromStack(value);
            return makeNumVariantObject(value);
         });
    m.def("isLocalKernelDebuggerEnabled", []() { return kdlib::isLocalKernelDebuggerEnabled(); });
}
