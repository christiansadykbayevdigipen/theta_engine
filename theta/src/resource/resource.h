#pragma once

/*
This file was refactored with the assistance of generative AI.
*/

#include "core.h"

typedef enum {
    THETA_RESOURCE_TYPE_BINARY,
    THETA_RESOURCE_TYPE_PLAIN_TEXT
}theta_resource_type;

/*
@brief An opaque handle to a resource, the contents of a file read into memory. Create one with theta_resource_init and free it with theta_resource_destroy.
*/
typedef struct theta_resource theta_resource;

// Reads a file and turns it into a theta resource. Returns a handle to the new resource.
THETA_API theta_resource* theta_resource_init(const char* filename, theta_resource_type resource_type);

/*
@brief Gets the contents of the file.
@param resource The resource.
@return The file's bytes. There are theta_resource_get_length of them. Valid until the resource is destroyed.
*/
THETA_API u8* theta_resource_get_data(theta_resource* resource);

/*
@brief Gets the size of the file's contents.
@param resource The resource.
@return The number of bytes returned by theta_resource_get_data.
*/
THETA_API u32 theta_resource_get_length(theta_resource* resource);

/*
@brief Gets how the file was read.
@param resource The resource.
@return The resource type given to theta_resource_init.
*/
THETA_API theta_resource_type theta_resource_get_type(theta_resource* resource);

// Deallocates all memory associated with the resource, and sets the caller's handle to NULL. Does nothing if resource is NULL or points to NULL.
THETA_API void theta_resource_destroy(theta_resource** resource);
