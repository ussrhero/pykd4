// Hand-written implementations that replace generated stubs.
//
// tools/gen_stubs.py skips every name listed in tools/implemented.txt, so a
// name is registered exactly once: here when ported, in src/pykd.cpp while it
// is still a stub.
//
// Ported so far:
//   * the pykd exception hierarchy (DbgException and its subclasses) plus the
//     kdlib -> Python exception translator;
//   * startProcess / loadDump, the entry points that let the module be used
//     without an already running debugger.

#include <pybind11/pybind11.h>

#include "gil.h"

#include <kdlib/kdlib.h>

#include <exception>
#include <string>

namespace py = pybind11;

namespace {

// Exception classes are created with PyErr_NewExceptionWithDoc, like the
// reference pykd does, so that "except pykd.DbgException" works and the
// class hierarchy matches (TypeException derives from SymbolException, the
// rest from DbgException).
PyObject* g_dbgException = nullptr;
PyObject* g_memoryException = nullptr;
PyObject* g_symbolException = nullptr;
PyObject* g_typeException = nullptr;
PyObject* g_cpuException = nullptr;
PyObject* g_callException = nullptr;

PyObject* createException(const char* name, const char* doc, PyObject* base)
{
    PyObject* exceptionClass = PyErr_NewExceptionWithDoc(name, doc, base, nullptr);
    if (!exceptionClass)
        throw py::error_already_set();
    return exceptionClass;
}

void callFailed(const char* what)
{
    PyErr_Format(PyExc_RuntimeError, "failed to register %s", what);
    throw py::error_already_set();
}

}  // namespace

// Implemented in src/module_impl.cpp.
void register_module(py::module_& m);

// Implemented in src/memory_impl.cpp.
void register_memory(py::module_& m);

// Implemented in src/variant_impl.cpp.
void register_variant(py::module_& m);

// Implemented in src/typeinfo_impl.cpp.
void register_typeinfo(py::module_& m);

// Implemented in src/typedvar_impl.cpp.
void register_typedvar(py::module_& m);

// Implemented in src/process_impl.cpp.
void register_process(py::module_& m);

// Implemented in src/symbols_impl.cpp.
void register_symbols(py::module_& m);

// Implemented in src/providers_impl.cpp.
void register_providers(py::module_& m);

// Implemented in src/stack_impl.cpp.
void register_stack(py::module_& m);

// Implemented in src/dbgout_impl.cpp.
void register_dbgout(py::module_& m);

// Implemented in src/expr_impl.cpp.
void register_expr(py::module_& m);

// Implemented in src/eventhandler_impl.cpp.
void register_eventhandler(py::module_& m);

// Implemented in src/breakpoint_impl.cpp.
void register_breakpoint(py::module_& m);

// Implemented in src/cpu_impl.cpp.
void register_cpu(py::module_& m);

// Implemented in src/disasm_impl.cpp.
void register_disasm(py::module_& m);

// Implemented in src/call_impl.cpp.
void register_call(py::module_& m);

// Implemented in src/memory_write_impl.cpp.
void register_memory_write(py::module_& m);

// Implemented in src/session_impl.cpp.
void register_session(py::module_& m);

// Implemented in src/heap_impl.cpp.
void register_heap(py::module_& m);

void register_implemented(py::module_& m)
{
#ifndef PYKD_VERSION
#define PYKD_VERSION "4.0.0"
#endif
    m.attr("__version__") = PYKD_VERSION;

    g_dbgException = createException("pykd.DbgException", "Pykd base exception class", nullptr);
    g_memoryException =
        createException("pykd.MemoryException", "Target memory access exception class", g_dbgException);
    g_symbolException = createException("pykd.SymbolException", "Symbol exception", g_dbgException);
    g_typeException = createException("pykd.TypeException", "type exception", g_symbolException);
    g_callException = createException("pykd.CallException", "Function call exception", g_dbgException);
    g_cpuException = createException("pykd.CPUException", "CPU exception", g_dbgException);

    m.attr("DbgException") = py::reinterpret_borrow<py::object>(g_dbgException);
    m.attr("MemoryException") = py::reinterpret_borrow<py::object>(g_memoryException);
    m.attr("SymbolException") = py::reinterpret_borrow<py::object>(g_symbolException);
    m.attr("TypeException") = py::reinterpret_borrow<py::object>(g_typeException);
    m.attr("CallException") = py::reinterpret_borrow<py::object>(g_callException);
    m.attr("CPUException") = py::reinterpret_borrow<py::object>(g_cpuException);

    // kdlib throws a hierarchy rooted at std::exception; map the most derived
    // types first. The reference pykd maps kdlib::IndexException to the builtin
    // IndexError and everything else to the matching pykd class.
    py::register_exception_translator([](std::exception_ptr p) {
        try {
            if (p)
                std::rethrow_exception(p);
        } catch (const kdlib::IndexException&) {
            PyErr_SetString(PyExc_IndexError, "Index out of range");
        } catch (const kdlib::TypeException& e) {
            PyErr_SetString(g_typeException, e.what());
        } catch (const kdlib::SymbolException& e) {
            PyErr_SetString(g_symbolException, e.what());
        } catch (const kdlib::MemoryException& e) {
            PyErr_SetString(g_memoryException, e.what());
        } catch (const kdlib::CPUException& e) {
            PyErr_SetString(g_cpuException, e.what());
        } catch (const kdlib::CallException& e) {
            PyErr_SetString(g_callException, e.what());
        } catch (const kdlib::DbgException& e) {
            PyErr_SetString(g_dbgException, e.what());
        }
    });

    // kdlib initializes the debug engine lazily: startProcess/loadDump call
    // kdlib::initialize() themselves when no engine is running yet.
    m.def(
        "startProcess",
        [](const std::wstring& commandLine, unsigned long debugOptions) {
            pykd4::AutoRestorePyState release;
            return static_cast<unsigned long>(
                kdlib::startProcess(commandLine, static_cast<kdlib::ProcessDebugFlags>(debugOptions)));
        },
        py::arg("commandline"),
        py::arg("debugOptions") = static_cast<unsigned long>(kdlib::ProcessDebugDefault),
        "Start a process under the debugger and return its debug process id");

    m.def(
        "loadDump",
        [](const std::wstring& fileName) {
            pykd4::AutoRestorePyState release;
            return static_cast<unsigned long>(kdlib::loadDump(fileName));
        },
        py::arg("fileName"),
        "Load a crash dump and return its debug process id");

    // --- debug session lifecycle ------------------------------------------
    // The reference pykd exposes these as "console mode" entry points; kdlib
    // owns the engine, so they map one-to-one.
    m.def(
        "initialize",
        []() {
            pykd4::AutoRestorePyState release;
            return kdlib::initialize();
        },
        "Initialize the local debug engine, only for console mode");

    m.def(
        "deinitialize",
        []() {
            pykd4::AutoRestorePyState release;
            kdlib::uninitialize();
        },
        "Deinitialize the debug engine, only for console mode");

    m.def(
        "go",
        []() {
            pykd4::AutoRestorePyState release;
            return static_cast<int>(kdlib::targetGo());
        },
        "Go debugging");

    m.def(
        "killProcess",
        [](long long id) {
            pykd4::AutoRestorePyState release;
            kdlib::terminateProcess(static_cast<kdlib::PROCESS_DEBUG_ID>(id));
        },
        py::arg("id") = -1,
        "Stop debugging and terminate the current process");

    m.def(
        "killAllProcesses",
        []() {
            pykd4::AutoRestorePyState release;
            kdlib::terminateAllProcesses();
        },
        "Detach from all processes and terminate them");

    m.def(
        "detachProcess",
        [](long long id) {
            pykd4::AutoRestorePyState release;
            kdlib::detachProcess(static_cast<kdlib::PROCESS_DEBUG_ID>(id));
        },
        py::arg("id") = -1,
        "Detach from the current process");

    m.def(
        "detachAllProcesses",
        []() {
            pykd4::AutoRestorePyState release;
            kdlib::detachAllProcesses();
        },
        "Detach from all processes");

    m.def(
        "isDumpAnalyzing",
        []() {
            pykd4::AutoRestorePyState release;
            return kdlib::isDumpAnalyzing();
        },
        "True when the current target is a crash dump");

    m.def(
        "getDumpType",
        []() {
            pykd4::AutoRestorePyState release;
            return static_cast<int>(kdlib::getDumpType());
        },
        "Type of the dump being analyzed");

    m.def(
        "getDumpFormat",
        []() {
            pykd4::AutoRestorePyState release;
            return static_cast<unsigned long>(kdlib::getDumpFormat());
        },
        "Format flags of the dump being analyzed");

    register_module(m);
    register_memory(m);
    register_variant(m);
    register_typeinfo(m);
    register_typedvar(m);
    register_process(m);
    register_symbols(m);
    register_providers(m);
    register_stack(m);
    register_dbgout(m);
    register_expr(m);
    register_eventhandler(m);
    register_breakpoint(m);
    register_cpu(m);
    register_disasm(m);
    register_call(m);
    register_memory_write(m);
    register_session(m);
    register_heap(m);
}
