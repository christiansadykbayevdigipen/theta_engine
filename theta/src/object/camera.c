/*
This file was refactored with the assistance of generative AI.
*/

#include "camera.h"
#include "camera_internal.h"
#include "cglm/euler.h"
#include "cglm/mat4.h"

#include <memory.h>
#include <malloc.h>

theta_camera* theta_camera_init(mat4 projection) {
    THETA_PROFILE();

    theta_camera* camera = INIT_STRUCT(theta_camera);

    vec3 pos = {0.0f, 0.0f, 0.0f};
    vec3 rot = {0.0f, 0.0f, 0.0f};
    vec3 sca = {1.0f, 1.0f, 1.0f};

    glm_vec3_copy(pos, camera->transform.position);
    glm_vec3_copy(rot, camera->transform.rotation);
    glm_vec3_copy(sca, camera->transform.scale);
    glm_mat4_copy(projection, camera->projection_matrix);

    return camera;
}

theta_transform* theta_camera_get_transform(theta_camera* camera) {
    return &camera->transform;
}

void theta_camera_get_view(theta_camera* camera, mat4 view) {
    mat4 view_matrix;
    glm_mat4_identity(view_matrix);

    glm_scale(view_matrix, camera->transform.scale);
    mat4 rotation;
    glm_euler_xyz(camera->transform.rotation, rotation);
    glm_mat4_mul(view_matrix, rotation, view_matrix);
    glm_translate(view_matrix, camera->transform.position);

    glm_mat4_copy(view_matrix, view);
}

void theta_camera_get_forward_vector(theta_camera* camera, vec3 forward) {
    mat4 view;
    theta_camera_get_view(camera, view);

    vec3 temp_forward = {view[0][2], view[1][2], view[2][2]};
    glm_normalize(temp_forward);

    glm_vec3_copy(temp_forward, forward);
}

void theta_camera_destroy(theta_camera** camera) {
    if(camera == NULL || *camera == NULL) {
        return;
    }

    free(*camera);
    *camera = NULL;
}
