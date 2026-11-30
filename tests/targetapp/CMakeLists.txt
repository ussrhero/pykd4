# targetapp — debuggee fixture for the pykd test suites.
#
# Copied from kdlibcpp (MIT): kdlib/tests/targetapp + kdlib/tests/comdate +
# kdlib/include/test. See README.md for provenance. The layout keeps every
# translation unit in source/ so that `#include "stdafx.h"` from the comdate
# sources resolves exactly as it does upstream.
#
# The executable deliberately mirrors the upstream build flags: /Od /Zi and
# /DEBUG /OPT:NOREF, so the PDB keeps the global data symbols the tests read
# (helloStr, ucharArray, CdeclFunc, ...).
#
# Deviations from upstream (documented in README.md): the stdafx precompiled
# header shim is dropped (pykd4 does not use PCH) and the sources are re-encoded
# from cp1251 to UTF-8, so the global /utf-8 is enough.

add_executable(targetapp
    source/targetapp.cpp
    source/memtest.cpp
    source/test_cv_allreg.cpp
    source/testfunc.cpp
    source/testvars.cpp
)

target_include_directories(targetapp PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/source"
)

# Upstream project settings (targetapp.vcxproj): /Od /Zi and Unicode defines.
# /Ob0 counters the Release /Ob2 that would otherwise inline the test functions
# and leave "function has no body" in symbols; /Zc:strictStrings- keeps pre-C++17
# char* = "literal" working now that /permissive- is no longer global.
target_compile_definitions(targetapp PRIVATE UNICODE _UNICODE)
target_compile_options(targetapp PRIVATE /Od /Ob0 /Zi /Zc:strictStrings-)
target_link_options(targetapp PRIVATE /DEBUG /OPT:NOREF)

# Put targetapp.exe and its PDB next to pykd.pyd: the Python tests (pytest and
# tests/legacy) look for the debuggee there.
#
# CXX_STANDARD 14 is deliberate: the upstream vcxproj was built with the VS
# default (C++14). Under /std:c++20 MSVC stops emitting some anonymous-struct
# globals (e.g. g_unNamedStruct) into the PDB, and the legacy tests lose them.
# Same toolset and flags, C++14 vs C++20: the symbol appears only with C++14.
set_target_properties(targetapp PROPERTIES
    CXX_STANDARD 14
    CXX_STANDARD_REQUIRED ON
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>"
    PDB_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>"
    COMPILE_PDB_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>")

target_link_options(targetapp PRIVATE /DEBUG /OPT:NOREF)
