#pragma once

/*
This file was built with the assistance of generative AI.
*/

// Private to the engine. Only engine .c files may include this header.

#include "shader.h"

struct theta_texture;

#define THETA_SHADER_MAX_BOUND_TEXTURES 10

/*
@brief The hidden layout of a theta shader program.
@param uninterpreted_data The API specific shader data (for example theta_shader_program_opengl_specifics).
@param set_mvp The API specific function behind theta_shader_program_set_mvp.
@param destroy The API specific function that frees the shader's API data (not the handle itself).
@param give_material The API specific function behind theta_shader_program_give_material.
@param set_light The API specific function behind theta_shader_program_set_light.
@param bound_textures The textures bound to the shader, in texture unit order.
@param bound_textures_length The number of textures in bound_textures.
@param give_uniform1f The API specific function behind theta_shader_program_give_uniform1f.
@param give_uniform1i The API specific function behind theta_shader_program_give_uniform1i.
@param give_uniform2f The API specific function behind theta_shader_program_give_uniform2f.
@param give_uniform3f The API specific function behind theta_shader_program_give_uniform3f.
@param give_uniform4f The API specific function behind theta_shader_program_give_uniform4f.
@param give_uniform_mat4f The API specific function behind theta_shader_program_give_uniform_mat4f.
@param give_uniform_buffer The API specific function behind theta_shader_program_give_uniform_buffer.
@param ubos The uniform buffers attached to the shader.
@param ubo_count The number of uniform buffers in ubos.
*/
struct theta_shader_program {
    void* uninterpreted_data;
    void (*set_mvp)(struct theta_shader_program* program, mat4 model, mat4 view, mat4 projection);
    void (*destroy)(struct theta_shader_program* program);
    void (*give_material)(struct theta_shader_program* program, struct theta_material* material);
    void (*set_light)(struct theta_shader_program* program, theta_light* lights, u32 light_count, vec3 viewing_position);
    struct theta_texture* bound_textures[THETA_SHADER_MAX_BOUND_TEXTURES];
    u32 bound_textures_length;
    void (*give_uniform1f)(struct theta_shader_program* program, const char* name, f32 data);
    void (*give_uniform1i)(struct theta_shader_program* program, const char* name, s32 data);
    void (*give_uniform2f)(struct theta_shader_program* program, const char* name, vec2 data);
    void (*give_uniform3f)(struct theta_shader_program* program, const char* name, vec3 data);
    void (*give_uniform4f)(struct theta_shader_program* program, const char* name, vec4 data);
    void (*give_uniform_mat4f)(struct theta_shader_program* program, const char* name, mat4 data);
    void (*give_uniform_buffer)(struct theta_shader_program* program, theta_uniform_buffer* buffer);
    theta_uniform_buffer* ubos[MAX_UBO_COUNT];
    u32 ubo_count;
};
