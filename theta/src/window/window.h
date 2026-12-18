#pragma once

/*
This file was refactored with the assistance of generative AI.
*/

#include "core.h"

struct theta_input_system;

/*
@brief An opaque handle to a window. A window in Theta is where all the rendering goes to. Create one with theta_window_init and free it with theta_window_destroy.
*/
typedef struct theta_window theta_window;

/*
@brief This initializes the theta windowing system.
@param width The width you would like the window to be (in pixels).
@param height The height you would like the window to be (in pixels).
@param title The title you wish to give the window.
@param api The api that you wish to initialize the window as
@return A handle to the new window, or NULL if it could not be created.
*/
THETA_API theta_window* theta_window_init(u32 width, u32 height, const char* title, theta_api api);

/*
@brief Checks whether the user has asked to close the window.
@param window The window.
@return TRUE if the window should close.
*/
THETA_API BOOL theta_window_close_requested(theta_window* window);

/*
@brief Processes the window's pending events, such as input and resizing.
@param window The window.
*/
THETA_API void theta_window_update(theta_window* window);

/*
@brief Sends the window's keyboard and cursor events to an input system.
@param window The window.
@param input_system The input system that receives the events.
*/
THETA_API void theta_window_create_input_callbacks(theta_window* window, struct theta_input_system* input_system);

/*
@brief Changes the title of the window.
@param window The window.
@param new_title The new title.
*/
THETA_API void theta_window_change_title(theta_window* window, const char* new_title);

/*
@brief Switches the window between fullscreen and windowed.
@param window The window.
@param fullscreen TRUE for fullscreen, FALSE for windowed.
*/
THETA_API void theta_window_set_fullscreen(theta_window* window, BOOL fullscreen);

/*
@brief Hides or shows the cursor while it is over the window.
@param window The window.
@param cursor_lock TRUE to hide the cursor, FALSE to show it.
*/
THETA_API void theta_window_set_cursor_lock(theta_window* window, BOOL cursor_lock);

/*
@brief Gets the platform's own handle for the window (a GLFWwindow* on the shared platform).
@param window The window.
@return The platform window handle.
*/
THETA_API void* theta_window_get_window_handle(theta_window* window);

/*
@brief Changes the area of the window that is rendered to.
@param window The window.
@param x_location The x location of the area, in pixels.
@param y_location The y location of the area, in pixels.
@param width The width of the area, in pixels.
@param height The height of the area, in pixels.
*/
THETA_API void theta_window_set_context_viewport(theta_window* window, u32 x_location, u32 y_location, u32 width, u32 height);

/*
@brief Gets the current size of the window.
@param window The window.
@param out_width Receives the width, in pixels.
@param out_height Receives the height, in pixels.
*/
THETA_API void theta_window_get_current_size(theta_window* window, u32* out_width, u32* out_height);

/*
@brief Frees a window and its rendering context, and sets the caller's handle to NULL.
@param window A pointer to the window handle to destroy. Does nothing if it is NULL or points to NULL.
*/
THETA_API void theta_window_destroy(theta_window** window);
