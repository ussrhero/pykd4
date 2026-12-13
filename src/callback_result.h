// Conversion of a Python callback result to kdlib::DebugCallbackResult
// (same rules as the reference pykd: None -> Proceed, bool -> Break/Proceed,
// integer eventResult -> that value, anything else -> Break).

#pragma once

#include <pybind11/pybind11.h>

#include <kdlib/kdlib.h>

namespace py = pybind11;

namespace pykd4 {

inline kdlib::DebugCallbackResult toCallbackResult(const py::object& result)
{
    if (result.is_none())
        return kdlib::DebugCallbackProceed;

    if (py::isinstance<py::bool_>(result))
        return result.cast<bool>() ? kdlib::DebugCallbackBreak : kdlib::DebugCallbackProceed;

    if (py::isinstance<py::int_>(result)) {
        const int value = result.cast<int>();
        if (value >= 0 && value < static_cast<int>(kdlib::DebugCallbackMax))
            return static_cast<kdlib::DebugCallbackResult>(value);
    }

    return kdlib::DebugCallbackBreak;
}

}  // namespace pykd4
