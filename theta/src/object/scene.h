#pragma once

/*
This file was refactored with the assistance of generative AI.
*/

#include "core.h"
#include "object.h"
#include "camera.h"
#include "light.h"
#include "renderer/skybox.h"

#define MAX_LIGHTS 99

/*
@brief An opaque handle to a scene. Create one with theta_scene_init and free it with theta_scene_destroy.
*/
typedef struct theta_scene theta_scene;

// Initializes a blank scene with a camera. The scene takes ownership of the camera and destroys it in theta_scene_destroy.
THETA_API theta_scene* theta_scene_init(theta_camera* camera);

// Adds a game object to the stack of game objects in the scene. There is no maximum limit of game objects.
// The scene takes ownership of the game object. If a game object with the same identifier already exists, the new one is destroyed and not added.
THETA_API void theta_scene_add_game_object(theta_scene* scene, theta_game_object* game_object);

// Returns the bound camera of the scene.
THETA_API theta_camera* theta_scene_get_bound_camera(theta_scene* scene);

// Gets a game object by index in the scene's game object list. If it is out of bounds, this will return NULL.
THETA_API theta_game_object* theta_scene_get_game_object(theta_scene* scene, u32 index);

// Gets a game object by the identifier.
THETA_API theta_game_object* theta_scene_get_game_object_by_tag(theta_scene* scene, const char* tag);

THETA_API u32 theta_scene_get_game_object_count(theta_scene* scene);

// Returns the scene's array of game object handles. It has theta_scene_get_game_object_count entries, and is only valid until a game object is added or removed.
THETA_API theta_game_object** theta_scene_get_game_objects(theta_scene* scene);

THETA_API u32 theta_scene_get_index_by_game_object(theta_scene* scene, theta_game_object* object);

// Removes a game object from the scene and destroys it.
THETA_API void theta_scene_remove_game_object(theta_scene* scene, theta_game_object* object);

// Removes the game object at the index from the scene and destroys it.
THETA_API void theta_scene_remove_game_object_by_index(theta_scene* scene, u32 index);

// Adds a light to the light stack in the scene. There is a maximum of MAX_LIGHTS that is permitted per scene.
THETA_API void theta_scene_add_light(theta_scene* scene, theta_light light);

/*
@brief Gets a light in the scene, which you can change directly to move or recolor it.
@param scene The scene.
@param index The index of the light, in the order the lights were added.
@return A pointer to the light, or NULL if the index is out of range. Valid until the scene is destroyed.
*/
THETA_API theta_light* theta_scene_get_light(theta_scene* scene, u32 index);

// Adds a skybox to a particular scene.
THETA_API void theta_scene_give_skybox(theta_scene* scene, theta_skybox* skybox);

// Updates all game objects and behaviours associated with each game object
THETA_API void theta_scene_update(theta_scene* scene);

// Submits all renderables on the game object stack.
THETA_API void theta_scene_render(theta_scene* scene);

// Deallocates all of the memory allocated by the scene, including its camera and game objects, and sets the caller's handle to NULL.
// Does nothing if scene is NULL or points to NULL.
THETA_API void theta_scene_destroy(theta_scene** scene);