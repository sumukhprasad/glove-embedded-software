#include <stdio.h>
#include "sensor_manager.h"


void sensor_manager_init(void) {
	// TODO
}

void sensor_manager_read(sensor_data_t *data) {
	if (data == NULL) return;
	
	
	sensor_data_t frame = {
		.flex = {1,2,3,4},
		.accel = {1,2,3},
		.gyro = {1,2,3}
	};
	
	*data = frame;
}