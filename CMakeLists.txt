cmake_minimum_required(VERSION 3.24)
project(sfml_exercise LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_APP "Build the SFML application" ON)
include(CTest)
include(FetchContent)

set(SFML_SOURCE AUTO CACHE STRING "SFML source: AUTO, SYSTEM, or FETCH")
set_property(CACHE SFML_SOURCE PROPERTY STRINGS AUTO SYSTEM FETCH)
set(GTEST_SOURCE AUTO CACHE STRING "Google Test source: AUTO, SYSTEM, or FETCH")
set_property(CACHE GTEST_SOURCE PROPERTY STRINGS AUTO SYSTEM FETCH)

if(BUILD_APP)
    if(NOT SFML_SOURCE MATCHES "^(AUTO|SYSTEM|FETCH)$")
        message(FATAL_ERROR "SFML_SOURCE must be AUTO, SYSTEM, or FETCH")
    endif()
    if(NOT SFML_SOURCE STREQUAL "FETCH")
        # Extra places to look for an installed SFML 3.
        # Searched before CMake's defaults: the folders named by the SFML_SDK
        # and SFML environment variables.
        # Searched after them: SFML-3.* folders at the root of drives C:, D:
        # and E: (newest version first), then the default Linux prefixes.
        set(_sfml_hints)
        foreach(_var SFML_SDK SFML)
            if(DEFINED ENV{${_var}})
                file(TO_CMAKE_PATH "$ENV{${_var}}" _path)
                list(APPEND _sfml_hints "${_path}")
            endif()
        endforeach()
        file(GLOB _sfml_paths LIST_DIRECTORIES true
            "C:/SFML-3.*" "D:/SFML-3.*" "E:/SFML-3.*")
        if(_sfml_paths)
            list(SORT _sfml_paths COMPARE NATURAL ORDER DESCENDING)
        endif()
        list(APPEND _sfml_paths /usr/local /usr)

        # Link SFML statically so the app runs without SFML DLLs beside it.
        # Configure with -DSFML_STATIC_LIBRARIES=OFF to use a shared SFML.
        if(NOT DEFINED SFML_STATIC_LIBRARIES)
            set(SFML_STATIC_LIBRARIES ON)
        endif()
        find_package(SFML 3 COMPONENTS Graphics QUIET
            HINTS ${_sfml_hints} PATHS ${_sfml_paths})
    endif()
    if(NOT SFML_FOUND OR SFML_SOURCE STREQUAL "FETCH")
        if(SFML_SOURCE STREQUAL "SYSTEM")
            message(FATAL_ERROR "SFML 3 not found. Set SFML_DIR or CMAKE_PREFIX_PATH.")
        endif()
        set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
        set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
        set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
        set(SFML_BUILD_DOC OFF CACHE BOOL "" FORCE)
        set(BUILD_SHARED_LIBS OFF)  # static SFML, as for an installed one
        FetchContent_Declare(SFML
            GIT_REPOSITORY https://github.com/SFML/SFML.git
            GIT_TAG 3.0.2
            GIT_SHALLOW TRUE)
        FetchContent_MakeAvailable(SFML)
    endif()

    add_executable(sfml_exercise src/main.cpp)
    target_link_libraries(sfml_exercise PRIVATE SFML::Graphics)
    target_compile_definitions(sfml_exercise PRIVATE
        "ASSET_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}/assets\"")
    # Put the executable at <build>/bin for every generator (the generator
    # expression stops multi-config generators adding a Debug/ subfolder), so
    # IDE launch configurations can use one fixed path.
    set_target_properties(sfml_exercise PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}/bin>")

    # `cmake --build <dir> --target run` builds and starts the app from any IDE
    # or terminal.
    add_custom_target(run
        COMMAND sfml_exercise
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        USES_TERMINAL
        VERBATIM)
    add_dependencies(run sfml_exercise)

    # Generated Visual Studio solutions start the app on F5.
    set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT sfml_exercise)
endif()

if(BUILD_TESTING)
    if(NOT GTEST_SOURCE MATCHES "^(AUTO|SYSTEM|FETCH)$")
        message(FATAL_ERROR "GTEST_SOURCE must be AUTO, SYSTEM, or FETCH")
    endif()
    if(NOT GTEST_SOURCE STREQUAL "FETCH")
        find_package(GTest CONFIG QUIET)
    endif()
    if(NOT GTest_FOUND OR GTEST_SOURCE STREQUAL "FETCH")
        if(GTEST_SOURCE STREQUAL "SYSTEM")
            message(FATAL_ERROR "Google Test not found. Set GTest_DIR or CMAKE_PREFIX_PATH.")
        endif()
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
        FetchContent_Declare(googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.15.2
            GIT_SHALLOW TRUE)
        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(exercise_tests tests/movement_test.cpp)
    target_include_directories(exercise_tests PRIVATE src)
    target_link_libraries(exercise_tests PRIVATE GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(exercise_tests)
endif()
