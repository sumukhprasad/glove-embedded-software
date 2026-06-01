#include <stdio.h>
#include "userint.h"
#include "driver/gpio.h"

void setupUserInterfacePins(void) {
	gpio_reset_pin(DATA_SEND_INDICATOR_GPIO);
	gpio_set_direction(DATA_SEND_INDICATOR_GPIO, GPIO_MODE_OUTPUT);
}
