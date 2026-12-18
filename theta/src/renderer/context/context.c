/*
This file was refactored with the assistance of generative AI.
*/

#include "context.h"

#include <malloc.h>

#include "context_internal.h"
#include "opengl/oglcontext.h"

theta_rendering_context* theta_rendering_context_init(theta_api api, theta_window* window) {
    THETA_PROFILE();
    switch(api) {
    case THETA_API_OPENGL:
        return theta_rendering_context_init_opengl(window);
        break;
    default:
        THETA_FATAL("theta_rendering_context_init has failed. The reason being, the API requested either does not exist or is not implemented yet.\n");
        return NULL;
        break;
    }
}

void theta_rendering_context_clear(theta_rendering_context* ctx) {
    ctx->clear(ctx);
}

void theta_rendering_context_swap(theta_rendering_context* ctx) {
    ctx->swap(ctx);
}

void theta_rendering_context_resize(theta_rendering_context* ctx, u32 x, u32 y, u32 new_width, u32 new_height) {
    ctx->resize(ctx, x, y, new_width, new_height);
}

void theta_rendering_context_destroy(theta_rendering_context** ctx) {
    THETA_PROFILE();

    if(ctx == NULL || *ctx == NULL) {
        return;
    }

    (*ctx)->destroy(*ctx);
    free(*ctx);
    *ctx = NULL;
}
