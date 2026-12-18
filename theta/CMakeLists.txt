#
# This file was refactored with the assistance of generative AI.
#

cmake_minimum_required(VERSION 3.21)
project(theta)

set(CMAKE_C_STANDARD 11)

FILE(GLOB_RECURSE ThetaSources ${CMAKE_CURRENT_SOURCE_DIR}/src/*.c)

add_library(theta SHARED ${ThetaSources} vendor/glad.c)

# PUBLIC include folders are passed on to anything that links theta (sandbox, lambda).
target_include_directories(theta PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/stb
    ${CMAKE_SOURCE_DIR}/cglm/include
)

# glfw is PUBLIC because lambda's ImGui backend calls GLFW directly.
target_link_libraries(theta PUBLIC glfw)

# The math library is separate from the C library on Linux.
if(UNIX)
    target_link_libraries(theta PUBLIC m)
endif()
