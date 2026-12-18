#pragma once

/*
This file was refactored with the assistance of generative AI.
*/

#include "core.h"

#include "renderer/texture_internal.h"

typedef struct {
    u32 texture_id;
}theta_texture_opengl_specifics;

THETA_API theta_texture* theta_texture_init_opengl(const char* filepath);
THETA_API theta_texture* theta_texture_initw_opengl(const char* filepath, theta_texture_wrap_type wrap_type);

/*
@brief Frees the OpenGL texture and the specifics data. Does not free the texture handle itself; theta_texture_destroy does that.
@param texture The texture whose OpenGL data should be freed.
*/
THETA_API void theta_texture_destroy_opengl(theta_texture* texture);