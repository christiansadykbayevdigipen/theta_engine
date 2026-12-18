#pragma once

/*
This file was refactored with the assistance of generative AI.
*/

#include "core.h"

#include "material.h"
#include "mesh.h"
#include "texture.h"

/*
@brief An opaque handle to a renderable, the full renderer attached to an object. Create one with theta_renderable_init and free it with theta_renderable_destroy.
*/
typedef struct theta_renderable theta_renderable;

// /*
// @brief Initializes a quad renderable.
// */
// THETA_API theta_renderable* theta_renderable_init_quad(const char* texture_filepath);

// // Initializes a quad with a color supplied
// THETA_API theta_renderable* theta_renderable_init_quad_colored(theta_vector3f color);

// THETA_API theta_renderable* theta_renderable_init_cube(const char* texture_filepath, theta_texture_wrap_type wrap_type);

// THETA_API theta_renderable* theta_renderable_init_cube_colored(theta_vector3f color);

// // Currently unimplemented.
// THETA_API theta_renderable* theta_renderable_init(const char* mesh_location, const char* texture_filepath, theta_texture_wrap_type wrap_type);

/*
@brief Creates a renderable and binds the material to the shader program.
@param mesh The shape to draw.
@param material The material to draw the mesh with.
@param shader_program The shader program to draw the mesh with.
@return A handle to the new renderable. It takes ownership of the mesh, material and shader program, and destroys them in theta_renderable_destroy.
*/
THETA_API theta_renderable* theta_renderable_init(theta_mesh* mesh, theta_material* material, theta_shader_program* shader_program);

/*
@brief Frees a renderable along with its mesh, material and shader program, and sets the caller's handle to NULL.
@param renderable A pointer to the renderable handle to destroy. Does nothing if it is NULL or points to NULL.
*/
THETA_API void theta_renderable_destroy(theta_renderable** renderable);