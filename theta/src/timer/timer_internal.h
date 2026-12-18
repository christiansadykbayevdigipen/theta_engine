#pragma once

/*
This file was built with the assistance of generative AI.
*/

// Private to the engine. Only engine .c files may include this header.

#include "timer.h"

/*
@brief The hidden layout of a theta timer.
@param uninterpreted_data The platform specific timer data (theta_timer_posix_specifics or theta_timer_windows_specifics).
*/
struct theta_timer {
    void* uninterpreted_data;
};
