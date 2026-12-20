# pykd4 — Python extension module "pykd" for WinDbg.
#
# pykd4 is a plain CPython extension (.pyd): the WinDbg side is provided by
# pykd-ext, which hosts the interpreter and imports "pykd". There are no WinDbg
# extension entry points here.
#
# Python is NOT taken from vcpkg as an interpreter: the python314 / python315
# ports ship only the SDK (headers + import library) of the official python.org
# builds, so the module is built against the exact ABI of the target CPython.
# pybind11 is used header-only (PYBIND11_NOPYTHON), the SDK target provides
# Python.h and pythonNNN.lib.
#
# Configure only through presets (CMakePresets.json): they pin the vcpkg
# toolchain, triplet and CRT linkage. VCPKG_ROOT must point at the vcpkg
# checkout whose commit matches "builtin-baseline" in vcpkg.json.

cmake_minimum_required(VERSION 3.30)

project(pykd4 VERSION 4.0.2 LANGUAGES CXX RC)

if(NOT WIN32)
    message(FATAL_ERROR "pykd4 targets WinDbg on Windows only")
endif()

# Registers BUILD_TESTING and the CTest machinery. The pytest test is declared
# at the end of this file and is driven by the test presets (ctest --preset).
include(CTest)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- dependencies ---------------------------------------------------------
find_package(kdlib CONFIG REQUIRED)

# Exactly one CPython SDK per build. The SDK ports are versioned snapshots of
# the official python.org builds; both may be installed side by side.
option(Python314 "Build against CPython 3.14 SDK (vcpkg port python314)" ON)
option(Python315 "Build against CPython 3.15 SDK (vcpkg port python315)" OFF)

if(Python314 AND Python315)
    message(FATAL_ERROR "Python314 and Python315 are mutually exclusive: pick one SDK per build")
endif()

if(Python314)
    find_package(python314 CONFIG REQUIRED)
    set(PYKD_PYTHON_TARGET python314::module)
    set(PYKD_PYTHON_VERSION "${python314_VERSION}")
elseif(Python315)
    find_package(python315 CONFIG REQUIRED)
    set(PYKD_PYTHON_TARGET python315::module)
    set(PYKD_PYTHON_VERSION "${python315_VERSION}")
else()
    message(FATAL_ERROR "Select a CPython SDK: -DPython314=ON or -DPython315=ON")
endif()

# "3.14" for the tests: the Windows "py" launcher selects the matching
# interpreter with "-3.14"/"-3.15".
string(REGEX MATCH "^[0-9]+\\.[0-9]+" PYKD_PYTHON_MINOR "${PYKD_PYTHON_VERSION}")

# pybind11 is header-only here: Python discovery is disabled explicitly.
# Without this, pybind11 3.x on CMake 4 falls back to the removed
# FindPythonInterp and configuration fails.
set(PYBIND11_NOPYTHON ON CACHE BOOL "pybind11 without Python discovery" FORCE)
find_package(pybind11 CONFIG REQUIRED)

# --- sources --------------------------------------------------------------
file(GLOB_RECURSE PYKD_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

if(NOT PYKD_SOURCES)
    message(FATAL_ERROR
        "No C++ sources under src/. Binding sources arrive step by step; "
        "the current bootstrap is src/pykd.cpp.")
endif()

# --- target ---------------------------------------------------------------
# MODULE library: imported by the host interpreter, not linked to.
add_library(pykd MODULE ${PYKD_SOURCES})

if(MSVC)
    # Kept target-local on purpose: the test fixture (tests/targetapp) is
    # upstream pre-C++17 code and must be built with its own historical flags,
    # otherwise symbols/inline bodies in its PDB differ from the reference.
    # /Zc:preprocessor and /permissive- — required by kdlibcpp headers;
    # /FS — several cl.exe instances share one .pdb during a full rebuild;
    # /bigobj — pybind11 translation units with many bound classes.
    target_compile_options(pykd PRIVATE /Zc:preprocessor /permissive- /FS /utf-8 /bigobj /Zi)
    target_compile_definitions(pykd PRIVATE UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN
    PYKD_VERSION="${PROJECT_VERSION}")
    target_link_options(pykd PRIVATE /DEBUG /OPT:REF)
endif()

target_include_directories(pykd PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")

target_link_libraries(pykd PRIVATE
    pybind11::headers
    ${PYKD_PYTHON_TARGET}
    kdlib::kdlib
    dbgeng
)

# .pyd is the only suffix Python imports on Windows:
# importlib.machinery.EXTENSION_SUFFIXES == ['.cp314-win_amd64.pyd', '.pyd'],
# so a .dll is not importable. The reference pykd also built pykd.pyd
# (TargetExt .pyd) and packaged it as pykd/pykd.pyd.
set_target_properties(pykd PROPERTIES
    PREFIX ""
    OUTPUT_NAME "pykd"
    SUFFIX ".pyd"
    PDB_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>"
    COMPILE_PDB_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>"
)

# kdlib loads PDB symbol information through DIA and looks for msdia140.dll
# next to the module that links it (i.e. next to pykd.pyd), falling back to
# msdia140_alt.dll. Without the DIA DLLs module.symfile() reports "no symbols"
# and symbol lookups fail.
# Prefer the msdia140.dll shipped by the kdlibcpp vcpkg package (same pinned
# version kdlibcpp uses); fall back to the Visual Studio DIA SDK otherwise.
set(PYKD_MSDIA140 "" CACHE FILEPATH "Path to msdia140.dll copied next to pykd.pyd")
if(MSVC AND VCPKG_INSTALLED_DIR AND VCPKG_TARGET_TRIPLET)
    set(_kdlibcpp_bin_dir "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/bin")
else()
    set(_kdlibcpp_bin_dir "")
endif()
if(MSVC AND _kdlibcpp_bin_dir AND EXISTS "${_kdlibcpp_bin_dir}/msdia140.dll")
    set(PYKD_MSDIA140 "${_kdlibcpp_bin_dir}/msdia140.dll"
        CACHE FILEPATH "Path to msdia140.dll copied next to pykd.pyd" FORCE)
elseif(MSVC AND NOT PYKD_MSDIA140)
    file(GLOB _kdlib_msdia_candidates
        "C:/Program Files/Microsoft Visual Studio/*/*/DIA SDK/bin/amd64/msdia140.dll"
        "C:/Program Files (x86)/Microsoft Visual Studio/*/*/DIA SDK/bin/amd64/msdia140.dll")
    if(_kdlib_msdia_candidates)
        list(GET _kdlib_msdia_candidates 0 PYKD_MSDIA140)
        set(PYKD_MSDIA140 "${PYKD_MSDIA140}" CACHE FILEPATH "Path to msdia140.dll copied next to pykd.pyd" FORCE)
    endif()
endif()

if(PYKD_MSDIA140 AND EXISTS "${PYKD_MSDIA140}")
    add_custom_command(TARGET pykd POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "${PYKD_MSDIA140}" "$<TARGET_FILE_DIR:pykd>/msdia140.dll"
        COMMENT "Copying msdia140.dll next to pykd.pyd")
    message(STATUS "DIA: ${PYKD_MSDIA140}")
    if(_kdlibcpp_bin_dir AND EXISTS "${_kdlibcpp_bin_dir}/msdia140_alt.dll")
        add_custom_command(TARGET pykd POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                    "${_kdlibcpp_bin_dir}/msdia140_alt.dll"
                    "$<TARGET_FILE_DIR:pykd>/msdia140_alt.dll"
            COMMENT "Copying msdia140_alt.dll next to pykd.pyd")
    endif()
else()
    message(WARNING "msdia140.dll not found; module symbols will report 'no symbols'")
endif()

if(_kdlibcpp_bin_dir)
    foreach(_pykd_debugger_dll symsrv.dll srcsrv.dll)
        if(EXISTS "${_kdlibcpp_bin_dir}/${_pykd_debugger_dll}")
            add_custom_command(TARGET pykd POST_BUILD
                COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                        "${_kdlibcpp_bin_dir}/${_pykd_debugger_dll}"
                        "$<TARGET_FILE_DIR:pykd>/${_pykd_debugger_dll}"
                COMMENT "Copying ${_pykd_debugger_dll} next to pykd.pyd")
        endif()
    endforeach()
endif()

# --- pykd-ext bootstrapper --------------------------------------------------
# WinDbg loads pykd.dll (the pykd-ext bootstrapper), which then hosts Python
# and imports pykd.pyd. The source is a git submodule (external/pykd-ext) so
# the module and the bootstrapper are built together. The DLL is placed next
# to pykd.pyd in the build tree for tools/build_wheel.py.
option(PYKD_BUILD_WINDBG_EXT
       "Build the pykd-ext WinDbg bootstrapper from external/pykd-ext" ON)
if(PYKD_BUILD_WINDBG_EXT)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/pykd-ext/CMakeLists.txt")
        add_subdirectory(external/pykd-ext)
        set_target_properties(pykd_ext PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
        add_dependencies(pykd pykd_ext)
    else()
        message(WARNING
            "pykd-ext submodule is missing; pykd.dll will not be built. "
            "Run: git submodule update --init --recursive")
    endif()
endif()

# --- tests ----------------------------------------------------------------
# pytest is registered with CTest, so the test run follows the active configure
# preset (and its test preset) instead of whatever interpreter an IDE happens
# to select. The Windows "py" launcher picks the interpreter matching the SDK
# this build targets: "py -3.14" / "py -3.15". No absolute paths, no vcpkg
# Python.
if(BUILD_TESTING)
    # Debuggee fixture shared by the pytest suite and tests/legacy: built into
    # the same directory as pykd.pyd, together with its PDB.
    add_subdirectory(tests/targetapp)

    find_program(PYKD_PY_LAUNCHER NAMES py)

    if(NOT PYKD_PY_LAUNCHER)
        message(WARNING "py launcher not found; pytest is not registered with CTest")
    elseif(NOT PYKD_PYTHON_MINOR)
        message(WARNING "Unknown CPython version; pytest is not registered with CTest")
    else()
        # The list of tests is requested from pytest (--collect-only) and every
        # test is registered as an individual CTest test, so CMake Tools /
        # Test Explorer in VS Code shows and runs them one by one. The venv is
        # bootstrapped by the Windows "py" launcher matching the SDK this build
        # targets: "py -3.14" / "py -3.15".
        include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/Pytest.cmake")
        pytest_discover_tests(
            TARGET pykd
            PY_LAUNCHER "${PYKD_PY_LAUNCHER}"
            PYTHON_VERSION "${PYKD_PYTHON_MINOR}"
            VENV_DIR "${CMAKE_CURRENT_BINARY_DIR}/test-venv"
            SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}"
            REQUIREMENTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/requirements.txt")
    endif()
endif()
