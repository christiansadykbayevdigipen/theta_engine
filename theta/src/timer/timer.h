#pragma once

/*
This file was refactored with the assistance of generative AI.
*/

#include "core.h"

/*
@brief An opaque handle to a timer. Create one with theta_timer_init and free it with theta_timer_destroy.
*/
typedef struct theta_timer theta_timer;

/*
@brief This creates a theta timer.
@return A handle to the new timer. Call theta_timer_reset before reading the elapsed time.
*/
THETA_API theta_timer* theta_timer_init();

/*
@brief This resets the theta timer to the current time.
@param timer The timer to reset.
*/
THETA_API void theta_timer_reset(theta_timer* timer);

/*
@brief This checks the current time, and the last time that was saved into the theta timer (through theta_timer_reset), and calculates an elapsed time between the two time points. This returns the elapsed time in seconds.
@param timer The timer to read.
*/
THETA_API f64 theta_timer_get_elapsed(theta_timer* timer);

/*
@brief This frees a theta timer and sets the caller's handle to NULL.
@param timer A pointer to the timer handle to destroy. Does nothing if it is NULL or points to NULL.
*/
THETA_API void theta_timer_destroy(theta_timer** timer);
