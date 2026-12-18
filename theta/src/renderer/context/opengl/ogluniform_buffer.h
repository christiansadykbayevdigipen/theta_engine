#pragma once

/*
This file was refactored with the assistance of generative AI.
*/

#include "renderer/uniform_buffer_internal.h"

typedef struct {
    u32 id;
}theta_uniform_buffer_opengl_specifics;

THETA_API void theta_uniform_buffer_init_opengl(theta_uniform_buffer* buffer, u64 data_size, const char* associated_name);

THETA_API void theta_uniform_buffer_update_data_opengl(theta_uniform_buffer* buffer, void* data);

/*
@brief Frees the OpenGL buffer and the specifics data. Does not free the buffer handle itself; theta_uniform_buffer_destroy does that.
@param buffer The uniform buffer whose OpenGL data should be freed.
*/
THETA_API void theta_uniform_buffer_destroy_opengl(theta_uniform_buffer* buffer);