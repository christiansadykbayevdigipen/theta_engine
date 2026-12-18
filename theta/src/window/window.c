/*
This file was refactored with the assistance of generative AI.
*/

#include "window.h"

#include <malloc.h>

#include "window_internal.h"

#if defined(THETA_PLATFORM_SHARED)
#include "platform/shared/shared_window.h"
#endif

theta_window* theta_window_init(u32 width, u32 height, const char* title, theta_api api) {
    THETA_PROFILE();
    #if defined(THETA_PLATFORM_SHARED)
    return theta_window_init_shared_window(width, height, title, api);
    #endif
}

BOOL theta_window_close_requested(theta_window* window) {
    return window->close_requested(window);
}

void theta_window_update(theta_window* window) {
    window->update(window);
}

void theta_window_create_input_callbacks(theta_window* window, struct theta_input_system* input_system) {
    window->create_input_callbacks(window, input_system);
}

void theta_window_change_title(theta_window* window, const char* new_title) {
    window->change_title(window, new_title);
}

void theta_window_set_fullscreen(theta_window* window, BOOL fullscreen) {
    window->set_fullscreen(window, fullscreen);
}

void theta_window_set_cursor_lock(theta_window* window, BOOL cursor_lock) {
    window->set_cursor_lock(window, cursor_lock);
}

void* theta_window_get_window_handle(theta_window* window) {
    return window->get_window_handle(window);
}

void theta_window_set_context_viewport(theta_window* window, u32 x_location, u32 y_location, u32 width, u32 height) {
    window->set_context_viewport(window, x_location, y_location, width, height);
}

void theta_window_get_current_size(theta_window* window, u32* out_width, u32* out_height) {
    window->get_current_size(window, out_width, out_height);
}

void theta_window_destroy(theta_window** window) {
    THETA_PROFILE();

    if(window == NULL || *window == NULL) {
        return;
    }

    (*window)->destroy(*window);
    free(*window);
    *window = NULL;
}
