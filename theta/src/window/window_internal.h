#pragma once

/*
This file was built with the assistance of generative AI.
*/

// Private to the engine. Only engine .c files may include this header.

#include "window.h"

struct theta_rendering_context;

/*
@brief The hidden layout of a theta window.
@param uninterpreted_data The platform specific window data (for example theta_shared_window_specifics).
@param api The rendering API the window was created for.
@param context The window's rendering context, owned by the window.
@param input_system The input system that receives the window's events. Not owned by the window.
@param width The width the window was created with, in pixels.
@param height The height the window was created with, in pixels.
@param close_requested The platform specific function behind theta_window_close_requested.
@param update The platform specific function behind theta_window_update.
@param destroy The platform specific function that frees the window's platform data (not the handle itself).
@param create_input_callbacks The platform specific function behind theta_window_create_input_callbacks.
@param change_title The platform specific function behind theta_window_change_title.
@param set_fullscreen The platform specific function behind theta_window_set_fullscreen.
@param set_cursor_lock The platform specific function behind theta_window_set_cursor_lock.
@param get_window_handle The platform specific function behind theta_window_get_window_handle.
@param set_context_viewport The platform specific function behind theta_window_set_context_viewport.
@param get_current_size The platform specific function behind theta_window_get_current_size.
*/
struct theta_window {
    void* uninterpreted_data;
    theta_api api;
    struct theta_rendering_context* context;
    struct theta_input_system* input_system;
    u32 width, height;

    BOOL (*close_requested)(struct theta_window*);
    void (*update)(struct theta_window*);
    void (*destroy)(struct theta_window*);
    void (*create_input_callbacks)(struct theta_window*, struct theta_input_system* input_system);
    void (*change_title)(struct theta_window*, const char* new_title);
    void (*set_fullscreen)(struct theta_window* window, BOOL fullscreen);
    void (*set_cursor_lock)(struct theta_window* window, BOOL cursor_lock);
    void* (*get_window_handle)(struct theta_window* window);
    void (*set_context_viewport)(struct theta_window* window, u32 x_location, u32 y_location, u32 width, u32 height);
    void (*get_current_size)(struct theta_window* window, u32* out_width, u32* out_height);
};
