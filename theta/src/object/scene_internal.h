#pragma once

/*
This file was built with the assistance of generative AI.
*/

// Private to the engine. Only engine .c files may include this header.

#include "scene.h"

/*
@brief The hidden layout of a theta scene.
@param game_objects A stb_ds dynamic array of game object handles, owned by the scene.
@param bound_camera The camera the scene is viewed through, owned by the scene.
@param lights The lights in the scene.
@param light_count The number of lights in the lights array.
*/
struct theta_scene {
    theta_game_object** game_objects;
    theta_camera* bound_camera;
    theta_light lights[MAX_LIGHTS];
    u32 light_count;
};
