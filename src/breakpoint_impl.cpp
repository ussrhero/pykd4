// Hand-written implementation of pykd breakpoints (batch 7).
//
// PyBreakpoint is both the Python object and the kdlib BreakpointCallback, so a
// Python callback (object with onHit/onRemove) is invoked directly on a hit.

#include <pybind11/pybind11.h>

#include "enum_result.h"
#include "gil.h"

#include <kdlib/kdlib.h>

#include "callback_result.h"

#include <string>

namespace py = pybind11;

namespace {

class PyBreakpoint;


class PyBreakpoint : public kdlib::BreakpointCallback
{
public:
    PyBreakpoint(kdlib::BreakpointPtr bp, py::object callback, bool weak)
        : bp(std::move(bp)), callback(std::move(callback)), weak(weak)
    {
    }

    ~PyBreakpoint()
    {
        if (!weak && bp) {
            auto owned = bp;
            bp.reset();
            owned->remove();
        }
    }

    kdlib::DebugCallbackResult onHit() override
    {
        pykd4::AutoAcquirePyState gil;

        try {
            py::object result;

            if (callback && !callback.is_none()) {
                if (py::hasattr(callback, "onHit"))
                    result = callback.attr("onHit")();
                else
                    result = callback();
            } else {
                py::function override = py::get_override(this, "onHit");
                if (!override)
                    return kdlib::DebugCallbackBreak;
                result = override();
            }

            return pykd4::toCallbackResult(result);
        } catch (const py::error_already_set&) {
            return kdlib::DebugCallbackBreak;
        }
    }

    void onRemove() override { bp.reset(); }

    kdlib::BreakpointPtr bp;
    py::object callback;
    bool weak;
};


}  // namespace

// Used by targetProcess::getBreakpoint()/breakpoints() in src/process_impl.cpp.
py::object makeBreakpointObject(const kdlib::BreakpointPtr& bp)
{
    return py::cast(new PyBreakpoint(bp, py::object(), true), py::return_value_policy::take_ownership);
}

void register_breakpoint(py::module_& m)
{
    py::class_<PyBreakpoint>(m, "breakpoint", "Class representing breakpoint")
        .def(py::init([](unsigned long long offset) {
                 auto* breakpoint = new PyBreakpoint(nullptr, py::object(), false);
                 try {
                     breakpoint->bp = kdlib::softwareBreakPointSet(
                         static_cast<kdlib::MEMOFFSET_64>(offset), breakpoint);
                 } catch (...) {
                     delete breakpoint;
                     throw;
                 }
                 return breakpoint;
             }),
             py::arg("arg2"))
        .def(py::init([](unsigned long long offset, size_t size, int accessType) {
                 auto* breakpoint = new PyBreakpoint(nullptr, py::object(), false);
                 try {
                     breakpoint->bp = kdlib::hardwareBreakPointSet(
                         static_cast<kdlib::MEMOFFSET_64>(offset), size,
                         static_cast<kdlib::ACCESS_TYPE>(accessType), breakpoint);
                 } catch (...) {
                     delete breakpoint;
                     throw;
                 }
                 return breakpoint;
             }),
             py::arg("arg2"), py::arg("arg3"), py::arg("arg4"))
        .def("getId", [](PyBreakpoint& self) {
                if (!self.bp)
                    throw py::value_error("breakpoint is removed");
                return static_cast<unsigned long>(self.bp->getId());
             }, "Return breakpoint id")
        .def("getOffset", [](PyBreakpoint& self) {
                if (!self.bp)
                    throw py::value_error("breakpoint is removed");
                return static_cast<unsigned long long>(self.bp->getOffset());
             }, "Return breakpoint offset")
        .def("onHit", [](PyBreakpoint& self) {
                 return pykd4::enumFromValue(
                     "eventResult", static_cast<long long>(self.onHit()));
             },
             "Called when the breakpoint is hit; override in a subclass")
        .def("remove", [](PyBreakpoint& self) {
                if (!self.bp)
                    throw kdlib::DbgException("breakpoint is already removed");
                auto owned = self.bp;
                self.bp.reset();
                owned->remove();
             }, "Remove the breakpoint")
        .def("detach", [](PyBreakpoint& self) -> py::object {
                if (!self.bp || self.weak)
                    throw kdlib::DbgException("breakpoint is already detached");
                self.weak = true;
                return py::cast(new PyBreakpoint(self.bp, py::object(), true),
                                py::return_value_policy::take_ownership);
             }, "Detach the breakpoint from the Python object")
        .def("__str__", [](PyBreakpoint& self) {
                if (!self.bp)
                    return std::string("<removed breakpoint>");
                return "breakpoint at 0x" + std::to_string(self.bp->getOffset());
             });

    m.def("getNumberBreakpoints", []() { return kdlib::getNumberBreakpoints(); });

    m.def("getBp", [](unsigned long index) {
            auto bp = kdlib::getBreakpointByIndex(index);
            return py::cast(new PyBreakpoint(bp, py::object(), true), py::return_value_policy::take_ownership);
         }, py::arg("arg1"), "Return breakpoint by index");

    m.def("setBp",
          [](unsigned long long offset, const py::object& callback) {
              auto* breakpoint = new PyBreakpoint(nullptr, callback, false);
              try {
                  breakpoint->bp = kdlib::softwareBreakPointSet(
                      static_cast<kdlib::MEMOFFSET_64>(offset), breakpoint);
              } catch (...) {
                  delete breakpoint;
                  throw;
              }
              return py::cast(breakpoint, py::return_value_policy::take_ownership);
          },
          py::arg("offset"), py::arg("callback") = py::none(),
          "Set a software breakpoint");

    m.def("setBp",
          [](unsigned long long offset, size_t size, int accessType,
             const py::object& callback) {
              auto* breakpoint = new PyBreakpoint(nullptr, callback, false);
              try {
                  breakpoint->bp = kdlib::hardwareBreakPointSet(
                      static_cast<kdlib::MEMOFFSET_64>(offset), size,
                      static_cast<kdlib::ACCESS_TYPE>(accessType), breakpoint);
              } catch (...) {
                  delete breakpoint;
                  throw;
              }
              return py::cast(breakpoint, py::return_value_policy::take_ownership);
          },
          py::arg("offset"), py::arg("size"), py::arg("accessType"),
          py::arg("callback") = py::none(),
          "Set a hardware breakpoint");

    m.def("removeBp", [](unsigned long id) {
            const auto count = kdlib::getNumberBreakpoints();
            for (unsigned long i = 0; i < count; ++i) {
                auto bp = kdlib::getBreakpointByIndex(i);
                if (bp && static_cast<unsigned long>(bp->getId()) == id) {
                    bp->remove();
                    return;
                }
            }
            throw py::index_error("breakpoint not found");
         }, py::arg("arg1"));

    m.def("removeAllBp", []() {
            while (kdlib::getNumberBreakpoints() > 0) {
                auto bp = kdlib::getBreakpointByIndex(0);
                if (!bp)
                    break;
                bp->remove();
            }
         });
}







