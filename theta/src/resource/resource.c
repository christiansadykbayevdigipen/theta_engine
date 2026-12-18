/*
This file was refactored with the assistance of generative AI.
*/

#include "resource.h"
#include "resource_internal.h"

#include <malloc.h>

#include <stdio.h>
#include <string.h>

#include "stb_ds.h"

theta_resource* theta_resource_init(const char* filename, theta_resource_type resource_type) {
    theta_resource* resource = INIT_STRUCT(theta_resource);

    resource->data = NULL;
    resource->length = 0;
    resource->resource_type = resource_type;
    
    char reading_mode[20] = "r";

    if(resource_type != THETA_RESOURCE_TYPE_PLAIN_TEXT) {
        strcpy(reading_mode, "rb");
    }
    
    FILE* file_handle = fopen(filename, reading_mode);
    THETA_ASSERT(file_handle, "theta_resource_init has failed. The reason being, the filename that has been requested does not exist!\n");

    char c;
    while((c = getc(file_handle)) != EOF) {
        arrpush(resource->data, c);
    }

    resource->length = arrlen(resource->data);

    fclose(file_handle);

    return resource;
}

u8* theta_resource_get_data(theta_resource* resource) {
    return resource->data;
}

u32 theta_resource_get_length(theta_resource* resource) {
    return resource->length;
}

theta_resource_type theta_resource_get_type(theta_resource* resource) {
    return resource->resource_type;
}

void theta_resource_destroy(theta_resource** resource) {
    if(resource == NULL || *resource == NULL) {
        return;
    }

    arrfree((*resource)->data);
    free(*resource);
    *resource = NULL;
}