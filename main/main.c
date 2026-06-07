#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "protocol.h"
#include "userint.h"
#include "system_state.h"


#define UART_PORT UART_NUM_0
#define BUF_SIZE 1024

QueueHandle_t sensor_queue;

void sensor_task(void *arg) {
	sensor_data_t data;
	TickType_t last = xTaskGetTickCount();

	while (1) {
		sensor_manager_read(&data);
		xQueueOverwrite(sensor_queue, &data);

		vTaskDelayUntil(&last, pdMS_TO_TICKS(10)); // 100 Hz
	}
}


void serial_task(void *arg) {
	sensor_data_t data;
	
	while (1) {
		if (system_get_mode() == MODE_STREAMING) {
			if (xQueueReceive(sensor_queue, &data, 0)) {
				protocol_send(&data);
			}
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
	sensor_manager_init();
	
	sensor_queue = xQueueCreate(1, sizeof(sensor_data_t));
	
	xTaskCreate(sensor_task, "sensor_task", 2048, NULL, 1, NULL);
	xTaskCreate(serial_task, "serial_task", 2048, NULL, 1, NULL);
}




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