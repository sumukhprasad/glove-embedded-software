#include <stdio.h>
#include "userint.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define DELAY_MS 100
void setupUserInterfacePins(void) {
	// LEDs
	gpio_reset_pin(LED1);
	gpio_set_direction(LED1, GPIO_MODE_OUTPUT);
	gpio_set_level(LED1, 0);
	gpio_reset_pin(LED2);
	gpio_set_direction(LED2, GPIO_MODE_OUTPUT);
	gpio_set_level(LED2, 0);
	gpio_reset_pin(LED3);
	gpio_set_direction(LED3, GPIO_MODE_OUTPUT);
	gpio_set_level(LED3, 0);
	gpio_reset_pin(LED4);
	gpio_set_direction(LED4, GPIO_MODE_OUTPUT);
	gpio_set_level(LED4, 0);
	gpio_reset_pin(LED5);
	gpio_set_direction(LED5, GPIO_MODE_OUTPUT);
	gpio_set_level(LED5, 0);
	testLEDStrip();
}



void testLEDStrip(void) {
	int leds[] = {LED1, LED2, LED3, LED4, LED5};
	int num_leds = 5;
	
	for (int i = 0; i < num_leds; i++) {
		gpio_set_level(leds[i], 1);
		vTaskDelay(pdMS_TO_TICKS(DELAY_MS));
		gpio_set_level(leds[i], 0);
	}
	
	for (int i = num_leds - 1; i >= 0; i--) {
		gpio_set_level(leds[i], 1);
		vTaskDelay(pdMS_TO_TICKS(DELAY_MS));
		gpio_set_level(leds[i], 0);
	}
	
	gpio_set_level(LED1, 1);
	gpio_set_level(LED2, 1);
	gpio_set_level(LED3, 1);
	gpio_set_level(LED4, 1);
	gpio_set_level(LED5, 1);
	
	vTaskDelay(pdMS_TO_TICKS(200));
	
	gpio_set_level(LED1, 0);
	gpio_set_level(LED2, 0);
	gpio_set_level(LED3, 0);
	gpio_set_level(LED4, 0);
	gpio_set_level(LED5, 0);
	
	return;
}


void setLEDStrip(int v0, int v1, int v2, int v3, int v4) {
	gpio_set_level(LED1, v0);
	gpio_set_level(LED2, v1);
	gpio_set_level(LED3, v2);
	gpio_set_level(LED4, v3);
	gpio_set_level(LED5, v4);
	
	vTaskDelay(pdMS_TO_TICKS(200));
}