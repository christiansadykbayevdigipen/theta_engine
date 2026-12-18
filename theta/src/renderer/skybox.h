#pragma once

/*
This file was refactored with the assistance of generative AI.
*/

#include "core.h"
#include "mesh.h"
#include "shader.h"
#include "material.h"

/*
@brief An opaque handle to a skybox. Create one with theta_skybox_init and free it with theta_skybox_destroy.
*/
typedef struct theta_skybox theta_skybox;

// Initializes a skybox.
// The texture locations should include an array of 6 texture locations: the right component, left, top, bottom, front, and back components. All in that order.
// 0->Right
// 1->Left
// 2->Top
// 3->Bottom
// 4->Front
// 5->Back
// Returns a handle to the new skybox, or NULL if the rendering API is not supported.
THETA_API theta_skybox* theta_skybox_init(char texture_locations[6][MAX_STRING]);

/*
@brief Draws the skybox.
@param skybox The skybox to draw.
*/
THETA_API void theta_skybox_render(theta_skybox* skybox);

/*
@brief Gives the skybox the camera's view and projection matrices. The translation is removed from the view, so the skybox stays centered on the camera.
@param skybox The skybox.
@param view The camera's view matrix.
@param projection The camera's projection matrix.
*/
THETA_API void theta_skybox_bind_vp(theta_skybox* skybox, mat4 view, mat4 projection);

/*
@brief Frees a skybox along with its mesh and shader program, and sets the caller's handle to NULL.
@param skybox A pointer to the skybox handle to destroy. Does nothing if it is NULL or points to NULL.
*/
THETA_API void theta_skybox_destroy(theta_skybox** skybox);
