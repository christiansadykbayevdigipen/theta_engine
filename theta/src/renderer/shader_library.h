#pragma once

/*
This file was refactored with the assistance of generative AI.
*/

#include "core.h"
#include "shader.h"

// Initializes the shader library
THETA_API void theta_shader_library_init();

// Adds a shader to the shader library with a special identifier that is associated with that shader
// In essense, you can get the shader just by name. The library does not take ownership of the shader.
THETA_API void theta_shader_library_add(theta_shader_program* program, const char* identifier);

// Gets a copy of a shader by the name associated with it. Must already have been added to the shader library
// If not, this will return NULL. The copy shares the original's API data, and must be freed with theta_shader_program_destroy.
THETA_API theta_shader_program* theta_shader_library_copy(const char* identifier);

// Frees all memory associated with the shader library.
THETA_API void theta_shader_library_destroy();