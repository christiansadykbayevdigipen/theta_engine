#pragma once

/*
This file was built with the assistance of generative AI.
*/

// Private to the engine. Only engine .c files may include this header.

#include "uniform_buffer.h"

/*
@brief The hidden layout of a theta uniform buffer.
@param uninterpreted_data The API specific buffer data (for example theta_uniform_buffer_opengl_specifics).
@param data_size The size of the buffer in bytes.
@param name The name of the buffer, as used in the shader program.
@param update_data The API specific function that uploads new data into the buffer.
@param destroy The API specific function that frees the buffer's API data (not the handle itself).
*/
struct theta_uniform_buffer {
    void* uninterpreted_data;
    u64 data_size;
    char name[MAX_STRING];

    void (*update_data)(struct theta_uniform_buffer* buffer, void* data);
    void (*destroy)(struct theta_uniform_buffer* buffer);
};
