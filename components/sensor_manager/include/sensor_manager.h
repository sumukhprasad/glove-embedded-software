#pragma once
#include <stdint.h>


typedef struct {
	uint16_t flex[4];
	int16_t accel[3];
	int16_t gyro[3];
} sensor_data_t;


void sensor_manager_init(void);
void sensor_manager_calibrate(void);
void read_raw(sensor_data_t *data);
void sensor_manager_read(sensor_data_t *data);