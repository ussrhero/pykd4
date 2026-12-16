// Hand-written implementation of pykd.targetSystem / targetProcess / targetThread
// and the session/process functions (batch 3 of docs/PORTING.md).
//
// Classes without ported counterparts (breakpoint, targetHeap, stack) are
// registered as NotImplementedError members so the API parity test stays green.

#include <pybind11/pybind11.h>

#include "gil.h"

#include <kdlib/kdlib.h>

#include <string>

namespace py = pybind11;

// Implemented in src/module_impl.cpp.
py::object makeModuleObject(const kdlib::ModulePtr& module);

// Implemented in src/breakpoint_impl.cpp.
py::object makeBreakpointObject(const kdlib::BreakpointPtr& bp);

// Implemented in src/heap_impl.cpp.
py::object makeTargetHeapObject(const kdlib::TargetHeapPtr& heap);

// Implemented in src/typedvar_impl.cpp.
py::object makeTypedVarObject(const kdlib::TypedVarPtr& var);

// Implemented in src/stack_impl.cpp.
py::object makeStackFrameObject(const kdlib::StackFramePtr& frame);

namespace {

[[noreturn]] void notImplemented(const char* what)
{
    PyErr_Format(PyExc_NotImplementedError, "%s is not implemented yet", what);
    throw py::error_already_set();
}

struct PyTargetSystem
{
    kdlib::TargetSystemPtr system;
};

struct PyTargetProcess
{
    kdlib::TargetProcessPtr process;
};

struct PyTargetThread
{
    kdlib::TargetThreadPtr thread;
};

PyTargetSystem wrapSystem(const kdlib::TargetSystemPtr& system)
{
    return PyTargetSystem{system};
}

PyTargetProcess wrapProcess(const kdlib::TargetProcessPtr& process)
{
    return PyTargetProcess{process};
}

PyTargetThread wrapThread(const kdlib::TargetThreadPtr& thread)
{
    return PyTargetThread{thread};
}

}  // namespace

py::object makeTargetSystemObject(const kdlib::TargetSystemPtr& system)
{
    return py::cast(wrapSystem(system));
}

py::object makeTargetProcessObject(const kdlib::TargetProcessPtr& process)
{
    return py::cast(wrapProcess(process));
}

py::object makeTargetThreadObject(const kdlib::TargetThreadPtr& thread)
{
    return py::cast(wrapThread(thread));
}

void register_process(py::module_& m)
{
    py::class_<PyTargetProcess>(m, "targetProcess", "Class representing target process")
        .def(py::init([]() { return wrapProcess(kdlib::TargetProcess::getCurrent()); }))
        .def(py::init([](unsigned long id) {
                 return wrapProcess(kdlib::TargetProcess::getByIndex(id));
             }),
             py::arg("id"))

        .def_static("getCurrent", []() -> py::object {
                return makeTargetProcessObject(kdlib::TargetProcess::getCurrent());
             })
        .def_static("getNumber", []() { return kdlib::TargetProcess::getNumber(); })
        .def_static("getProcessById", [](unsigned long id) -> py::object {
                return makeTargetProcessObject(kdlib::TargetProcess::getById(id));
             }, py::arg("id"))

        .def_property_readonly("systemID", [](PyTargetProcess& self) {
                return self.process->getSystemId();
             })
        .def_property_readonly("id", [](PyTargetProcess& self) { return self.process->getId(); })
        .def_property_readonly("peb", [](PyTargetProcess& self) {
                return static_cast<unsigned long long>(self.process->getPebOffset());
             })
        .def_property_readonly("exeName", [](PyTargetProcess& self) {
                return self.process->getExecutableName();
             })

        .def("isCurrent", [](PyTargetProcess& self) { return self.process->isCurrent(); })
        .def("setCurrent", [](PyTargetProcess& self) { self.process->setCurrent(); })
        .def("isManaged", [](PyTargetProcess& self) { return self.process->isManaged(); })

        .def("getNumberThreads", [](PyTargetProcess& self) { return self.process->getNumberThreads(); })
        .def("getThread", [](PyTargetProcess& self, unsigned long index) -> py::object {
                return makeTargetThreadObject(self.process->getThreadByIndex(index));
             }, py::arg("index"))
        .def("getThreadById", [](PyTargetProcess& self, unsigned long id) -> py::object {
                return makeTargetThreadObject(self.process->getThreadById(id));
             }, py::arg("id"))
        .def("getThreadBySystemId", [](PyTargetProcess& self, unsigned long id) -> py::object {
                return makeTargetThreadObject(self.process->getThreadBySystemId(id));
             }, py::arg("systemID"))
        .def("currentThread", [](PyTargetProcess& self) -> py::object {
                return makeTargetThreadObject(self.process->getCurrentThread());
             })
        .def("threads", [](PyTargetProcess& self) {
                py::list result;
                for (unsigned long i = 0; i < self.process->getNumberThreads(); ++i)
                    result.append(makeTargetThreadObject(self.process->getThreadByIndex(i)));
                return result;
             })

        .def("getNumberModules", [](PyTargetProcess& self) { return self.process->getNumberModules(); })
        .def("getModule", [](PyTargetProcess& self, unsigned long index) -> py::object {
                return makeModuleObject(self.process->getModuleByIndex(index));
             }, py::arg("index"))
        .def("getModuleByOffset", [](PyTargetProcess& self, unsigned long long offset) -> py::object {
                return makeModuleObject(self.process->getModuleByOffset(offset));
             }, py::arg("offset"))
        .def("getModuleByName", [](PyTargetProcess& self, const std::wstring& name) -> py::object {
                return makeModuleObject(self.process->getModuleByName(name));
             }, py::arg("name"))
        .def("modules", [](PyTargetProcess& self) {
                py::list result;
                for (unsigned long i = 0; i < self.process->getNumberModules(); ++i)
                    result.append(makeModuleObject(self.process->getModuleByIndex(i)));
                return result;
             })

        .def("getNumberBreakpoints", [](PyTargetProcess& self) {
                return self.process->getNumberBreakpoints();
             })
        .def("getBreakpoint", [](PyTargetProcess& self, unsigned long index) -> py::object {
                return makeBreakpointObject(self.process->getBreakpoint(index));
             }, py::arg("index"))
        .def("breakpoints", [](PyTargetProcess& self) {
                py::list result;
                for (unsigned long i = 0; i < self.process->getNumberBreakpoints(); ++i)
                    result.append(makeBreakpointObject(self.process->getBreakpoint(i)));
                return result;
             })
        .def("getManagedHeap", [](PyTargetProcess&) -> py::object {
                return makeTargetHeapObject(kdlib::getManagedHeap());
             })
        .def("getManagedVar", [](PyTargetProcess&, unsigned long long offset) -> py::object {
                return makeTypedVarObject(kdlib::getManagedVar(
                    static_cast<kdlib::MEMOFFSET_64>(offset)));
             }, py::arg("offset"))

        .def("__str__", [](PyTargetProcess& self) {
                return self.process->getExecutableName();
             });

    py::class_<PyTargetThread>(m, "targetThread", "Class representing target thread")
        .def(py::init([]() { return wrapThread(kdlib::TargetThread::getCurrent()); }))
        .def(py::init([](unsigned long id) {
                 return wrapThread(kdlib::TargetThread::getByIndex(id));
             }),
             py::arg("id"))

        .def_static("getCurrent", []() -> py::object {
                return makeTargetThreadObject(kdlib::TargetThread::getCurrent());
             })
        .def_static("getNumber", []() { return kdlib::TargetThread::getNumber(); })
        .def_static("getThreadById", [](unsigned long id) -> py::object {
                return makeTargetThreadObject(kdlib::TargetThread::getById(id));
             }, py::arg("id"))

        .def_property_readonly("id", [](PyTargetThread& self) { return self.thread->getId(); })
        .def_property_readonly("systemID", [](PyTargetThread& self) {
                return self.thread->getSystemId();
             })
        .def_property_readonly("teb", [](PyTargetThread& self) {
                return static_cast<unsigned long long>(self.thread->getTebOffset());
             })
        .def_property_readonly("ip", [](PyTargetThread& self) {
                return static_cast<unsigned long long>(self.thread->getInstructionOffset());
             })
        .def_property_readonly("instructionOffset", [](PyTargetThread& self) {
                return static_cast<unsigned long long>(self.thread->getInstructionOffset());
             })
        .def_property_readonly("sp", [](PyTargetThread& self) {
                return static_cast<unsigned long long>(self.thread->getStackOffset());
             })
        .def_property_readonly("fp", [](PyTargetThread& self) {
                return static_cast<unsigned long long>(self.thread->getFrameOffset());
             })
        .def_property_readonly("frameOffset", [](PyTargetThread& self) {
                return static_cast<unsigned long long>(self.thread->getFrameOffset());
             })
        .def_property_readonly("stackOffset", [](PyTargetThread& self) {
                return static_cast<unsigned long long>(self.thread->getStackOffset());
             })

        .def("isCurrent", [](PyTargetThread& self) { return self.thread->isCurrent(); })
        .def("setCurrent", [](PyTargetThread& self) { self.thread->setCurrent(); })
        .def("stack", [](PyTargetThread& self, bool inlineFrames) {
                py::list result;
                const auto stack = self.thread->getStack(inlineFrames);
                for (unsigned long i = 0; i < stack->getFrameCount(); ++i)
                    result.append(makeStackFrameObject(stack->getFrame(i)));
                return result;
             }, py::arg("inlineFrames") = false, "Return the thread stack frames")
        .def("__str__", [](PyTargetThread& self) {
                return "thread " + std::to_string(self.thread->getSystemId()) +
                       " ip=0x" + std::to_string(self.thread->getInstructionOffset());
             });

    py::class_<PyTargetSystem>(m, "targetSystem", "Class representing target system")
        .def(py::init([]() { return wrapSystem(kdlib::TargetSystem::getCurrent()); }))
        .def(py::init([](unsigned long id) {
                 return wrapSystem(kdlib::TargetSystem::getById(id));
             }),
             py::arg("id"))

        .def_static("getCurrent", []() -> py::object {
                return makeTargetSystemObject(kdlib::TargetSystem::getCurrent());
             })
        .def_static("getNumber", []() { return kdlib::TargetSystem::getNumber(); })
        .def_static("getSystemById", [](unsigned long id) -> py::object {
                return makeTargetSystemObject(kdlib::TargetSystem::getById(id));
             }, py::arg("id"))

        .def_property_readonly("desc", [](PyTargetSystem& self) {
                return self.system->getDescription();
             })
        .def_property_readonly("id", [](PyTargetSystem& self) { return self.system->getId(); })

        .def("isDumpAnalyzing", [](PyTargetSystem& self) { return self.system->isDumpAnalyzing(); })
        .def("isKernelDebugging", [](PyTargetSystem& self) { return self.system->isKernelDebugging(); })
        .def("is64bitSystem", [](PyTargetSystem& self) { return self.system->is64bitSystem(); })
        .def("isCurrent", [](PyTargetSystem& self) { return self.system->isCurrent(); })
        .def("setCurrent", [](PyTargetSystem& self) { self.system->setCurrent(); })

        .def("getNumberProcesses", [](PyTargetSystem& self) {
                return self.system->getNumberProcesses();
             })
        .def("getProcess", [](PyTargetSystem& self, unsigned long index) -> py::object {
                return makeTargetProcessObject(self.system->getProcessByIndex(index));
             }, py::arg("index"))
        .def("getProcessById", [](PyTargetSystem& self, unsigned long id) -> py::object {
                return makeTargetProcessObject(self.system->getProcessById(id));
             }, py::arg("id"))
        .def("getProcessBySystemId", [](PyTargetSystem& self, unsigned long id) -> py::object {
                return makeTargetProcessObject(self.system->getProcessBySystemId(id));
             }, py::arg("systemID"))
        .def("currentProcess", [](PyTargetSystem& self) -> py::object {
                return makeTargetProcessObject(self.system->getCurrentProcess());
             })
        .def("processes", [](PyTargetSystem& self) {
                py::list result;
                for (unsigned long i = 0; i < self.system->getNumberProcesses(); ++i)
                    result.append(makeTargetProcessObject(self.system->getProcessByIndex(i)));
                return result;
             })
        .def("__str__", [](PyTargetSystem& self) {
                return self.system->getDescription();
             });

    // --- session / process functions -------------------------------------
    m.def("attachProcess", [](unsigned long pid, unsigned long debugOptions) {
            pykd4::AutoRestorePyState release;
            return static_cast<unsigned long>(kdlib::attachProcess(
                pid, static_cast<kdlib::ProcessDebugFlags>(debugOptions)));
         }, py::arg("pid"), py::arg("debugOptions") = 1, "Attach debugger to an existing process");
    m.def("attachKernel", [](const std::wstring& connectOptions) {
            pykd4::AutoRestorePyState release;
            kdlib::attachKernel(connectOptions);
         }, py::arg("connectOptions") = L"", "Connect the debugger engine to a kernel target");

    m.def("is64bitSystem", []() { return kdlib::is64bitSystem(); });
    m.def("isKernelDebugging", []() { return kdlib::isKernelDebugging(); });
    m.def("pageSize", []() { return kdlib::getPageSize(); });
    m.def("currentTime", []() { return kdlib::getCurrentTime(); });

    m.def("getCurrentProcessId", []() { return kdlib::getCurrentProcessId(); });
    m.def("getCurrentThreadId", []() { return kdlib::getCurrentThreadId(); });
    m.def("getNumberProcesses", []() { return kdlib::getNumberProcesses(); });
    m.def("getNumberThreads", []() { return kdlib::getNumberThreads(); });
    m.def("getProcessExeName", [](long long id) {
            return kdlib::getProcessExecutableName(static_cast<kdlib::PROCESS_DEBUG_ID>(id));
         }, py::arg("Id") = -1);

    m.def("getIP", []() { return static_cast<unsigned long long>(kdlib::getInstructionOffset()); });
    m.def("getSP", []() { return static_cast<unsigned long long>(kdlib::getStackOffset()); });
    m.def("getFP", []() { return static_cast<unsigned long long>(kdlib::getFrameOffset()); });

    m.def("getTargetProcesses", []() {
            py::list result;
            for (unsigned long i = 0; i < kdlib::getNumberProcesses(); ++i)
                result.append(makeTargetProcessObject(kdlib::TargetProcess::getByIndex(i)));
            return result;
         });

    // --- remaining process/thread/session functions -----------------------
    m.def("getProcessId", [](unsigned long index) {
            return kdlib::getProcessIdByIndex(index);
         }, py::arg("index"));
    m.def("getProcessIdBySystemID", [](unsigned long pid) {
            return kdlib::getProcessIdBySystemId(pid);
         }, py::arg("systemID"));
    m.def("getProcessSystemID", [](long long id) {
            return kdlib::getProcessSystemId(static_cast<kdlib::PROCESS_DEBUG_ID>(id));
         }, py::arg("Id") = -1);
    m.def("getProcessOffset", [](long long id) {
            return static_cast<unsigned long long>(
                kdlib::getProcessOffset(static_cast<kdlib::PROCESS_DEBUG_ID>(id)));
         }, py::arg("Id") = -1);
    m.def("getCurrentProcess", []() {
            return static_cast<unsigned long long>(kdlib::getCurrentProcess());
         });
    m.def("setCurrentProcess", [](unsigned long long offset) {
            kdlib::setCurrentProcess(static_cast<kdlib::MEMOFFSET_64>(offset));
         }, py::arg("offset"));
    m.def("setCurrentProcessId", [](unsigned long id) { kdlib::setCurrentProcessById(id); },
          py::arg("id"));
    m.def("getImplicitProcess", []() {
            return static_cast<unsigned long long>(kdlib::getImplicitProcessOffset());
         });
    m.def("setImplicitProcess", [](unsigned long long offset) {
            kdlib::setImplicitProcess(static_cast<kdlib::MEMOFFSET_64>(offset));
         }, py::arg("offset"));
    m.def("getProcessThreads", []() {
            py::list result;
            auto process = kdlib::TargetProcess::getCurrent();
            for (unsigned long i = 0; i < process->getNumberThreads(); ++i)
                result.append(process->getThreadByIndex(i)->getId());
            return result;
         });

    m.def("getThreadId", [](unsigned long index) {
            return kdlib::getThreadIdByIndex(index);
         }, py::arg("index"));
    m.def("getThreadIdByOffset", [](unsigned long long offset) {
            return kdlib::getThreadIdByOffset(static_cast<kdlib::MEMOFFSET_64>(offset));
         }, py::arg("offset"));
    m.def("getThreadIdBySystemID", [](long long tid) {
            return kdlib::getThreadIdBySystemId(static_cast<kdlib::THREAD_ID>(tid));
         }, py::arg("systemID") = -1);
    m.def("getThreadSystemID", [](long long id) {
            return kdlib::getThreadSystemId(static_cast<kdlib::THREAD_DEBUG_ID>(id));
         }, py::arg("id") = -1);
    m.def("getThreadOffset", [](long long id) {
            return static_cast<unsigned long long>(
                kdlib::getThreadOffset(static_cast<kdlib::THREAD_DEBUG_ID>(id)));
         }, py::arg("id") = -1);
    m.def("getCurrentThread", []() {
            return static_cast<unsigned long long>(kdlib::getCurrentThread());
         });
    m.def("setCurrentThread", [](unsigned long long offset) {
            kdlib::setCurrentThread(static_cast<kdlib::MEMOFFSET_64>(offset));
         }, py::arg("offset"));
    m.def("setCurrentThreadId", [](unsigned long id) { kdlib::setCurrentThreadById(id); },
          py::arg("id"));
    m.def("getImplicitThread", []() {
            return static_cast<unsigned long long>(kdlib::getImplicitThreadOffset());
         });
    m.def("setImplicitThread", [](unsigned long long offset) {
            kdlib::setImplicitThread(static_cast<kdlib::MEMOFFSET_64>(offset));
         }, py::arg("offset"));

    m.def("getModulesList", []() {
            py::list result;
            auto process = kdlib::TargetProcess::getCurrent();
            if (!process)
                return result;
            for (unsigned long i = 0; i < process->getNumberModules(); ++i)
                result.append(makeModuleObject(process->getModuleByIndex(i)));
            return result;
         });
    m.def("breakin", []() {
            pykd4::AutoRestorePyState release;
            kdlib::targetBreak();
         });

    m.def("setIP", [](unsigned long long offset) {
            kdlib::setInstructionOffset(static_cast<kdlib::MEMOFFSET_64>(offset));
         }, py::arg("offset"));
    m.def("setSP", [](unsigned long long offset) {
            kdlib::setStackOffset(static_cast<kdlib::MEMOFFSET_64>(offset));
         }, py::arg("offset"));
    m.def("setFP", [](unsigned long long offset) {
            kdlib::setFrameOffset(static_cast<kdlib::MEMOFFSET_64>(offset));
         }, py::arg("offset"));
}

