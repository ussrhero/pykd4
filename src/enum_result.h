#pragma once

#include <pybind11/pybind11.h>

namespace pykd4 {

// Return the named Python enum member for a value, or an unnamed enum value
// when the underlying C++ enum has no matching named member.
pybind11::object enumFromValue(const char* enumName, long long value);

}  // namespace pykd4
