/*
This file was refactored with the assistance of generative AI.
*/

#include "material.h"

#include <memory.h>
#include <malloc.h>

void theta_material_bind_to_shader(theta_material* material, theta_shader_program* shader_program) {
    THETA_PROFILE();

    theta_shader_program_give_material(shader_program, material);
}