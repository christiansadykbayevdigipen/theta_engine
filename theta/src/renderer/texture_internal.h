#pragma once

/*
This file was built with the assistance of generative AI.
*/

// Private to the engine. Only engine .c files may include this header.

#include "texture.h"

/*
@brief The hidden layout of a theta texture.
@param uninterpreted_data The API specific texture data (for example theta_texture_opengl_specifics).
*/
struct theta_texture {
    void* uninterpreted_data;
};
