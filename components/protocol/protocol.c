#include <stdio.h>
#include "protocol.h"
#include "sensor_manager.h"
#include "userint.h"
#include "system_state.h"

#include "driver/uart.h"
#include "driver/gpio.h"

#define UART_PORT UART_NUM_0
#define HEADER 0xAA

static uint8_t calc_checksum(uint8_t *data, int len) {
	uint8_t sum = 0;
	for (int i = 0; i < len; i++) {
		sum += data[i];
	}
	return sum;
}

void protocol_send(sensor_data_t *data) {
	uint8_t buffer[64];
	int idx = 0;

	buffer[idx++] = HEADER;

	// payload length
	uint8_t payload_len = sizeof(sensor_data_t);
	buffer[idx++] = payload_len;

	// copy struct as raw bytes
	memcpy(&buffer[idx], data, payload_len);
	idx += payload_len;

	// checksum
	uint8_t checksum = calc_checksum(&buffer[1], payload_len + 1);
	buffer[idx++] = checksum;

	uart_write_bytes(UART_PORT, (const char *)buffer, idx);
}


void protocol_receive(void) {
	uint8_t c;
	
	int len = uart_read_bytes(UART_PORT, &c, 1, pdMS_TO_TICKS(10));
	
	if (len>0) {
		switch (c) {
			case 'S':
				gpio_set_level(DATA_SEND_INDICATOR_GPIO, 0);
				system_set_mode(MODE_STREAMING);
				break;
			
			case 'P':
				gpio_set_level(DATA_SEND_INDICATOR_GPIO, 1);
				system_set_mode(MODE_CALIBRATION);
				break;
			
			case 'R':
				if (system_get_mode() == MODE_STREAMING) break;
				sensor_data_t frame = {
					.flex = {5,6,7,8},
					.accel = {5,6,7},
					.gyro = {5,6,7}
				};
			
				protocol_send(&frame);
				break;
		}
	}
}