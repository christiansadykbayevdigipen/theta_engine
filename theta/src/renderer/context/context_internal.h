#pragma once

/*
This file was built with the assistance of generative AI.
*/

// Private to the engine. Only engine .c files may include this header.

#include "context.h"

/*
@brief The hidden layout of a theta rendering context.
@param api The api the context is initialized under
@param window The window the context is initialize for
@param uninterpreted_data The API specific data that is used in the APIcontext implementations
@param clear The API specific function behind theta_rendering_context_clear.
@param swap The API specific function behind theta_rendering_context_swap.
@param destroy The API specific function that frees the context's API data (not the handle itself).
@param resize The API specific function behind theta_rendering_context_resize.
*/
struct theta_rendering_context {
    theta_api api;
    theta_window* window;
    void* uninterpreted_data;

    void (*clear)(struct theta_rendering_context*);
    void (*swap)(struct theta_rendering_context*);
    void (*destroy)(struct theta_rendering_context*);
    void (*resize)(struct theta_rendering_context*, u32 x, u32 y, u32 new_width, u32 new_height);
};
