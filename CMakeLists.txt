cmake_minimum_required(VERSION 3.25)

project(Bloom
    VERSION 0.1.0
    DESCRIPTION "Game engine"
    LANGUAGES C CXX)

# -----------------------------------------------------------------------------
# Guard rails
# -----------------------------------------------------------------------------
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR "In-source builds are not supported.")
endif()

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type" FORCE)
endif()

# -----------------------------------------------------------------------------
# Options
# -----------------------------------------------------------------------------
option(BUILD_TESTS      "Build tests/"                                      ON)

# -----------------------------------------------------------------------------
# Global settings
# -----------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

if(WIN32)
    add_compile_definitions(NOMINMAX)
    add_compile_definitions(WIN32_LEAN_AND_MEAN)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
endif()

# -----------------------------------------------------------------------------
# Subdirectories (order = dependency order)
# -----------------------------------------------------------------------------
add_subdirectory(externals)
add_subdirectory(engine)
add_subdirectory(samples)

if (BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# -----------------------------------------------------------------------------
# Summary
# -----------------------------------------------------------------------------
message(STATUS "Project: ${PROJECT_NAME}")
message(STATUS "  Version:          ${PROJECT_VERSION}")
message(STATUS "  C++ Standard:     ${CMAKE_CXX_STANDARD}")
message(STATUS "  Build Type:       ${CMAKE_BUILD_TYPE}${CMAKE_CONFIGURATION_TYPES}")
message(STATUS "  Build Tests:      ${BUILD_TESTS}")
message(STATUS "  Source Dir:       ${CMAKE_SOURCE_DIR}")
message(STATUS "  Binary Dir:       ${CMAKE_BINARY_DIR}")
message(STATUS "  CMake Generator:  ${CMAKE_GENERATOR}")
message(STATUS "  CMake Build Tool: ${CMAKE_MAKE_PROGRAM}")
message(STATUS "  CMake Command:    ${CMAKE_COMMAND}")
message(STATUS "  CMake System Name: ${CMAKE_SYSTEM_NAME}")
message(STATUS "  CMake System Version: ${CMAKE_SYSTEM_VERSION}")
message(STATUS "  CMake Compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "  CMake Compiler Version: ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "  CMake CXX Flags: ${CMAKE_CXX_FLAGS}")
message(STATUS "  CMake CXX Flags Release: ${CMAKE_CXX_FLAGS_RELEASE}")
message(STATUS "  CMake CXX Flags Debug: ${CMAKE_CXX_FLAGS_DEBUG}")
message(STATUS "  CMake CXX Flags RelWithDebInfo: ${CMAKE_CXX_FLAGS_RELWITHDEBINFO}")
message(STATUS "  CMake CXX Flags MinSizeRel: ${CMAKE_CXX_FLAGS_MINSIZEREL}")