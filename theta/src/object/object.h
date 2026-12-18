#pragma once

/*
This file was refactored with the assistance of generative AI.
*/

#include "core.h"

#include "renderer/renderable.h"
#include <cglm/cglm.h>
#include "transform.h"

#define MAX_COMPONENTS 30

typedef enum {
    THETA_COMPONENT_TYPE_NULL,
    THETA_COMPONENT_TYPE_RENDERABLE,
}theta_component_type;

typedef struct {
    void* data;
    theta_component_type type;
}theta_component;

/*
@brief An opaque handle to a game object. Create one with theta_game_object_init and free it with theta_game_object_destroy.
*/
typedef struct theta_game_object theta_game_object;

// Creates a game object with a renderable component and returns a handle to it.
// The identifier is essentially the "name" of the game object. No two game objects can have the same identifier.
THETA_API theta_game_object* theta_game_object_init(theta_transform transform, theta_renderable* renderable, const char* identifier);

/*
@brief Gets the game object's transform, which you can change directly to move the game object.
@param obj The game object.
@return A pointer to the game object's transform. Valid until the game object is destroyed.
*/
THETA_API theta_transform* theta_game_object_get_transform(theta_game_object* obj);

/*
@brief Gets the game object's identifier (its name).
@param obj The game object.
@return The identifier. Valid until the game object is destroyed.
*/
THETA_API const char* theta_game_object_get_identifier(theta_game_object* obj);

// Adds a component to the game object's component-stack. There is a maximum of MAX_COMPONENTS allowed per game object.
THETA_API void theta_game_object_add_component(theta_game_object* obj, theta_component component);

// Checks to see if a game object has a particular component
THETA_API BOOL theta_game_object_has_component(theta_game_object* obj, theta_component_type type);

// Gets a component associated with the game object. Takes in the component type and spits out only one component (There can only be one component for each type of component in a game object). If it did not find a component of the specified component type, it will return a blank component with a type of THETA_COMPONENT_TYPE_NULL
THETA_API theta_component theta_game_object_get_component(theta_game_object* obj, theta_component_type type);

// Gets the model matrix associated with the game object
THETA_API void theta_game_object_get_model(theta_game_object* obj, mat4 model);

//  This method will destroy all associated components and will destroy itself, and sets the caller's handle to NULL.
//  Does nothing if obj is NULL or points to NULL.
THETA_API void theta_game_object_destroy(theta_game_object** obj);