// Hand-written implementation of pykd output (dout/din/dprint), last debug
// event/exception and systemVersion (batch 6 of docs/PORTING.md).

#include <pybind11/pybind11.h>

#include "enum_result.h"
#include "gil.h"

#include <kdlib/kdlib.h>

#include <string>

namespace py = pybind11;

namespace {

struct PySysVersion
{
    kdlib::SystemInfo info;
};

struct PyDebugEvent
{
    kdlib::EventType type = kdlib::EventTypeNoEvent;
    kdlib::PROCESS_DEBUG_ID process = 0;
    kdlib::THREAD_DEBUG_ID thread = 0;
};

struct PyExceptionInfo
{
    kdlib::ExceptionInfo info{};
};

[[noreturn]] void notImplemented(const char* what)
{
    PyErr_Format(PyExc_NotImplementedError, "%s is not implemented yet", what);
    throw py::error_already_set();
}

}  // namespace

// Used by the eventHandler trampoline in src/eventhandler_impl.cpp.
py::object makeExceptionInfoObject(const kdlib::ExceptionInfo& info)
{
    return py::cast(PyExceptionInfo{info});
}

void register_dbgout(py::module_& m)
{
    // Reference pykd writes dprint/dprintln to Python's sys.stdout (so it works
    // in the REPL and in scripts), using writedml when available and dml is set.
    const auto writeToStdout = [](const std::wstring& text, bool dml) {
        // NB: cannot name this variable `stdout` - windows.h defines it as a macro.
        py::object stream = py::module_::import("sys").attr("stdout");
        if (dml && py::hasattr(stream, "writedml"))
            stream.attr("writedml")(text);
        else
            stream.attr("write")(text);
    };

    m.def("dprint", [writeToStdout](const std::wstring& text, bool dml) {
            writeToStdout(text, dml);
         },
         py::arg("str"), py::arg("dml") = false, "Print a string to stdout");
    m.def("dprintln", [writeToStdout](const std::wstring& text, bool dml) {
            writeToStdout(text + L"\n", dml);
         },
         py::arg("str"), py::arg("dml") = false,
         "Print a string followed by a newline to stdout");
    m.def("dinput", [](const std::wstring& text) {
            pykd4::AutoRestorePyState release;
            kdlib::dinput(text);
         },
          py::arg("arg1"), "Request a line of input from the debugger");
    m.def("setStatusMessage", [](const std::wstring& text) {
            pykd4::AutoRestorePyState release;
            kdlib::setStatusMessage(text);
         },
          py::arg("arg1"), "Set the status bar message");

    py::class_<kdlib::DbgOut>(m, "dout", "Debugger output stream")
        .def("write", [](kdlib::DbgOut& self, const std::wstring& text) {
                pykd4::AutoRestorePyState release;
                self.write(text);
             },
             py::arg("arg2"))
        .def("writedml", [](kdlib::DbgOut& self, const std::wstring& text) {
                pykd4::AutoRestorePyState release;
                self.writedml(text);
             }, py::arg("arg2"))
        .def("flush", [](kdlib::DbgOut&) {})
        .def("isatty", [](kdlib::DbgOut&) { return false; })
        .def_property_readonly("closed", [](kdlib::DbgOut&) { return false; })
        .def_property_readonly("encoding", [](kdlib::DbgOut&) { return std::string("utf-8"); });

    py::class_<kdlib::DbgIn>(m, "din", "Debugger input stream")
        .def("readline", [](kdlib::DbgIn& self) {
                pykd4::AutoRestorePyState release;
                return self.readline();
             })
        .def_property_readonly("closed", [](kdlib::DbgIn&) { return false; })
        .def_property_readonly("encoding", [](kdlib::DbgIn&) { return std::string("utf-8"); });

    m.def("dbgCommand", [](const std::wstring& command, bool suppressOutput,
                           unsigned long /*outputMask*/) {
            pykd4::AutoRestorePyState release;
            return kdlib::debugCommand(command, suppressOutput);
         },
         py::arg("command"), py::arg("suppressOutput") = false, py::arg("outputMask") = 0,
         "Execute a debugger command and return its output");

    m.def("getSystemVersion", []() {
            PySysVersion version;
            kdlib::getSystemInfo(version.info);
            return version;
         });

    py::class_<PySysVersion>(m, "systemVersion", "Operation system version")
        .def_property_readonly("win32Major", [](PySysVersion& self) {
            return self.info.majorVersion;
        })
        .def_property_readonly("win32Minor", [](PySysVersion& self) {
            return self.info.minorVersion;
        })
        .def_property_readonly("servicePack", [](PySysVersion& self) {
            return self.info.servicePackNumber;
        })
        .def_property_readonly("buildNumber", [](PySysVersion& self) {
            return self.info.buildNumber;
        })
        .def_property_readonly("buildString", [](PySysVersion& self) {
            return self.info.buildDescription;
        })
        .def("__str__", [](PySysVersion& self) {
            return "Windows " + std::to_string(self.info.majorVersion) + "." +
                   std::to_string(self.info.minorVersion) + " build " +
                   std::to_string(self.info.buildNumber);
        });

    m.def("getLastEvent", []() {
            PyDebugEvent event;
            event.type = kdlib::getLastEventType();
            event.process = kdlib::getLastEventProcessId();
            event.thread = kdlib::getLastEventThreadId();
            return event;
         });

    py::class_<PyDebugEvent>(m, "debugEvent", "Last debug event")
        .def_property_readonly("type", [](PyDebugEvent& self) {
            return pykd4::enumFromValue(
                "eventType", static_cast<long long>(self.type));
        })
        .def_property_readonly("process", [](PyDebugEvent& self) { return self.process; })
        .def_property_readonly("thread", [](PyDebugEvent& self) { return self.thread; });

    m.def("getLastException", []() {
            PyExceptionInfo info;
            info.info = kdlib::getLastException();
            return info;
         });

    py::class_<PyExceptionInfo>(m, "exceptionInfo", "Last debug exception")
        .def_property_readonly("firstChance", [](PyExceptionInfo& self) {
            return self.info.firstChance;
        })
        .def_property_readonly("exceptionCode", [](PyExceptionInfo& self) {
            return self.info.exceptionCode;
        })
        .def_property_readonly("exceptionFlags", [](PyExceptionInfo& self) {
            return self.info.exceptionFlags;
        })
        .def_property_readonly("exceptionRecord", [](PyExceptionInfo& self) {
            return static_cast<unsigned long long>(self.info.exceptionRecord);
        })
        .def_property_readonly("exceptionAddress", [](PyExceptionInfo& self) {
            return static_cast<unsigned long long>(self.info.exceptionAddress);
        })
        .def_property_readonly("parameters", [](PyExceptionInfo& self) {
            py::list result;
            for (unsigned long i = 0; i < self.info.parameterCount; ++i)
                result.append(self.info.parameters[i]);
            return result;
        })
        .def("__str__", [](PyExceptionInfo& self) {
            return "exception 0x" + std::to_string(self.info.exceptionCode) +
                   " at 0x" + std::to_string(self.info.exceptionAddress) +
                   (self.info.firstChance ? " (first chance)" : " (second chance)");
        });

    m.def("getOutputMask", []() {
            return static_cast<unsigned long>(kdlib::getOutputFlags());
         },
         "Get output mask");
    m.def("setOutputMask", [](unsigned long mask) { kdlib::setOutputFlags(mask); },
          py::arg("arg1"), "Set output mask");
}
