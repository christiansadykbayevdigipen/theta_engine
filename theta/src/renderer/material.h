#pragma once

/*
This file was refactored with the assistance of generative AI.
*/

#include "core.h"
#include "shader.h"
#include "texture.h"

/*
@brief The settings a material is created from. Fill this in and pass it to theta_material_init.
@param albedo The color texture. NULL for none.
@param texture_tiling_x How many times the textures repeat horizontally.
@param texture_tiling_y How many times the textures repeat vertically.
@param uses_color Whether the material uses the flat color below.
@param color The flat color of the material, used when uses_color is TRUE.
@param metallic How metallic the material is, used when there is no metallic map.
@param roughness How rough the material is, used when there is no roughness map.
@param ao The ambient occlusion amount, used when there is no ambient occlusion map.
@param metallic_map The metallic texture. NULL for none.
@param roughness_map The roughness texture. NULL for none.
@param ao_map The ambient occlusion texture. NULL for none.
@param normal_map The normal map texture. NULL for none.
@param lighted Determines whether the material will have light sources affecting it.
@param is_skybox Whether the material belongs to a skybox.
*/
typedef struct {
    theta_texture* albedo;
    f32 texture_tiling_x;
    f32 texture_tiling_y;
    BOOL uses_color;
    vec3 color;
    f32 metallic, roughness, ao;
    theta_texture* metallic_map;
    theta_texture* roughness_map;
    theta_texture* ao_map;
    theta_texture* normal_map;
    BOOL lighted; // Determines whether the material will have light sources affecting it.
    BOOL is_skybox;
}theta_material_descriptor;

/*
@brief An opaque handle to a material. Create one with theta_material_init and free it with theta_material_destroy.
*/
typedef struct theta_material theta_material;

/*
@brief Creates a material from a descriptor.
@param descriptor The settings of the material. The material does not take ownership of the textures in it.
@return A handle to the new material.
*/
THETA_API theta_material* theta_material_init(theta_material_descriptor descriptor);

/*
@brief Gives the material's properties and textures to a shader program.
@param material The material to bind.
@param shader_program The shader program to bind the material to.
*/
THETA_API void theta_material_bind_to_shader(theta_material* material, theta_shader_program* shader_program);

/*
@brief Frees a material and sets the caller's handle to NULL. Does not destroy the material's textures.
@param material A pointer to the material handle to destroy. Does nothing if it is NULL or points to NULL.
*/
THETA_API void theta_material_destroy(theta_material** material);
