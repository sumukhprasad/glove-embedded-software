#include <stdio.h>
#include "sensor_manager.h"
#include "userint.h"
#include "driver/i2c.h"
#include "esp_adc/adc_oneshot.h"
#include "freertos/FreeRTOS.h"

#define I2C_MASTER_NUM I2C_NUM_0
#define SDA_PIN 19
#define SCL_PIN 21
#define I2C_FREQ 100000

#define MPU6050_ADDR 0x68

static adc_oneshot_unit_handle_t adc_handle;

static int32_t gyro_offset[3] = {0};
static int32_t accel_offset[3] = {0};
static bool calibrated = false;

void sensor_manager_init(void) {
	i2c_config_t conf = {
		.mode = I2C_MODE_MASTER,
		.sda_io_num = SDA_PIN,
		.scl_io_num = SCL_PIN,
		.sda_pullup_en = GPIO_PULLUP_ENABLE,
		.scl_pullup_en = GPIO_PULLUP_ENABLE,
		.master.clk_speed = I2C_FREQ
	};

	i2c_param_config(I2C_MASTER_NUM, &conf);
	i2c_driver_install(I2C_MASTER_NUM, conf.mode, 0, 0, 0);

	uint8_t wake_cmd[2] = {0x6B, 0x00}; // PWR_MGMT_1 register

	i2c_master_write_to_device(
		I2C_MASTER_NUM,
		MPU6050_ADDR,
		wake_cmd,
		2,
		pdMS_TO_TICKS(100)
	);

	adc_oneshot_unit_init_cfg_t init_config = {
		.unit_id = ADC_UNIT_1
	};
	
	adc_oneshot_new_unit(&init_config, &adc_handle);
	
	adc_oneshot_chan_cfg_t config = {
		.bitwidth = ADC_BITWIDTH_DEFAULT,  // 12-bit mode
		.atten = ADC_ATTEN_DB_12           // 0-3.3V, 12dB attenuation
	};
	
	adc_oneshot_config_channel(adc_handle, ADC_CHANNEL_4, &config); // GPIO32
	adc_oneshot_config_channel(adc_handle, ADC_CHANNEL_5, &config); // GPIO33
	adc_oneshot_config_channel(adc_handle, ADC_CHANNEL_6, &config); // GPIO34
	adc_oneshot_config_channel(adc_handle, ADC_CHANNEL_7, &config); // GPIO35
	
	sensor_manager_calibrate();
}


void sensor_manager_calibrate(void) {
	setLEDStrip(1,0,1,0,1);
	vTaskDelay(pdMS_TO_TICKS(200));
	
	sensor_data_t data;

	int32_t gyro_sum[3] = {0};
	int32_t accel_sum[3] = {0};

	int samples = 1000;

	for (int i = 0; i < samples; i++) {
		read_raw(&data);

		for (int j = 0; j < 3; j++) {
			gyro_sum[j] += data.gyro[j];
			accel_sum[j] += data.accel[j];
		}
		vTaskDelay(pdMS_TO_TICKS(5));
	}

	for (int j = 0; j < 3; j++) {
		gyro_offset[j] = gyro_sum[j] / samples;
		accel_offset[j] = accel_sum[j] / samples;
	}

	calibrated = true;

	vTaskDelay(pdMS_TO_TICKS(200));
	setLEDStrip(0,0,0,0,0);
}


void read_raw(sensor_data_t *data) {
	if (data == NULL) return;

	uint8_t reg = 0x3B;
	uint8_t raw[14];

	esp_err_t err = i2c_master_write_read_device(
		I2C_MASTER_NUM,
		MPU6050_ADDR,
		&reg,
		1,
		raw,
		14,
		pdMS_TO_TICKS(100)
	);

	if (err != ESP_OK) {
		// failure fallback to 0
		for (int i = 0; i < 3; i++) {
			data->accel[i] = 0;
			data->gyro[i] = 0;
		}
	} else {
		// accel
		data->accel[0] = (raw[0] << 8) | raw[1];
		data->accel[1] = (raw[2] << 8) | raw[3];
		data->accel[2] = (raw[4] << 8) | raw[5];

		// gyro
		data->gyro[0] = (raw[8] << 8) | raw[9];
		data->gyro[1] = (raw[10] << 8) | raw[11];
		data->gyro[2] = (raw[12] << 8) | raw[13];
	}

	int val;
	adc_oneshot_read(adc_handle, ADC_CHANNEL_5, &val);
	data->flex[0] = val;
	adc_oneshot_read(adc_handle, ADC_CHANNEL_4, &val);
	data->flex[1] = val;
	adc_oneshot_read(adc_handle, ADC_CHANNEL_7, &val);
	data->flex[2] = val;
	adc_oneshot_read(adc_handle, ADC_CHANNEL_6, &val);
	data->flex[3] = val;
}

void sensor_manager_read(sensor_data_t *data) {
	if (!data) return;

	read_raw(data);

	if (calibrated) {
		for (int i = 0; i < 3; i++) {
			data->gyro[i] -= gyro_offset[i];
			data->accel[i] -= accel_offset[i];
		}
	}
}