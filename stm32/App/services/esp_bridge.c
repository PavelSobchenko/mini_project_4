/*
 * esp_bridge.c
 *
 *  Created on: 31 груд. 2026 р.
 *      Author: pavelsobchenko
 */

#include "protocol.h"
#include "esp_bridge.h"
#include "services/settings_service.h"
#include "main.h"
#include <stdbool.h>
#include "string.h"

static UART_HandleTypeDef *uart;
static Parser parser;
static uint8_t rx_byte;
static uint8_t ring[256];
static volatile uint8_t head;
static uint8_t tail;

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
	if (huart != uart) return;
	ring[head++] = rx_byte;
	HAL_UART_Receive_IT(uart, &rx_byte, 1);
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart) {
	if (huart == uart) HAL_UART_Receive_IT(uart, &rx_byte, 1);
}

static void send_ack(uint8_t type) {
	uint8_t frame[5];
	size_t len = frame_build(frame, MSG_ACK, &type, 1);
	HAL_UART_Transmit(uart, frame, len, 10);
}

static void send_wifi_settings(void) {
	WifiSettingsPackage wifi = {0};
	strncpy(wifi.ssid, settings_wifi_ssid(), sizeof(wifi.ssid) - 1);
	strncpy(wifi.password, settings_wifi_pass(), sizeof(wifi.password) - 1);

	uint8_t frame[MAX_FRAME_SIZE];
	size_t len = frame_build(frame, MSG_WIFI_SETTINGS, &wifi, sizeof(wifi));
	HAL_UART_Transmit(uart, frame, len, 50);
}

static void send_sensor_settings(void) {
	SensorSettingsPackage pack = { .bme_freq = settings_bme_freq() };
	uint8_t frame[4 + sizeof(pack)];
	size_t len = frame_build(frame, MSG_SENSOR_SETTINGS, &pack, sizeof(pack));
	HAL_UART_Transmit(uart, frame, len, 50);
}

void esp_bridge_send_telemetry(app_data_t *data) {
	TelemetryPackage telemetry = {
		.temperature = data->sensor.temperature,
		.valid = data->sensor.valid,
	};
	uint8_t frame[4 + sizeof(telemetry)];
	size_t len = frame_build(frame, MSG_TELEMETRY, &telemetry, sizeof(telemetry));
	HAL_UART_Transmit(uart, frame, len, 50);
}

void esp_bridge_send_time(app_data_t *data) {
	TimePackage time = {
		.day = data->clock.day,
		.hour = data->clock.hour,
		.min = data->clock.min,
		.month = data->clock.month,
		.sec = data->clock.sec,
		.week_day = data->clock.week_day,
		.year = data->clock.year,
	};
	uint8_t frame[4 + sizeof(time)];
	size_t len = frame_build(frame, MSG_CLOCK, &time, sizeof(time));
	HAL_UART_Transmit(uart, frame, len, 50);
}

static void handle_message(app_data_t *data) {
	switch (parser.type) {
		case MSG_ACK:
			return;
		case MSG_ESP_READY:
			if (settings_wifi_ssid()[0] == '\0') send_ack(parser.type);
			else send_wifi_settings();
			send_sensor_settings();
			return;
		case MSG_WIFI_STATUS:
			if (parser.size != sizeof(WifiStatusPackage)) return;
			WifiStatusPackage status;
			memcpy(&status, parser.data, sizeof(status));
			data->system.is_connected = status.connected;
			memcpy(data->system.ip, &status.ip, sizeof(status.ip));
			break;
		case MSG_WIFI_SETTINGS: {
			if (parser.size != sizeof(WifiSettingsPackage)) return;
			WifiSettingsPackage wifi;
			memcpy(&wifi, parser.data, sizeof(wifi));
			if (!settings_set_wifi(wifi.ssid, wifi.password)) return;
			break;
		case MSG_SENSOR_SETTINGS:
			if (parser.size != sizeof(SensorSettingsPackage)) return;
			SensorSettingsPackage pack;
			memcpy(&pack, parser.data, sizeof(pack));
			if (!settings_set_sensor(pack.bme_freq)) return;
			data->system.bme_freq = pack.bme_freq;
			break;
		}
	}
	send_ack(parser.type);
}

void esp_bridge_init(UART_HandleTypeDef *huart) {
	uart = huart;
	HAL_UART_Receive_IT(uart, &rx_byte, 1);
}

void esp_bridge_update(app_data_t *data) {
	while (tail != head) {
		if (parser_feed(&parser, ring[tail++], HAL_GetTick())) handle_message(data);
	}
}
