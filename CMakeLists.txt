# pykd4 — WinDbg extension that hosts the builtin Python module "pykd".
#
# Windows-only: the image is loaded by dbgeng (classic WinDbg / WinDbg Preview)
# and by pykd-ext. Dependencies come exclusively from vcpkg:
#   * kdlibcpp  — DbgEng/DIA/libclang wrapper (port "kdlibcpp")
#   * pybind11  — C++/Python bindings (port "pybind11")
#
# Configure only through presets (CMakePresets.json): they pin the vcpkg
# toolchain, triplet and CRT linkage. VCPKG_ROOT must point at the local
# vcpkg checkout (env var, already set on the dev machine).

cmake_minimum_required(VERSION 3.30)

project(pykd4 VERSION 4.0.0 LANGUAGES CXX)

if(NOT WIN32)
    message(FATAL_ERROR "pykd4 targets WinDbg on Windows only")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    # /Zc:preprocessor and /permissive- — required by kdlibcpp headers;
    # /FS — several cl.exe instances share one .pdb during a full rebuild;
    # /bigobj — pybind11 translation units with many bound classes.
    add_compile_options(/Zc:preprocessor /permissive- /FS /utf-8 /bigobj)
    add_compile_definitions(UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
endif()

# --- dependencies ---------------------------------------------------------
find_package(kdlib CONFIG REQUIRED)
find_package(pybind11 CONFIG REQUIRED)

# --- sources --------------------------------------------------------------
# Binding sources are added step by step (M0: src/pykd.cpp, then the ported
# modules from the reference pykd). Until the first source exists the project
# is intentionally not configurable; see docs/PLAN.md (M0).
file(GLOB_RECURSE PYKD_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

if(NOT PYKD_SOURCES)
    message(FATAL_ERROR
        "No C++ sources under src/. The build skeleton is in place; "
        "binding sources arrive on the next step (src/pykd.cpp).")
endif()

# --- target ---------------------------------------------------------------
# MODULE library: loaded with LoadLibrary by dbgeng/pykd-ext, not linked to.
pybind11_add_module(pykd MODULE ${PYKD_SOURCES})

target_include_directories(pykd PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")

target_link_libraries(pykd PRIVATE
    kdlib::kdlib
    dbgeng
)

# .pyd is the only suffix Python imports on Windows:
# importlib.machinery.EXTENSION_SUFFIXES == ['.cp314-win_amd64.pyd', '.pyd'],
# so a .dll is not importable. The reference pykd also built pykd.pyd
# (TargetExt .pyd) and packaged it as pykd/pykd.pyd.
# The same image is usable as a WinDbg extension (DebugExtension* exports are
# planned in src/exports.def; pykd-ext loads it with LoadLibrary). A pykd.dll
# copy for `.load pykd` belongs to the packaging step, not to the build.
set_target_properties(pykd PROPERTIES
    PREFIX ""
    OUTPUT_NAME "pykd"
    SUFFIX ".pyd"
)
