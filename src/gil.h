#pragma once

#include <pybind11/pybind11.h>

// GIL handling ported from the reference pykd (pydbgeng.h / pythreadstate.h).
//
// Blocking debugger calls release the GIL via AutoRestorePyState. A debug
// callback invoked synchronously by kdlib while the GIL is released restores
// the exact thread state that the outer call saved. This matches the reference
// pykd and avoids creating/destroying a fresh Python thread state for every
// event (pybind11's gil_scoped_acquire does that when called after
// PyEval_SaveThread, which crashes on repeated event callbacks).
//
// Callbacks that are invoked while the GIL is already held (some kdlib calls
// do not release it) are handled by the PyGILState_Check() fast path.

namespace pykd4 {

inline PyThreadState*& releasedThreadState()
{
    thread_local PyThreadState* state = nullptr;
    return state;
}

class AutoRestorePyState
{
public:
    AutoRestorePyState()
        : state_(PyEval_SaveThread()), previous_(releasedThreadState())
    {
        releasedThreadState() = state_;
    }

    AutoRestorePyState(const AutoRestorePyState&) = delete;
    AutoRestorePyState& operator=(const AutoRestorePyState&) = delete;

    ~AutoRestorePyState()
    {
        releasedThreadState() = previous_;
        PyEval_RestoreThread(state_);
    }

private:
    PyThreadState* state_;
    PyThreadState* previous_;
};

class AutoAcquirePyState
{
public:
    AutoAcquirePyState()
    {
        if (PyGILState_Check())
            return;

        if (PyThreadState* saved = releasedThreadState()) {
            PyEval_RestoreThread(saved);
            fromSaved_ = true;
        } else {
            gilState_ = PyGILState_Ensure();
            acquired_ = true;
        }
    }

    AutoAcquirePyState(const AutoAcquirePyState&) = delete;
    AutoAcquirePyState& operator=(const AutoAcquirePyState&) = delete;

    ~AutoAcquirePyState()
    {
        if (fromSaved_)
            releasedThreadState() = PyEval_SaveThread();
        else if (acquired_)
            PyGILState_Release(gilState_);
    }

private:
    bool fromSaved_ = false;
    bool acquired_ = false;
    PyGILState_STATE gilState_{};
};

}  // namespace pykd4
