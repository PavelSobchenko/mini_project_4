/*
 * app.c
 *
 *  Created on: 28 груд. 2026 р.
 *      Author: pavelsobchenko
 */
#include "app.h"
#include "app_data.h"

#include <stdbool.h>
#include "services/sensor_service.h"
#include "services/clock_service.h"
#include "services/screen_service.h"
#include "services/storage_service.h"
#include "services/settings_service.h"
#include "services/esp_bridge.h"

#define CLOCK_PERIOD_MS 200

const uint8_t SENSOR_DEFAULT_HZ = 1;
app_data_t app_data;
static bool bme_ready;
static uint8_t last_min = 0xFF;
static uint32_t clock_at;
static uint32_t sensor_at;

static void update_clock(void) {
	clock_at = HAL_GetTick();
	clock_update_time(&app_data);
	if (last_min != app_data.clock.min) {
		last_min = app_data.clock.min;
		clock_update_date(&app_data);
	}
	esp_bridge_send_time(&app_data);
}

static void update_sensor(void) {
	sensor_at = HAL_GetTick();
	if (bme_ready) {
		sensor_bme_update(&app_data);
		esp_bridge_send_telemetry(&app_data);
	}
}

void app_init(I2C_HandleTypeDef *hi2c, UART_HandleTypeDef *huart) {
	bme_ready = sensor_bme_init(hi2c);
	clock_init(hi2c);
	screen_service_init();

	update_clock();
	update_sensor();

	storage_service_init(hi2c);
	settings_load();
	app_data.system.wifi_ssid = settings_wifi_ssid();
	app_data.system.bme_freq = settings_bme_freq();
	if (app_data.system.bme_freq == 0) app_data.system.bme_freq = SENSOR_DEFAULT_HZ;

	esp_bridge_init(huart);
}

void app_run(void) {
	esp_bridge_update(&app_data);
	app_data.system.has_settings = settings_wifi_ssid()[0] != '\0';

	if (screen_service_busy()) return;

	uint32_t now = HAL_GetTick();
	if (now - clock_at >= CLOCK_PERIOD_MS) update_clock();
	if (now - sensor_at >= (1000 / app_data.system.bme_freq)) update_sensor();

	screen_service_update(&app_data);
}
