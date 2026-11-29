// pykd4 — bootstrap Python module "pykd".
//
// pykd4 is a plain CPython extension module: the WinDbg side is provided by
// pykd-ext, which hosts the interpreter and imports "pykd". There are no
// WinDbg extension entry points here.
//
// Scope of this step (deliberately minimal):
//   1) the module must import into CPython 3.14 as "pykd";
//   2) kdlibcpp must really be linked in.
//
// Point (2) is why kdlibLinked() calls kdlib::isInintilized(): that function is
// defined in kdlib/source/win/dbgeng.cpp (not inline), so a successful build
// proves the vcpkg port "kdlibcpp" is present and linked. Outside a debugger it
// returns false without touching dbgeng, so the call is safe in plain Python.
//
// Nothing here is part of the pykd API yet: the API port starts on the next step.

#include <pybind11/pybind11.h>

#include <kdlib/kdlib.h>

namespace py = pybind11;

PYBIND11_MODULE(pykd, m)
{
    m.doc() = "pykd4 bootstrap module: the pykd API is not ported yet";

    m.def("kdlibLinked", []() { return kdlib::isInintilized(); },
          "True when kdlibcpp is linked into the module and a target is initialized");
}
