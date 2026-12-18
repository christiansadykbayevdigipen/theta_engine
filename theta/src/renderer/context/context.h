#pragma once

/*
This file was refactored with the assistance of generative AI.
*/

#include "core.h"

#include "window/window.h"

/*
@brief An opaque handle to a rendering context. The rendering context is the low level access to things like vertex buffers, vertex arrays, (for OpenGL), swapchains (vulkan and direct x), etc.
It's the abstraction of these concepts so that the high level renderer can use these as another layer of abstraction. Create one with theta_rendering_context_init and free it with theta_rendering_context_destroy.
*/
typedef struct theta_rendering_context theta_rendering_context;

/*
@brief Initializes the theta rendering context
@param api The api to initialize the rendering context under. This must be the same context given to the window
@param window A pointer to a heap allocated theta window structure, that also must be initialized before given to this method
@return A handle to the new rendering context, or NULL if the API is not supported.
*/
THETA_API theta_rendering_context* theta_rendering_context_init(theta_api api, theta_window* window);

/*
@brief Clears the screen. Wipes it clean.
@param ctx The rendering context.
*/
THETA_API void theta_rendering_context_clear(theta_rendering_context* ctx);

/*
@brief Initiates the swapchain or swaps buffers, depending on what API you use.
@param ctx The rendering context.
*/
THETA_API void theta_rendering_context_swap(theta_rendering_context* ctx);

/*
@brief Changes the area of the window that is rendered to.
@param ctx The rendering context.
@param x The x location of the area, in pixels.
@param y The y location of the area, in pixels.
@param new_width The width of the area, in pixels.
@param new_height The height of the area, in pixels.
*/
THETA_API void theta_rendering_context_resize(theta_rendering_context* ctx, u32 x, u32 y, u32 new_width, u32 new_height);

/*
@brief Frees a rendering context and sets the caller's handle to NULL.
@param ctx A pointer to the rendering context handle to destroy. Does nothing if it is NULL or points to NULL.
*/
THETA_API void theta_rendering_context_destroy(theta_rendering_context** ctx);
