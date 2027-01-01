/*
 * sensor_service.c
 *
 *  Created on: 28 груд. 2026 р.
 *      Author: pavelsobchenko
 */
#include "sensor_service.h"
#include "bme280/bme280.h"

typedef struct {
	I2C_HandleTypeDef *hi2c;
	uint8_t addr;
} bme_bus_t;

static bme_bus_t bus;
static struct bme280_dev dev;
static struct bme280_settings settings;

static int8_t bme_read(uint8_t reg, uint8_t *data, uint32_t len, void *intf_ptr)
{
	bme_bus_t *b = intf_ptr;
	return HAL_I2C_Mem_Read(b->hi2c, b->addr << 1, reg, I2C_MEMADD_SIZE_8BIT,
						  data, (uint16_t)len, 100) == HAL_OK
		 ? BME280_OK : BME280_E_COMM_FAIL;
}

static int8_t bme_write(uint8_t reg, const uint8_t *data, uint32_t len, void *intf_ptr)
{
	bme_bus_t *b = intf_ptr;
	return HAL_I2C_Mem_Write(b->hi2c, b->addr << 1, reg, I2C_MEMADD_SIZE_8BIT,
						   (uint8_t *)data, (uint16_t)len, 100) == HAL_OK ? BME280_OK : BME280_E_COMM_FAIL;
}

static void bme_delay_us(uint32_t period, void *intf_ptr)
{
  (void)intf_ptr;
  HAL_Delay((period + 999) / 1000);
}

bool sensor_bme_init(I2C_HandleTypeDef *hi2c) {
	bus.hi2c = hi2c;
	bus.addr = BME280_I2C_ADDR_PRIM;


	dev.intf     = BME280_I2C_INTF;
	dev.intf_ptr = &bus;
	dev.read     = bme_read;
	dev.write    = bme_write;
	dev.delay_us = bme_delay_us;

	if (bme280_init(&dev) != BME280_OK) return false;

	settings.filter = BME280_FILTER_COEFF_2;
	settings.osr_h = BME280_OVERSAMPLING_1X;
	settings.osr_p = BME280_OVERSAMPLING_1X;
	settings.osr_t = BME280_OVERSAMPLING_1X;
	settings.standby_time = BME280_STANDBY_TIME_0_5_MS;
	bme280_set_sensor_settings(BME280_SEL_ALL_SETTINGS, &settings, &dev);
	bme280_set_sensor_mode(BME280_POWERMODE_NORMAL, &dev);

	return true;
}

void sensor_bme_update(app_data_t *data) {
	struct bme280_data comp_data;
	int8_t rslt = bme280_get_sensor_data(BME280_TEMP, &comp_data, &dev);

	data->sensor.valid = rslt == BME280_OK;
	if (rslt == BME280_OK) {
	#ifdef BME280_DOUBLE_ENABLE
		data->sensor.temperature = (int8_t)comp_data.temperature;
	#else
		data->sensor.temperature = (int8_t)(comp_data.temperature / 100);
	#endif
	}
}
