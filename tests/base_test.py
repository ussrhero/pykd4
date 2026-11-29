"""Minimal smoke tests for the pykd4 bootstrap module.

They verify exactly two things:

* the extension imports into CPython as module ``pykd``;
* the kdlib link is observable: ``kdlibLinked`` is exported and calls into
  kdlibcpp (the symbol lives in kdlib/source/win/dbgeng.cpp).

No pykd API is tested yet: it is not ported.
"""

import pykd


def test_module_imports():
    assert pykd.__name__ == "pykd"


def test_module_has_docstring():
    assert "pykd" in (pykd.__doc__ or "")


def test_kdlib_linked_is_callable():
    assert callable(pykd.kdlibLinked)


def test_kdlib_linked_returns_bool():
    assert isinstance(pykd.kdlibLinked(), bool)


def test_kdlib_linked_is_false_outside_debugger():
    # Outside a debugger kdlib has no target, so the check must report False.
    assert pykd.kdlibLinked() is False
