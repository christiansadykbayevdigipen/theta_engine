/*
This file was refactored with the assistance of generative AI.
*/

#include "material.h"

#include <memory.h>
#include <malloc.h>

#include "material_internal.h"

theta_material* theta_material_init(theta_material_descriptor descriptor) {
    THETA_PROFILE();

    theta_material* material = INIT_STRUCT(theta_material);
    material->descriptor = descriptor;

    return material;
}

void theta_material_bind_to_shader(theta_material* material, theta_shader_program* shader_program) {
    THETA_PROFILE();

    theta_shader_program_give_material(shader_program, material);
}

void theta_material_destroy(theta_material** material) {
    if(material == NULL || *material == NULL) {
        return;
    }

    free(*material);
    *material = NULL;
}
