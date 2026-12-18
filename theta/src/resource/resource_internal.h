#pragma once

/*
This file was built with the assistance of generative AI.
*/

// Private to the engine. Only engine .c files may include this header.

#include "resource.h"

/*
@brief The hidden layout of a theta resource.
@param data A stb_ds dynamic array holding the file's bytes.
@param length The number of bytes in data.
@param resource_type How the file was read.
*/
struct theta_resource {
    u8* data;
    u32 length;
    theta_resource_type resource_type;
};
