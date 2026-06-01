#pragma once

typedef enum {
	MODE_STREAMING,
	MODE_CALIBRATION
} system_mode_t;

system_mode_t system_get_mode(void);
void system_set_mode(system_mode_t new_mode);