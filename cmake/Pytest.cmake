# Pytest integration with CTest.
#
# pytest_discover_tests() queries pytest for the list of tests
# (``pytest --collect-only``) and registers every test as an individual CTest
# test, so CMake Tools / Test Explorer in VS Code shows and runs them one by
# one, with the full output of each test.
#
# The per-preset venv is bootstrapped by tests/ensure_venv.cmake. If the venv
# cannot be prepared or pytest discovery fails (e.g. offline configure), the
# function falls back to a single aggregate CTest test driven by
# tests/run_pytest.cmake, so the build/configure never breaks.

include_guard(GLOBAL)

function(pytest_discover_tests)
    cmake_parse_arguments(ARG ""
        "TARGET;PY_LAUNCHER;PYTHON_VERSION;VENV_DIR;SOURCE_DIR;REQUIREMENTS" "" ${ARGN})

    foreach(_required TARGET PY_LAUNCHER PYTHON_VERSION VENV_DIR SOURCE_DIR REQUIREMENTS)
        if(NOT DEFINED ARG_${_required} OR "${ARG_${_required}}" STREQUAL "")
            message(FATAL_ERROR "pytest_discover_tests: ${_required} is required")
        endif()
    endforeach()

    set(_venv_python "${ARG_VENV_DIR}/Scripts/python.exe")
    set(_discovered FALSE)

    execute_process(
        COMMAND "${CMAKE_COMMAND}"
                "-DPYKD_PY_LAUNCHER=${ARG_PY_LAUNCHER}"
                "-DPYKD_PYTHON_VERSION=${ARG_PYTHON_VERSION}"
                "-DPYKD_VENV_DIR=${ARG_VENV_DIR}"
                "-DPYKD_REQUIREMENTS=${ARG_REQUIREMENTS}"
                -P "${ARG_SOURCE_DIR}/tests/ensure_venv.cmake"
        RESULT_VARIABLE _venv_rc
        OUTPUT_VARIABLE _venv_out
        ERROR_VARIABLE _venv_err)

    if(_venv_rc EQUAL 0)
        execute_process(
            COMMAND "${_venv_python}" -m pytest --collect-only -q
                    -o addopts= -p no:cacheprovider
                    -m "not slow" --ignore=tests/legacy tests
            WORKING_DIRECTORY "${ARG_SOURCE_DIR}"
            RESULT_VARIABLE _collect_rc
            OUTPUT_VARIABLE _collect_out
            ERROR_VARIABLE _collect_err)
    else()
        set(_collect_rc 1)
    endif()

    if(_collect_rc EQUAL 0)
        string(REPLACE "\r" "" _collect_out "${_collect_out}")
        string(REPLACE "\n" ";" _lines "${_collect_out}")
        set(_tests "")
        foreach(_line IN LISTS _lines)
            if(_line MATCHES "^tests/.+::")
                list(APPEND _tests "${_line}")
            endif()
        endforeach()
    endif()

    if(NOT _tests)
        message(WARNING
            "pytest_discover_tests: could not obtain the test list from pytest; "
            "falling back to the aggregate 'pykd4.pytest' CTest test.\n"
            "${_venv_out}${_venv_err}${_collect_err}")
        add_test(NAME pykd4.pytest
                 COMMAND "${CMAKE_COMMAND}"
                         "-DPYKD_PY_LAUNCHER=${ARG_PY_LAUNCHER}"
                         "-DPYKD_PYTHON_VERSION=${ARG_PYTHON_VERSION}"
                         "-DPYKD_VENV_DIR=${ARG_VENV_DIR}"
                         "-DPYKD_SOURCE_DIR=${ARG_SOURCE_DIR}"
                         "-DPYKD_MODULE_DIR=$<TARGET_FILE_DIR:${ARG_TARGET}>"
                         "-DPYKD_REQUIREMENTS=${ARG_REQUIREMENTS}"
                         -P "${ARG_SOURCE_DIR}/tests/run_pytest.cmake")
        set_tests_properties(pykd4.pytest PROPERTIES TIMEOUT 1800)
        return()
    endif()

    foreach(_test IN LISTS _tests)
        add_test(NAME "${_test}"
                 COMMAND "${_venv_python}" -m pytest -q "${_test}")
        set_tests_properties("${_test}" PROPERTIES
            WORKING_DIRECTORY "${ARG_SOURCE_DIR}"
            ENVIRONMENT "PYKD_MODULE_DIR=$<TARGET_FILE_DIR:${ARG_TARGET}>;PYKD_BUILD_CONFIG=$<CONFIG>"
            LABELS "pytest"
            TIMEOUT 300)
    endforeach()

    list(LENGTH _tests _test_count)
    message(STATUS "pytest_discover_tests: registered ${_test_count} CTest tests")
endfunction()
