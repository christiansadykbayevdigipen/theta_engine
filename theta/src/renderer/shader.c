/*
This file was refactored with the assistance of generative AI.
*/

#include "shader.h"

#include <malloc.h>
#include <memory.h>

#include "shader_internal.h"
#include "renderer/renderer.h"

#include "context/opengl/oglshader.h"

theta_shader_program* theta_shader_program_init(const char* filename) {
    THETA_PROFILE();

    theta_shader_program* program = INIT_STRUCT(theta_shader_program);
    memset(program, 0, sizeof(theta_shader_program));

    switch(theta_renderer_get_api()) {
    case THETA_API_OPENGL:
        theta_shader_program_init_opengl(program, filename);
        return program;
    default:
        free(program);
        return NULL;
    }
}

theta_shader_program* theta_shader_program_init_type(theta_shader_type type) {
    THETA_PROFILE();

    switch(type) {
    case THETA_SHADER_TYPE_BASIC_SHADER_TEXTURED:
        return theta_shader_program_init("res/basic_shader_textured.shader");
    case THETA_SHADER_TYPE_BASIC_SHADER_COLORED:
        return theta_shader_program_init("res/basic_shader_colored.shader");
    case THETA_SHADER_TYPE_LIGHTING_SHADER_TEXTURED:
        return theta_shader_program_init("res/pbr.shader");
    default:
        THETA_ERROR("theta_shader_program_init_type has failed. The reason being, the shader type given to theta_shader_program_init_type either does not exist, or has not been implemented yet!\n");
        return NULL;
    }
}

void theta_shader_program_set_mvp(theta_shader_program* program, mat4 model, mat4 view, mat4 projection) {
    program->set_mvp(program, model, view, projection);
}

void theta_shader_program_give_material(theta_shader_program* program, struct theta_material* material) {
    program->give_material(program, material);
}

void theta_shader_program_set_light(theta_shader_program* program, theta_light* lights, u32 light_count, vec3 viewing_position) {
    program->set_light(program, lights, light_count, viewing_position);
}

void theta_shader_program_give_uniform1f(theta_shader_program* program, const char* name, f32 data) {
    program->give_uniform1f(program, name, data);
}

void theta_shader_program_give_uniform1i(theta_shader_program* program, const char* name, s32 data) {
    program->give_uniform1i(program, name, data);
}

void theta_shader_program_give_uniform2f(theta_shader_program* program, const char* name, vec2 data) {
    program->give_uniform2f(program, name, data);
}

void theta_shader_program_give_uniform3f(theta_shader_program* program, const char* name, vec3 data) {
    program->give_uniform3f(program, name, data);
}

void theta_shader_program_give_uniform4f(theta_shader_program* program, const char* name, vec4 data) {
    program->give_uniform4f(program, name, data);
}

void theta_shader_program_give_uniform_mat4f(theta_shader_program* program, const char* name, mat4 data) {
    program->give_uniform_mat4f(program, name, data);
}

void theta_shader_program_give_uniform_buffer(theta_shader_program* program, theta_uniform_buffer* buffer) {
    program->give_uniform_buffer(program, buffer);
}

void theta_shader_program_destroy(theta_shader_program** program) {
    if(program == NULL || *program == NULL) {
        return;
    }

    (*program)->destroy(*program);
    free(*program);
    *program = NULL;
}
