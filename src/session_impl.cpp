// Hand-written implementation of pykd session/dump/host functions (batch 9c).

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <kdlib/kdlib.h>

#include <windows.h>

#include <string>
#include <vector>

namespace py = pybind11;

void register_session(py::module_& m)
{
    m.def("getExecutionStatus", []() {
            return static_cast<int>(kdlib::targetExecutionStatus());
         }, "Return the target execution status");

    m.def("getDebugOptions", []() {
            return static_cast<unsigned long>(kdlib::getDebugOptions());
         }, "Return the debug options");
    m.def("changeDebugOptions", [](unsigned long addOptions, unsigned long removeOptions) {
            kdlib::changeDebugOptions(addOptions, removeOptions);
         }, py::arg("addOptions"), py::arg("removeOptions"));

    m.def("writeDump", [](const std::wstring& fileName, bool smallDump) {
            kdlib::writeDump(fileName, smallDump);
         }, py::arg("fileName"), py::arg("smallDump"));
    m.def("closeDump", [](long long id) {
            kdlib::closeDump(static_cast<kdlib::PROCESS_DEBUG_ID>(id));
         }, py::arg("id") = -1);

    m.def("remoteConnect", [](const std::wstring& options) {
            kdlib::remote_initialize(options);
         }, py::arg("connectOptions"));

    m.def("systemUptime", []() { return kdlib::getSystemUptime(); });

    m.def("bugCheckData", []() {
            kdlib::SystemCrashInfo crashInfo{};
            kdlib::getSystemCrashInfo(crashInfo);

            py::list result;
            result.append(crashInfo.code);
            for (unsigned long i = 0; i < crashInfo.paramterCount; ++i)
                result.append(crashInfo.parameters[i]);
            return py::tuple(result);
         });

    m.def("getLocalProcesses", []() {
            std::vector<kdlib::LiveProcessInfo> processes;
            kdlib::getLiveProcessesList(processes);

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
