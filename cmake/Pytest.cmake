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
    set(_locations_file "${CMAKE_CURRENT_BINARY_DIR}/pytest_locations.txt")
    set(_discovered FALSE)
    file(REMOVE "${_locations_file}")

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
            COMMAND "${CMAKE_COMMAND}" -E env
                    "PYKD_TEST_LOCATIONS=${_locations_file}"
                    "${_venv_python}" -m pytest --collect-only -q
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

    # Source locations from pytest (nodeid -> file:line) for the CTest
    # DEF_SOURCE_LINE property, which VS Code CMake Tools uses for "Go to test".
    set(_location_records "")
    if(EXISTS "${_locations_file}")
        file(STRINGS "${_locations_file}" _location_lines)
        foreach(_line IN LISTS _location_lines)
            string(REPLACE "\t" ";" _parts "${_line}")
            list(LENGTH _parts _part_count)
            if(_part_count GREATER_EQUAL 3)
                list(GET _parts 0 _node)
                list(GET _parts 1 _file)
                list(GET _parts 2 _line_no)
                list(APPEND _location_records "${_node}|${_file}|${_line_no}")
            endif()
        endforeach()
    endif()

    foreach(_test IN LISTS _tests)
        add_test(NAME "${_test}"
                 COMMAND "${_venv_python}" -m pytest -q -o addopts=
                         --no-header --tb=short --color=no -p no:cacheprovider
                         "${_test}")

        set(_source_line "")
        foreach(_record IN LISTS _location_records)
            string(REPLACE "|" ";" _parts "${_record}")
            list(GET _parts 0 _node)
            if(_node STREQUAL "${_test}")
                list(GET _parts 1 _file)
                list(GET _parts 2 _line_no)
                set(_source_line "${_file}:${_line_no}")
                break()
            endif()
        endforeach()

        if(_source_line)
            set_tests_properties("${_test}" PROPERTIES
                WORKING_DIRECTORY "${ARG_SOURCE_DIR}"
                ENVIRONMENT "PYKD_MODULE_DIR=$<TARGET_FILE_DIR:${ARG_TARGET}>;PYKD_BUILD_CONFIG=$<CONFIG>"
                LABELS "pytest"
                TIMEOUT 300
                DEF_SOURCE_LINE "${_source_line}")
        else()
            set_tests_properties("${_test}" PROPERTIES
                WORKING_DIRECTORY "${ARG_SOURCE_DIR}"
                ENVIRONMENT "PYKD_MODULE_DIR=$<TARGET_FILE_DIR:${ARG_TARGET}>;PYKD_BUILD_CONFIG=$<CONFIG>"
                LABELS "pytest"
                TIMEOUT 300)
        endif()
    endforeach()

    list(LENGTH _tests _test_count)
    message(STATUS "pytest_discover_tests: registered ${_test_count} CTest tests")
endfunction()
