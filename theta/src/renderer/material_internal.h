#pragma once

/*
This file was built with the assistance of generative AI.
*/

// Private to the engine. Only engine .c files may include this header.

#include "material.h"

/*
@brief The hidden layout of a theta material.
@param descriptor The settings the material was created with.
*/
struct theta_material {
    theta_material_descriptor descriptor;
};
