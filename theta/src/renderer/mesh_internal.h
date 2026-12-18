#pragma once

/*
This file was built with the assistance of generative AI.
*/

// Private to the engine. Only engine .c files may include this header.

#include "mesh.h"

/*
@brief The hidden layout of a theta mesh.
@param vertex_position_count The number of vertex positions in the mesh.
@param face_type The kind of faces the mesh is made of.
@param uninterpreted_data The API specific mesh data (for example theta_mesh_opengl_specifics).
@param render The API specific function that draws the mesh.
@param destroy The API specific function that frees the mesh's API data (not the handle itself).
*/
struct theta_mesh {
    u32 vertex_position_count;
    theta_mesh_face_type face_type;
    void* uninterpreted_data;

    void (*render)(struct theta_mesh*, struct theta_shader_program*);
    void (*destroy)(struct theta_mesh*);
};
