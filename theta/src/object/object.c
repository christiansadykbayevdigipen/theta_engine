/*
This file was refactored with the assistance of generative AI.
*/

#include "object.h"
#include "object_internal.h"

#include <malloc.h>
#include <memory.h>

#include "stb_ds.h"

theta_game_object* theta_game_object_init(theta_transform transform, theta_renderable* renderable, const char* identifier) {
    THETA_PROFILE();

    theta_game_object* obj = INIT_STRUCT(theta_game_object);

    obj->components_length = 0;
    obj->transform = transform;
    strcpy(obj->identifier, identifier);

    theta_component c;
    c.data = renderable;
    c.type = THETA_COMPONENT_TYPE_RENDERABLE;

    theta_game_object_add_component(obj, c);

    return obj;
}

theta_transform* theta_game_object_get_transform(theta_game_object* obj) {
    return &obj->transform;
}

const char* theta_game_object_get_identifier(theta_game_object* obj) {
    return obj->identifier;
}

void theta_game_object_add_component(theta_game_object* obj, theta_component component) {
    THETA_PROFILE();
    if(obj->components_length + 1 > MAX_COMPONENTS) {
        THETA_ERROR("theta_game_object_add_component has failed. The reason being, the maximum number of components (%d) on a game object has been exceeded.\n", MAX_COMPONENTS);
        return;
    }

    if(theta_game_object_has_component(obj, component.type)) {
        THETA_ERROR("theta_game_object_add_component has failed. The reason being, there already is a component of the type supplied to this method.\n");
        return;
    }

    obj->components[obj->components_length] = component;

    obj->components_length++;
}

BOOL theta_game_object_has_component(theta_game_object* obj, theta_component_type type) {
    for(u32 i = 0; i < obj->components_length; i++) {
        if(obj->components[i].type == type) {
            return TRUE;
        }
    }

    return FALSE;
}

theta_component theta_game_object_get_component(theta_game_object *obj, theta_component_type type) {
    theta_component component;
    component.type = THETA_COMPONENT_TYPE_NULL;

    for (u32 i = 0; i < obj->components_length; i++) {
        if (obj->components[i].type == type) {
            return obj->components[i];
        }
    }

    THETA_ERROR("theta_game_object_get_component has failed. The reason being, there is no matches for the component type given to this theta game object.\n");
    return component;
}

void theta_game_object_get_model(theta_game_object* obj, mat4 model) {
    mat4 model_matrix;
    glm_mat4_identity(model_matrix);

    glm_scale(model_matrix, obj->transform.scale);
    mat4 rotation;
    glm_euler_xyz(obj->transform.rotation, rotation);
    glm_mat4_mul(model_matrix, rotation, model_matrix);
    glm_translate(model_matrix, obj->transform.position);

    glm_mat4_copy(model_matrix, model);
}

void theta_game_object_destroy(theta_game_object** obj) {
    THETA_PROFILE();

    if(obj == NULL || *obj == NULL) {
        return;
    }

    free(*obj);
    *obj = NULL;
}