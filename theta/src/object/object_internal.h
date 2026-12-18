#pragma once

/*
This file was built with the assistance of generative AI.
*/

// Private to the engine. Only engine .c files may include this header.

#include "object.h"

/*
@brief The hidden layout of a theta game object.
@param transform The position, rotation and scale of the game object.
@param components The game object's components. At most one of each type.
@param components_length The number of components in the components array.
@param identifier The name of the game object. Unique within a scene.
*/
struct theta_game_object {
    theta_transform transform;
    theta_component components[MAX_COMPONENTS];
    u32 components_length;
    char identifier[MAX_STRING];
};
