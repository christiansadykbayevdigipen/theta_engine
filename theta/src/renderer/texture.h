#pragma once 

/*
This file was refactored with the assistance of generative AI.
*/

#include "core.h"

typedef enum {
    THETA_TEXTURE_WRAP_TYPE_CLAMP,
    THETA_TEXTURE_WRAP_TYPE_REPEAT,
    THETA_TEXTURE_WRAP_TYPE_MIRROR,
    THETA_TEXTURE_WRAP_TYPE_MIRROR_CLAMP_TO_EDGE
}theta_texture_wrap_type;

/*
@brief An opaque handle to a texture. Create one with theta_texture_init or theta_texture_initw and free it with theta_texture_destroy.
*/
typedef struct theta_texture theta_texture;

/*
@brief Loads a texture from a file, with the repeat wrap type.
@param filepath The location of the image file.
@return A handle to the new texture, or NULL if the rendering API is not supported.
*/
THETA_API theta_texture* theta_texture_init(const char* filepath);

/*
@brief Loads a texture from a file, with the wrap type given.
@param filepath The location of the image file.
@param wrap_type How the texture is sampled outside of the 0 to 1 range.
@return A handle to the new texture, or NULL if the rendering API is not supported.
*/
THETA_API theta_texture* theta_texture_initw(const char* filepath, theta_texture_wrap_type wrap_type);

/*
@brief Frees a texture and its GPU data, and sets the caller's handle to NULL.
@param texture A pointer to the texture handle to destroy. Does nothing if it is NULL or points to NULL.
*/
THETA_API void theta_texture_destroy(theta_texture** texture);
