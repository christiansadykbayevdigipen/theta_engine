#pragma once

/*
This file was refactored with the assistance of generative AI.
*/

#include "core.h"
#include <cglm/cglm.h>
#include "transform.h"

/*
@brief An opaque handle to a camera. Create one with theta_camera_init and free it with theta_camera_destroy.
*/
typedef struct theta_camera theta_camera;

// Initializes a camera with a specified projection matrix. Returns a handle to the new camera.
THETA_API theta_camera* theta_camera_init(mat4 projection);

/*
@brief Gets the camera's transform, which you can change directly to move the camera.
@param camera The camera.
@return A pointer to the camera's transform. Valid until the camera is destroyed.
*/
THETA_API theta_transform* theta_camera_get_transform(theta_camera* camera);

THETA_API void theta_camera_get_view(theta_camera* camera, mat4 view);

THETA_API void theta_camera_get_forward_vector(theta_camera* camera, vec3 forward);

/*
@brief Frees a camera and sets the caller's handle to NULL.
@param camera A pointer to the camera handle to destroy. Does nothing if it is NULL or points to NULL.
*/
THETA_API void theta_camera_destroy(theta_camera** camera);
