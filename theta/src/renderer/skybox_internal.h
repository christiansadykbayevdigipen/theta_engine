#pragma once

/*
This file was built with the assistance of generative AI.
*/

// Private to the engine. Only engine .c files may include this header.

#include "skybox.h"

/*
@brief The hidden layout of a theta skybox.
@param cubemap_mesh The cube the skybox is drawn on. Owned by the skybox.
@param program The skybox shader program. Owned by the skybox.
@param uninterpreted_data The API specific skybox data (for example theta_skybox_opengl_specifics).
@param render The API specific function behind theta_skybox_render.
@param bind_vp The API specific function behind theta_skybox_bind_vp.
@param destroy The API specific function that frees the skybox's API data (not the handle itself).
*/
struct theta_skybox {
    theta_mesh* cubemap_mesh;
    theta_shader_program* program;
    void* uninterpreted_data;
    void (*render)(struct theta_skybox* skybox);
    void (*bind_vp)(struct theta_skybox* skybox, mat4 view, mat4 proj);
    void (*destroy)(struct theta_skybox* skybox);
};
