/*
This file was refactored with the assistance of generative AI.
*/

#include "uniform_buffer.h"

#include <malloc.h>
#include <memory.h>

#include "uniform_buffer_internal.h"
#include "renderer.h"
#include "renderer/context/opengl/ogluniform_buffer.h"

theta_uniform_buffer* theta_uniform_buffer_init(u64 data_size, const char* associated_name) {
    theta_uniform_buffer* buffer = INIT_STRUCT(theta_uniform_buffer);
    memset(buffer, 0, sizeof(theta_uniform_buffer));

    switch(theta_renderer_get_api()) {
    case THETA_API_OPENGL:
        theta_uniform_buffer_init_opengl(buffer, data_size, associated_name);
        return buffer;
    default:
        free(buffer);
        return NULL;
    }
}

void theta_uniform_buffer_update_data(theta_uniform_buffer* buffer, void* data) {
    buffer->update_data(buffer, data);
}

void theta_uniform_buffer_destroy(theta_uniform_buffer** buffer) {
    if(buffer == NULL || *buffer == NULL) {
        return;
    }

    (*buffer)->destroy(*buffer);
    free(*buffer);
    *buffer = NULL;
}
