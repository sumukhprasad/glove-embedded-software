idf_component_register(SRCS "sensor_manager.c"
                    INCLUDE_DIRS "include"
				REQUIRES "userint"
				PRIV_REQUIRES "driver" "esp_adc")
