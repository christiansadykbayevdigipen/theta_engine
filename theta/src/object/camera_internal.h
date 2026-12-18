#pragma once

/*
This file was built with the assistance of generative AI.
*/

// Private to the engine. Only engine .c files may include this header.

#include "camera.h"

/*
@brief The hidden layout of a theta camera.
@param transform The position, rotation and scale of the camera.
@param projection_matrix The camera's projection matrix.
*/
struct theta_camera {
    theta_transform transform;
    mat4 projection_matrix;
};
