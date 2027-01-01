#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define FRAME_START 0xAA
#define MAX_DATA_SIZE 128
#define MAX_FRAME_SIZE (MAX_DATA_SIZE + 4)
#define BYTE_TIMEOUT_MS 200

typedef enum {
	MSG_ACK,
    MSG_ESP_READY,
	MSG_WIFI_SETTINGS,
	MSG_WIFI_STATUS,
	MSG_SENSOR_SETTINGS,
	MSG_TELEMETRY,
	MSG_CLOCK,
} MsgType;

typedef enum { RX_START, RX_TYPE, RX_SIZE, RX_DATA, RX_CHECKSUM } RxState;

typedef struct {
	RxState state;
	uint8_t type;
	uint8_t size;
	uint8_t pos;
	uint8_t sum;
	uint32_t last_byte_at;
	uint8_t data[MAX_DATA_SIZE];
} Parser;

typedef struct {
    char ssid[33];
    char password[64];
} WifiSettingsPackage;

typedef struct {
	uint8_t connected;
	uint8_t ip[4];
} WifiStatusPackage;

typedef struct {
	uint8_t bme_freq;
} SensorSettingsPackage;

typedef struct {
	int8_t temperature;
	bool valid;
} TelemetryPackage;

typedef struct {
	uint8_t hour, min, sec, day, month, week_day; uint16_t year;
} TimePackage;

uint8_t checksum(const void *data, uint32_t len);
bool parser_feed(Parser *p, uint8_t byte, uint32_t now);
size_t frame_build(uint8_t *out, MsgType type, const void *data, uint8_t size);
