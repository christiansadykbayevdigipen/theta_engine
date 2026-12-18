#pragma once

/*
This file was built with the assistance of generative AI.
*/

// Private to the engine. Only engine .c files may include this header.

#include "input.h"

// The input descriptor structure denoting a list of bindings in which they all fall under the same event for input. For example, walking has multiple bindings, for controller, for keyboard, etc. Keyboard would use the A and D keys for example, and joystick would use the left joystick. 
typedef struct {
    char tag[MAX_STRING];
    theta_input_layout layout[MAX_LAYOUTS];
    u32 layout_count;
    void (*input_callback)(vec3);
    s32 status; // Either -1, 0, or 1. Basically, the last direction it headed.
}theta_input_descriptor;

/*
@brief The hidden layout of a theta input system.
@param inputs A stb_ds dynamic array of input actions and their bindings.
@param previous_cursor_position The cursor position from the last cursor event, used to work out how far the cursor moved.
*/
struct theta_input_system {
    theta_input_descriptor* inputs;
    vec2 previous_cursor_position;
};
