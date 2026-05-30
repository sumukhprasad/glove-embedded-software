idf_component_register(SRCS "protocol.c"
                    INCLUDE_DIRS "include"
				REQUIRES "sensor_manager"
				PRIV_REQUIRES "esp_driver_uart")
