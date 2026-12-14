# Shared bootstrap of the per-preset pytest virtual environment.
#
# Included by run_pytest.cmake (test run) and by the configure-time
# pytest_discover_tests() (test discovery).
#
# Inputs:
#   PYKD_PY_LAUNCHER     - path to py.exe
#   PYKD_PYTHON_VERSION  - "3.14" / "3.15"
#   PYKD_VENV_DIR        - venv location (inside the build tree)
#   PYKD_REQUIREMENTS    - requirements file with the pytest pin
#
# Outputs:
#   _venv_python         - path to the venv interpreter

get_filename_component(_venv_parent "${PYKD_VENV_DIR}" DIRECTORY)

# pip/venv temporary files must stay inside the build tree, never in the
# repository root (pip creates pip-install-*, pip-ephem-wheel-cache-* etc. in
# the temp directory; if TEMP is unset it falls back to the current directory).
set(_tmp_dir "${_venv_parent}/tmp")
file(MAKE_DIRECTORY "${_tmp_dir}")
set(ENV{TMP} "${_tmp_dir}")
set(ENV{TEMP} "${_tmp_dir}")

set(_venv_python "${PYKD_VENV_DIR}/Scripts/python.exe")

if(NOT EXISTS "${_venv_python}")
    message(STATUS "Creating test venv for CPython ${PYKD_PYTHON_VERSION}: ${PYKD_VENV_DIR}")
    execute_process(
        COMMAND "${PYKD_PY_LAUNCHER}" "-${PYKD_PYTHON_VERSION}" -m venv "${PYKD_VENV_DIR}"
        RESULT_VARIABLE _venv_rc)
    if(NOT _venv_rc EQUAL 0)
        message(FATAL_ERROR "Failed to create test venv (exit code ${_venv_rc})")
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
        RESULT_VARIABLE _pip_rc)
    if(NOT _pip_rc EQUAL 0)
        message(FATAL_ERROR "Failed to install test requirements (exit code ${_pip_rc})")
    endif()
endif()
