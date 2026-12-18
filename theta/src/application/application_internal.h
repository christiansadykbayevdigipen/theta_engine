#pragma once

/*
This file was built with the assistance of generative AI.
*/

// Private to the engine. Only engine .c files may include this header.

#include "application.h"
#include "timer/timer.h"

/*
@brief The hidden layout of a theta application.
@param descriptor The settings the application was created with.
@param window The application's window. Owned by the application.
@param input The application's input system. Owned by the application.
@param timer The timer that measures frame time. Owned by the application.
*/
struct theta_application {
    theta_application_descriptor descriptor;
    theta_window* window;
    theta_input_system* input;
    theta_timer* timer;
};
