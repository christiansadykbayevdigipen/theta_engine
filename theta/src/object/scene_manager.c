#include "scene_manager.h"

#include <memory.h>
#include <malloc.h>

static theta_scene* g_active_scene = NULL;

void theta_scene_manager_set_active_scene(theta_scene* scene) {
    THETA_PROFILE();
    
    g_active_scene = scene;
}

theta_scene* theta_scene_manager_get_active_scene() {
    return g_active_scene;
}

void theta_scene_manager_destroy() {
    if(g_active_scene == NULL) return;

    /* Fixed with the assistance of generative AI: destroy the scene properly instead of only freeing it, so its camera and game objects are freed too. */
    theta_scene_destroy(&g_active_scene);
}