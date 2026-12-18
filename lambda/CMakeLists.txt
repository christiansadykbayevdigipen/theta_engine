#
# This file was refactored with the assistance of generative AI.
#

cmake_minimum_required(VERSION 3.21)
project(lambda)

set(CMAKE_CXX_STANDARD 17)

set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/imgui)

add_executable(lambda
    src/main.cpp
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(lambda PRIVATE ${IMGUI_DIR})

target_link_libraries(lambda PRIVATE theta)

# Make sure res/ is mirrored into bin/res before lambda runs.
add_dependencies(lambda sync_res)
