idf_component_register(SRCS "protocol.c"
                    INCLUDE_DIRS "include"
				REQUIRES "sensor_manager" "userint" "system_state"
				PRIV_REQUIRES "esp_driver_uart" "esp_driver_gpio")
