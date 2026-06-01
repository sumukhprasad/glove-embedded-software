#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "protocol.h"
#include "userint.h"
#include "system_state.h"


#define UART_PORT UART_NUM_0
#define BUF_SIZE 1024



void serial_task(void *arg) {
	sensor_data_t frame = {
		.flex = {1,2,3,4},
		.accel = {1,2,3},
		.gyro = {1,2,3}
	};
	
	while (1) {
		if (system_get_mode() == MODE_STREAMING) {
			//protocol_send(&frame);
		}
		
		protocol_receive();

		vTaskDelay(pdMS_TO_TICKS(5));
	}
}




void app_main(void) {
	uart_config_t uart_config = {
		.baud_rate = 115200,
		.data_bits = UART_DATA_8_BITS,
		.parity    = UART_PARITY_DISABLE,
		.stop_bits = UART_STOP_BITS_1,
		.flow_ctrl = UART_HW_FLOWCTRL_DISABLE
	};

	// configure UART
	uart_param_config(UART_PORT, &uart_config);

	// install driver
	uart_driver_install(UART_PORT, BUF_SIZE * 2, 0, 0, NULL, 0);
	
	setupUserInterfacePins();
	
	xTaskCreate(serial_task, "serial_task", 2048, NULL, 1, NULL);
    
	/*printf("uart0 initialised, BUF_SIZE=%d\n", BUF_SIZE);

	uint8_t data[BUF_SIZE];

	while (1) {
		int len = uart_read_bytes(UART_PORT, data, BUF_SIZE, pdMS_TO_TICKS(100));

		if (len > 0) {
			for (int i = 0; i < len; i++) {
				printf("echo> %c\n", data[i]);
			}
		}
	}*/
}