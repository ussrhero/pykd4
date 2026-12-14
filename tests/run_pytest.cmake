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

# Shared venv bootstrap (creates the venv via py -3.14/3.15, installs pytest
# from tests/requirements.txt, keeps pip temp files inside the build tree).
include("${CMAKE_CURRENT_LIST_DIR}/ensure_venv.cmake")

execute_process(
    COMMAND "${CMAKE_COMMAND}" -E env "PYKD_MODULE_DIR=${PYKD_MODULE_DIR}"
            "${_venv_python}" -m pytest
    WORKING_DIRECTORY "${PYKD_SOURCE_DIR}"
    RESULT_VARIABLE _rc)

if(NOT _rc EQUAL 0)
    message(FATAL_ERROR "pytest failed (exit code ${_rc})")
endif()
