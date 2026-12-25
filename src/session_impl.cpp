// Hand-written implementation of pykd session/dump/host functions (batch 9c).

#include <pybind11/pybind11.h>

#include "enum_result.h"
#include "gil.h"
#include <pybind11/stl.h>

#include <kdlib/kdlib.h>

#include <windows.h>

#include <string>
#include <vector>

namespace py = pybind11;

void register_session(py::module_& m)
{
    m.def("getExecutionStatus", []() {
            kdlib::ExecutionStatus status;
            {
                pykd4::AutoRestorePyState release;
                status = kdlib::targetExecutionStatus();
            }
            return pykd4::enumFromValue(
                "executionStatus", static_cast<long long>(status));
         }, "Return the target execution status");

    m.def("getDebugOptions", []() {
            pykd4::AutoRestorePyState release;
            return static_cast<unsigned long>(kdlib::getDebugOptions());
         }, "Return the debug options");
    m.def("changeDebugOptions", [](unsigned long addOptions, unsigned long removeOptions) {
            pykd4::AutoRestorePyState release;
            kdlib::changeDebugOptions(addOptions, removeOptions);
         }, py::arg("arg1"), py::arg("arg2"));

    m.def("writeDump", [](const std::wstring& fileName, bool smallDump) {
            pykd4::AutoRestorePyState release;
            kdlib::writeDump(fileName, smallDump);
         }, py::arg("arg1"), py::arg("arg2"));
    m.def("closeDump", [](long long id) {
            pykd4::AutoRestorePyState release;
            kdlib::closeDump(static_cast<kdlib::PROCESS_DEBUG_ID>(id));
         }, py::arg("id") = -1);

    m.def("remoteConnect", [](const std::wstring& options) {
            pykd4::AutoRestorePyState release;
            kdlib::remote_initialize(options);
         }, py::arg("arg1"));

    m.def("systemUptime", []() {
            pykd4::AutoRestorePyState release;
            return kdlib::getSystemUptime();
         });

    m.def("bugCheckData", []() {
            kdlib::SystemCrashInfo crashInfo{};
            {
                pykd4::AutoRestorePyState release;
                kdlib::getSystemCrashInfo(crashInfo);
            }

            py::list result;
            result.append(crashInfo.code);
            for (unsigned long i = 0; i < crashInfo.paramterCount; ++i)
                result.append(crashInfo.parameters[i]);
            return py::tuple(result);
         });

    m.def("getLocalProcesses", []() {
            std::vector<kdlib::LiveProcessInfo> processes;
            {
                pykd4::AutoRestorePyState release;
                kdlib::getLiveProcessesList(processes);
            }

            py::list result;
            for (const auto& process : processes)
                result.append(py::make_tuple(process.pid, process.name, process.user));
            return result;
         });

    m.def("isWindbgExt", []() {
            py::object stdoutObject = py::module_::import("sys").attr("stdout");
            return py::hasattr(stdoutObject, "writedml");
         });

    m.def("getHostProcessPath", []() {
            std::vector<wchar_t> buffer(0x1000);
            const DWORD size = GetModuleFileNameW(nullptr, buffer.data(),
                                                  static_cast<DWORD>(buffer.size()));
            return std::wstring(buffer.data(), size);
         });
}
