#pragma once

/*
This file was refactored with the assistance of generative AI.
*/

#include "core.h"

#include "window/window.h"
#include "input/input.h"

#define SEC_PER_UPDATE 0.016

struct theta_application;

/*
@brief This is the data that theta needs to initialize the user defined application outlined in theta_application_init.
@param app_name This is the name you wish to give to the application
@param start This is the callback you wish to give to theta when you're application starts.
@param update This is the callback you wish to give to theta that will be called each application update event. It also gives you an elapsed time for physics calculations.
@param terminate This is the callback you wish to give to theta that will be called when the application is terminated.
@param api This is the api that you wish the application to be initialized for. This mainly applies to the renderer and windowing system.
*/
typedef struct {
    char app_name[MAX_STRING];
    void (*start)(struct theta_application* app);
    void (*update)(struct theta_application* app, f64 elapsed_time);
    void (*render)(struct theta_application* app, f64 frame_time);
    void (*terminate)(struct theta_application* app);
    theta_api api;
    BOOL starts_in_fullscreen;
    BOOL cursor_lock;
    BOOL F11_does_fullscreen;
}theta_application_descriptor;

/*
@brief An opaque handle to an application, in which the user defines their version of the application. Create one with theta_application_init and free it with theta_application_destroy.
*/
typedef struct theta_application theta_application;

/*
@brief This initializes the theta application
@param descriptor A descriptor to the parameters of which this application should be initialized as.
@return A handle to the initialized application.
*/
THETA_API theta_application* theta_application_init(theta_application_descriptor descriptor);

/*
@brief Gets the application's window.
@param app The application.
@return The window handle. Owned by the application.
*/
THETA_API theta_window* theta_application_get_window(theta_application* app);

/*
@brief Gets the application's input system, for binding inputs.
@param app The application.
@return The input system handle. Owned by the application.
*/
THETA_API theta_input_system* theta_application_get_input(theta_application* app);

/*
@brief This runs the application. This also starts the game loop. This will perform a while loop until the user requests the application to be closed. Hence, no function calls will be called after this in your main function, until the application has been requested to be terminated.
@param app A pointer to an initialized application structure.
*/
THETA_API void theta_application_run(theta_application* app);

// Sets the viewport location and size of the rendering context.
THETA_API void theta_application_set_viewport(theta_application* app, u32 x_location, u32 y_location, u32 width, u32 height);

THETA_API u32 theta_application_get_window_current_width(theta_application* app);
THETA_API u32 theta_application_get_window_current_height(theta_application* app);

/*
@brief This destroys the theta application, along with its window, input system and timer, and sets the caller's handle to NULL. This should ideally be called after theta_application_run.
@param app A pointer to the application handle to destroy. Does nothing if it is NULL or points to NULL.
*/
THETA_API void theta_application_destroy(theta_application** app);