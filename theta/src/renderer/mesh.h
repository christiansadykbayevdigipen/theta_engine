#pragma once

/*
This file was refactored with the assistance of generative AI.
*/

#include "core.h"
#include "utils/list.h"

struct theta_shader_program;

typedef enum {
    THETA_MESH_FACE_TYPE_TRIANGLES,
}theta_mesh_face_type;

/*
@brief An opaque handle to a mesh. The mesh in theta is the rendered object without any material applied. It's the shape of the rendered object. Create one with one of the theta_mesh_init functions and free it with theta_mesh_destroy.
*/
typedef struct theta_mesh theta_mesh;

/*
@brief Initializes a mesh with vertices
@param vertices The vertices to give the mesh. The positions. Assumes groups of triangles.
@param number_of_vertices The number of vertices in the list. Does not mean the number of vertex positions, rather, the number of floats in the list.
@param dimension The size of each vertex position. Is it two dimensional or three dimensional?
@param indices The list of indices that refer to the vertices
@param number_of_indices The number of indices in the array
@return A handle to the new mesh, or NULL if the rendering API is not supported.
*/
THETA_API theta_mesh* theta_mesh_init(f32* vertices, u32 number_of_vertices, u32 dimension, u32* indices, u32 number_of_indices, f32* normals, u32 number_of_normals, f32* uvs, u32 number_of_uvs, theta_mesh_face_type face_type);

// Creates a basic quad mesh with basic vertices, and UV coordinates
THETA_API theta_mesh* theta_mesh_init_quad();

// Creates a basic cube mesh with basic vertices, UV coordinates, and normal coordinates
THETA_API theta_mesh* theta_mesh_init_cube();

// Loads a wavefront object file into a theta mesh. Returns NULL if the file could not be read.
THETA_API theta_mesh* theta_mesh_init_from_file(const char* filename);

/*
@brief Draws the mesh with the shader program given.
@param mesh The mesh to draw.
@param program The shader program to draw the mesh with.
*/
THETA_API void theta_mesh_render(theta_mesh* mesh, struct theta_shader_program* program);

/*
@brief Frees a mesh and sets the caller's handle to NULL.
@param mesh A pointer to the mesh handle to destroy. Does nothing if it is NULL or points to NULL.
*/
THETA_API void theta_mesh_destroy(theta_mesh** mesh);