// Common numeric base for the reference pykd classes that inherit numVariant:
// module, typeInfo and typedVar.

#pragma once

#include <pybind11/pybind11.h>

#include <kdlib/kdlib.h>

#include <utility>

namespace pykd4 {

struct PyNumVariant
{
    kdlib::NumVariant value;

    PyNumVariant() = default;

    explicit PyNumVariant(kdlib::NumVariant initial)
        : value(std::move(initial))
    {
    }

    virtual ~PyNumVariant() = default;

    // Standalone numVariant objects store their value directly; subclasses
    // override this to read the live value from the debugger object.
    virtual kdlib::NumVariant getValue() const { return value; }
};

}  // namespace pykd4
