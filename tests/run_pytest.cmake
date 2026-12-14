# Bootstraps an isolated pytest environment and runs the pykd4 test suite.
#
# CTest invokes this script for every test preset (see CMakeLists.txt):
#
#   cmake -DPYKD_PY_LAUNCHER=... -DPYKD_PYTHON_VERSION=3.14 ... -P run_pytest.cmake
#
# Why a venv: the Windows "py" launcher selects the interpreter matching the
# SDK the extension was built against (py -3.14 / py -3.15), but that
# interpreter may not have pytest installed. The venv is created on demand from
# that exact interpreter and reused on later runs; pytest is installed from
# tests/requirements.txt only once.
#
# Required parameters:
#   PYKD_PY_LAUNCHER     - path to py.exe
#   PYKD_PYTHON_VERSION  - "3.14" / "3.15"
#   PYKD_VENV_DIR        - venv location (inside the build tree)
#   PYKD_SOURCE_DIR      - repository root (pytest.ini, tests/)
#   PYKD_MODULE_DIR      - directory that contains pykd.pyd
#   PYKD_REQUIREMENTS    - requirements file with the pytest pin

cmake_minimum_required(VERSION 3.30)

foreach(_required
        PYKD_PY_LAUNCHER
        PYKD_PYTHON_VERSION
        PYKD_VENV_DIR
        PYKD_SOURCE_DIR
        PYKD_MODULE_DIR
        PYKD_REQUIREMENTS)
    if(NOT DEFINED ${_required})
        message(FATAL_ERROR "run_pytest.cmake: ${_required} is required")
    endif()
endforeach()

# pip/venv temporary files must stay inside the build tree, never in the
# repository root (pip creates pip-install-*, pip-ephem-wheel-cache-* etc. in
# the temp directory; if TEMP is unset it falls back to the current directory).
get_filename_component(_build_dir "${PYKD_VENV_DIR}" DIRECTORY)
set(_tmp_dir "${_build_dir}/tmp")
file(MAKE_DIRECTORY "${_tmp_dir}")
set(ENV{TMP} "${_tmp_dir}")
set(ENV{TEMP} "${_tmp_dir}")

set(_venv_python "${PYKD_VENV_DIR}/Scripts/python.exe")

if(NOT EXISTS "${_venv_python}")
    message(STATUS "Creating test venv for CPython ${PYKD_PYTHON_VERSION}: ${PYKD_VENV_DIR}")
    execute_process(
        COMMAND "${PYKD_PY_LAUNCHER}" "-${PYKD_PYTHON_VERSION}" -m venv "${PYKD_VENV_DIR}"
        RESULT_VARIABLE _rc)
    if(NOT _rc EQUAL 0)
        message(FATAL_ERROR "Failed to create test venv (exit code ${_rc})")
    endif()
endif()

execute_process(
    COMMAND "${_venv_python}" -c "import pytest"
    RESULT_VARIABLE _has_pytest
    OUTPUT_QUIET
    ERROR_QUIET)

if(NOT _has_pytest EQUAL 0)
    message(STATUS "Installing test requirements: ${PYKD_REQUIREMENTS}")
    execute_process(
        COMMAND "${_venv_python}" -m pip install --disable-pip-version-check --quiet
                -r "${PYKD_REQUIREMENTS}"
        RESULT_VARIABLE _rc)
    if(NOT _rc EQUAL 0)
        message(FATAL_ERROR "Failed to install test requirements (exit code ${_rc})")
    endif()
endif()

execute_process(
    COMMAND "${CMAKE_COMMAND}" -E env "PYKD_MODULE_DIR=${PYKD_MODULE_DIR}"
            "${_venv_python}" -m pytest
    WORKING_DIRECTORY "${PYKD_SOURCE_DIR}"
    RESULT_VARIABLE _rc)

if(NOT _rc EQUAL 0)
    message(FATAL_ERROR "pytest failed (exit code ${_rc})")
endif()
