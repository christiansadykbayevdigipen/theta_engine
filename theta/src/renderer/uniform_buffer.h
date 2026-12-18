#pragma once

/*
This file was refactored with the assistance of generative AI.
*/

#include "core.h"

/*
@brief An opaque handle to a uniform buffer, which allows you to pass a structure into a shader. Create one with theta_uniform_buffer_init and free it with theta_uniform_buffer_destroy.
*/
typedef struct theta_uniform_buffer theta_uniform_buffer;

/*
@brief Creates a uniform buffer with the data size specified in bytes. This is useful if you want to pass in a structure directly into your shader program.
@param data_size The size of the buffer in bytes.
@param associated_name The name of the buffer. Must be the same as the one supplied in the shader program.
@return A handle to the new uniform buffer, or NULL if the rendering API is not supported.
*/
THETA_API theta_uniform_buffer* theta_uniform_buffer_init(u64 data_size, const char* associated_name);

/*
@brief Replaces the whole contents of the uniform buffer.
@param buffer The uniform buffer to update.
@param data A pointer to data_size bytes to upload.
*/
THETA_API void theta_uniform_buffer_update_data(theta_uniform_buffer* buffer, void* data);

/*
@brief Frees a uniform buffer and its GPU data, and sets the caller's handle to NULL.
@param buffer A pointer to the uniform buffer handle to destroy. Does nothing if it is NULL or points to NULL.
*/
THETA_API void theta_uniform_buffer_destroy(theta_uniform_buffer** buffer);
