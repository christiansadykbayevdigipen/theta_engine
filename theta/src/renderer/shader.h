#pragma once

/*
This file was refactored with the assistance of generative AI.
*/

#include "core.h"
#include <cglm/cglm.h>
#include "object/light.h"
#include "uniform_buffer.h"

#define MAX_UBO_COUNT 15

struct theta_material;

typedef enum {
    THETA_SHADER_TYPE_BASIC_SHADER_TEXTURED,
    THETA_SHADER_TYPE_BASIC_SHADER_COLORED,
    THETA_SHADER_TYPE_LIGHTING_SHADER_TEXTURED
}theta_shader_type;

/*
@brief An opaque handle to a shader program. Create one with theta_shader_program_init or theta_shader_program_init_type and free it with theta_shader_program_destroy.
*/
typedef struct theta_shader_program theta_shader_program;

/*
@brief Initializes a shader program for theta.
@param filename The location of the full shader program with both Pixel and Vertex shaders mixed together.
@return A handle to the new shader program, or NULL if the rendering API is not supported.
*/
THETA_API theta_shader_program* theta_shader_program_init(const char* filename);

/*
@brief Initializes a shader program for theta.
@param type The type of default shader to give to theta. Theta has a shader bank of default shaders.
@return A handle to the new shader program, or NULL if the type does not exist.
*/
THETA_API theta_shader_program* theta_shader_program_init_type(theta_shader_type type);

/*
@brief Sets the model, view and projection matrices of the shader program.
@param program The shader program to set the matrices on.
@param model The model matrix.
@param view The view matrix.
@param projection The projection matrix.
*/
THETA_API void theta_shader_program_set_mvp(theta_shader_program* program, mat4 model, mat4 view, mat4 projection);

/*
@brief Fills the shader program's material uniforms and binds the material's textures to it.
@param program The shader program to give the material to.
@param material The material to give.
*/
THETA_API void theta_shader_program_give_material(theta_shader_program* program, struct theta_material* material);

/*
@brief Gives the shader program the lights in the scene and the position they are viewed from.
@param program The shader program to give the lights to.
@param lights An array of lights.
@param light_count The number of lights in the array.
@param viewing_position The position of the camera.
*/
THETA_API void theta_shader_program_set_light(theta_shader_program* program, theta_light* lights, u32 light_count, vec3 viewing_position);

/*
@brief Sets a float uniform in the shader program.
@param program The shader program.
@param name The name of the uniform in the shader.
@param data The value to set.
*/
THETA_API void theta_shader_program_give_uniform1f(theta_shader_program* program, const char* name, f32 data);

/*
@brief Sets an integer uniform in the shader program.
@param program The shader program.
@param name The name of the uniform in the shader.
@param data The value to set.
*/
THETA_API void theta_shader_program_give_uniform1i(theta_shader_program* program, const char* name, s32 data);

/*
@brief Sets a vec2 uniform in the shader program.
@param program The shader program.
@param name The name of the uniform in the shader.
@param data The value to set.
*/
THETA_API void theta_shader_program_give_uniform2f(theta_shader_program* program, const char* name, vec2 data);

/*
@brief Sets a vec3 uniform in the shader program.
@param program The shader program.
@param name The name of the uniform in the shader.
@param data The value to set.
*/
THETA_API void theta_shader_program_give_uniform3f(theta_shader_program* program, const char* name, vec3 data);

/*
@brief Sets a vec4 uniform in the shader program.
@param program The shader program.
@param name The name of the uniform in the shader.
@param data The value to set.
*/
THETA_API void theta_shader_program_give_uniform4f(theta_shader_program* program, const char* name, vec4 data);

/*
@brief Sets a mat4 uniform in the shader program.
@param program The shader program.
@param name The name of the uniform in the shader.
@param data The value to set.
*/
THETA_API void theta_shader_program_give_uniform_mat4f(theta_shader_program* program, const char* name, mat4 data);

/*
@brief Attaches a uniform buffer to the shader program.
@param program The shader program.
@param buffer The uniform buffer to attach. The shader program does not take ownership of it.
*/
THETA_API void theta_shader_program_give_uniform_buffer(theta_shader_program* program, theta_uniform_buffer* buffer);

/*
@brief Frees a shader program and sets the caller's handle to NULL.
@param program A pointer to the shader program handle to destroy. Does nothing if it is NULL or points to NULL.
*/
THETA_API void theta_shader_program_destroy(theta_shader_program** program);
