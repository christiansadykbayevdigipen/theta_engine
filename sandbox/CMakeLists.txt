#
# This file was refactored with the assistance of generative AI.
#

cmake_minimum_required(VERSION 3.21)

project(sandbox)

add_executable(sandbox src/main.c)

target_link_libraries(sandbox PRIVATE theta)

# Make sure res/ is mirrored into bin/res before sandbox runs.
add_dependencies(sandbox sync_res)
