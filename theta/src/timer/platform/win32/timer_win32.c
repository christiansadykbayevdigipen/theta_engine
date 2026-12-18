/*
This file was refactored with the assistance of generative AI.
*/

#include "timer/timer_internal.h"
#if defined(THETA_PLATFORM_WIN32)

#include <Windows.h>
#include <malloc.h>

typedef struct {
    LARGE_INTEGER starting_time;
    LARGE_INTEGER frequency;
}theta_timer_windows_specifics;

theta_timer* theta_timer_init() {
    theta_timer* timer = INIT_STRUCT(theta_timer);
    timer->uninterpreted_data = malloc(sizeof(theta_timer_windows_specifics));

    return timer;
}

void theta_timer_reset(theta_timer* timer) {
    theta_timer_windows_specifics* self = DATA_CAST(theta_timer_windows_specifics, timer);
    
    QueryPerformanceFrequency(&self->frequency);
    QueryPerformanceCounter(&self->starting_time);
}

f64 theta_timer_get_elapsed(theta_timer* timer) {
    theta_timer_windows_specifics* self = DATA_CAST(theta_timer_windows_specifics, timer);
    
    LARGE_INTEGER ending_time;
    QueryPerformanceCounter(&ending_time);

    LARGE_INTEGER elapsed_microseconds;
    elapsed_microseconds.QuadPart = ending_time.QuadPart - self->starting_time.QuadPart;

    elapsed_microseconds.QuadPart *= 1000000;
    elapsed_microseconds.QuadPart /= self->frequency.QuadPart;

    f64 elapsed = (f64)elapsed_microseconds.QuadPart;

    elapsed /= (1e+6);

    return elapsed;
    return 0.1f;
}

void theta_timer_destroy(theta_timer** timer) {
    if(timer == NULL || *timer == NULL) {
        return;
    }

    free((*timer)->uninterpreted_data);
    free(*timer);
    *timer = NULL;
}

#endif