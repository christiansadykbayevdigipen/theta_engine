/*
This file was refactored with the assistance of generative AI.
*/

#include "skybox.h"

#include <malloc.h>
#include <memory.h>

#include "skybox_internal.h"
#include "renderer.h"

#include "context/opengl/oglskybox.h"

theta_skybox* theta_skybox_init(char texture_locations[6][MAX_STRING]) {
    THETA_PROFILE();

    theta_skybox* skybox = INIT_STRUCT(theta_skybox);
    memset(skybox, 0, sizeof(theta_skybox));

    switch(theta_renderer_get_api()) {
    case THETA_API_OPENGL:
        theta_skybox_init_opengl(skybox, texture_locations);
        return skybox;
    default:
        free(skybox);
        return NULL;
    }
}

void theta_skybox_render(theta_skybox* skybox) {
    skybox->render(skybox);
}

void theta_skybox_bind_vp(theta_skybox* skybox, mat4 view, mat4 projection) {
    skybox->bind_vp(skybox, view, projection);
}

void theta_skybox_destroy(theta_skybox** skybox) {
    if(skybox == NULL || *skybox == NULL) {
        return;
    }

    (*skybox)->destroy(*skybox);
    free(*skybox);
    *skybox = NULL;
}
