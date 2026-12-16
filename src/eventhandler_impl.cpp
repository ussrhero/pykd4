// Hand-written implementation of pykd.eventHandler (batch 6b).
//
// kdlib::EventHandler registers itself as a debug-events callback in its
// constructor and unregisters in the destructor. Python subclasses override the
// methods; the trampoline forwards each virtual call back into Python.

#include <pybind11/pybind11.h>

#include "gil.h"

#include <kdlib/kdlib.h>

#include "callback_result.h"

#include <string>

namespace py = pybind11;

// Implemented in src/dbgout_impl.cpp.
py::object makeExceptionInfoObject(const kdlib::ExceptionInfo& info);

namespace {

class PyEventHandler : public kdlib::EventHandler
{
public:
    using kdlib::EventHandler::EventHandler;

    kdlib::DebugCallbackResult onBreakpoint(kdlib::BREAKPOINT_ID bpId) override
    {
        pykd4::AutoAcquirePyState gil;
        return callResult("onBreakpoint", py::int_(bpId));
    }

    kdlib::DebugCallbackResult onException(const kdlib::ExceptionInfo& info) override
    {
        pykd4::AutoAcquirePyState gil;
        return callResult("onException", makeExceptionInfoObject(info));
    }

    kdlib::DebugCallbackResult onModuleLoad(kdlib::MEMOFFSET_64 offset,
                                            const std::wstring& name) override
    {
        pykd4::AutoAcquirePyState gil;
        return callResult("onLoadModule", py::int_(offset), py::cast(name));
    }

    kdlib::DebugCallbackResult onModuleUnload(kdlib::MEMOFFSET_64 offset,
                                              const std::wstring& name) override
    {
        pykd4::AutoAcquirePyState gil;
        return callResult("onUnloadModule", py::int_(offset), py::cast(name));
    }

    kdlib::DebugCallbackResult onThreadStart() override
    {
        return callResult("onThreadStart");
    }

    kdlib::DebugCallbackResult onThreadStop() override
    {
        return callResult("onThreadStop");
    }

    void onExecutionStatusChange(kdlib::ExecutionStatus status) override
    {
        pykd4::AutoAcquirePyState gil;
        callVoid("onExecutionStatusChange", py::int_(static_cast<int>(status)));
    }

    void onCurrentThreadChange(kdlib::THREAD_DEBUG_ID threadId) override
    {
        pykd4::AutoAcquirePyState gil;
        callVoid("onCurrentThreadChange", py::int_(threadId));
    }

    void onChangeLocalScope() override { callVoid("onChangeLocalScope"); }
    void onChangeSymbolPaths() override { callVoid("onChangeSymbolPaths"); }
    void onChangeBreakpoints() override { callVoid("onChangeBreakpoints"); }
    void onStartInput() override { callVoid("onStartInput"); }
    void onStopInput() override { callVoid("onStopInput"); }

    void onDebugOutput(const std::wstring& text, kdlib::OutputFlag flag) override
    {
        pykd4::AutoAcquirePyState gil;
        callVoid("onDebugOutput", py::cast(text), py::int_(static_cast<int>(flag)));
    }

private:
    template <typename... Args>
    kdlib::DebugCallbackResult callResult(const char* name, Args&&... args)
    {
        pykd4::AutoAcquirePyState gil;
        py::function override =
            py::get_override(static_cast<const kdlib::EventHandler*>(this), name);
        if (!override)
            return kdlib::DebugCallbackNoChange;

        py::object result = override(std::forward<Args>(args)...);
        return pykd4::toCallbackResult(result);
    }

    template <typename... Args>
    void callVoid(const char* name, Args&&... args)
    {
        pykd4::AutoAcquirePyState gil;
        py::function override =
            py::get_override(static_cast<const kdlib::EventHandler*>(this), name);
        if (override)
            override(std::forward<Args>(args)...);
    }
};

}  // namespace

void register_eventhandler(py::module_& m)
{
    py::class_<kdlib::EventHandler, PyEventHandler>(
        m, "eventHandler", "Base class for overriding and handling debug notifications")
        .def(py::init<>())
        .def("onBreakpoint",
             [](kdlib::EventHandler&, int) { return static_cast<int>(kdlib::DebugCallbackNoChange); },
             py::arg("bpId"))
        .def("onLoadModule",
             [](kdlib::EventHandler&, unsigned long long, const std::wstring&) {
                 return static_cast<int>(kdlib::DebugCallbackNoChange);
             },
             py::arg("offset"), py::arg("name"))
        .def("onUnloadModule",
             [](kdlib::EventHandler&, unsigned long long, const std::wstring&) {
                 return static_cast<int>(kdlib::DebugCallbackNoChange);
             },
             py::arg("offset"), py::arg("name"))
        .def("onException",
             [](kdlib::EventHandler&, py::object) { return static_cast<int>(kdlib::DebugCallbackNoChange); },
             py::arg("exceptionInfo"))
        .def("onThreadStart",
             [](kdlib::EventHandler&) { return static_cast<int>(kdlib::DebugCallbackNoChange); })
        .def("onThreadStop",
             [](kdlib::EventHandler&) { return static_cast<int>(kdlib::DebugCallbackNoChange); })
        .def("onExecutionStatusChange",
             [](kdlib::EventHandler&, int) {}, py::arg("status"))
        .def("onCurrentThreadChange",
             [](kdlib::EventHandler&, int) {}, py::arg("threadId"))
        .def("onChangeLocalScope", [](kdlib::EventHandler&) {})
        .def("onChangeSymbolPaths", [](kdlib::EventHandler&) {})
        .def("onChangeBreakpoints", [](kdlib::EventHandler&) {})
        .def("onDebugOutput",
             [](kdlib::EventHandler&, const std::wstring&, int) {},
             py::arg("text"), py::arg("flag"))
        .def("onStartInput", [](kdlib::EventHandler&) {})
        .def("onStopInput", [](kdlib::EventHandler&) {});
}




