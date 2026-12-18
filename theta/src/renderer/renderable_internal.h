#pragma once

/*
This file was built with the assistance of generative AI.
*/

// Private to the engine. Only engine .c files may include this header.

#include "renderable.h"

/*
@brief The hidden layout of a theta renderable.
@param mesh The shape to draw. Owned by the renderable.
@param program The shader program to draw with. Owned by the renderable.
@param material The material bound to the shader program. Owned by the renderable.
*/
struct theta_renderable {
    theta_mesh* mesh;
    theta_shader_program* program;
    theta_material* material;
};
