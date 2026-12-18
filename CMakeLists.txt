#
# This file was refactored with the assistance of generative AI.
#

cmake_minimum_required(VERSION 3.21)

project(theta_engine_workspace)

# Default to a Debug build, but still allow Release (or any other type) to be chosen.
# Multi-config generators like Visual Studio pick the type in the IDE, so leave them alone.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# Every program and shared library goes into one bin folder, so the theta and GLFW shared
# libraries always sit next to the programs and never need copying.
# The empty generator expression $<0:> stops multi-config generators (Visual Studio)
# from adding a Debug/ or Release/ subfolder.
set(THETA_BIN_DIR ${CMAKE_BINARY_DIR}/bin$<0:>)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${THETA_BIN_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${THETA_BIN_DIR})
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${THETA_BIN_DIR})

# GLFW is built as part of this project. It is a shared library so that theta and
# lambda's ImGui backend share one copy of GLFW's state.
set(GLFW_LIBRARY_TYPE SHARED CACHE STRING "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
add_subdirectory(glfw)

# Mirrors res/ into bin/res on every build: new and changed files are copied, and files
# deleted from res/ are deleted from bin/res. A custom target with no outputs is never
# up to date, so this runs every time you build, even when no code changed.
add_custom_target(sync_res ALL
    COMMAND ${CMAKE_COMMAND}
        -DSOURCE_DIR=${CMAKE_SOURCE_DIR}/res
        -DDEST_DIR=${THETA_BIN_DIR}/res
        -P ${CMAKE_SOURCE_DIR}/cmake/sync_res.cmake
    COMMENT "Syncing res/ into bin/res"
)

add_subdirectory(theta)
add_subdirectory(sandbox)
add_subdirectory(lambda)
