#include "system_state.h"

static system_mode_t current_mode = MODE_STREAMING;

system_mode_t system_get_mode(void) {
    return current_mode;
}

void system_set_mode(system_mode_t new_mode) {
    current_mode = new_mode;
}