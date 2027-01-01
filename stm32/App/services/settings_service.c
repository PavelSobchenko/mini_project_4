/*
 * settings_service.c
 *
 *  Created on: 28 груд. 2026 р.
 *      Author: pavelsobchenko
 */
#include "settings_service.h"
#include "storage_service.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SETTINGS_ADDR 0
#define SETTINGS_MAGIC 0x53455432

typedef struct {
	uint32_t magic;
	char wifi_ssid[33];
	char wifi_pass[65];
	uint8_t bme_freq;
	uint32_t crc;
} settings_t;

static settings_t settings;

static uint32_t crc32(const void *buf, size_t len) {
	const uint8_t *p = buf;
	uint32_t crc = 0xFFFFFFFF;

	while(len--) {
		crc ^= *p++;
		for (int i = 0; i < 8; i++) {
			crc = (crc & 1) ? (crc >> 1) ^ 0xEDB88320 : crc >> 1;
		}
	}
	return ~crc;
}

static bool settings_save(void) {
	static settings_t check;

	settings.magic = SETTINGS_MAGIC;
	settings.crc = crc32(&settings, offsetof(settings_t, crc));

	if (!storage_service_save(SETTINGS_ADDR, &settings, sizeof(settings))) return false;
	if (!storage_service_read(SETTINGS_ADDR, &check, sizeof(check))) return false;
	return memcmp(&settings, &check, sizeof(settings)) == 0;
}

bool settings_load(void) {
	if (storage_service_read(SETTINGS_ADDR, &settings, sizeof(settings))
			&& settings.magic == SETTINGS_MAGIC
			&& settings.crc == crc32(&settings, offsetof(settings_t, crc))) return true;

	memset(&settings, 0, sizeof(settings));
	return false;
}

bool settings_set_wifi(const char *ssid, const char *pass) {
	if (strlen(ssid) >= sizeof(settings.wifi_ssid)) return false;
	if (strlen(pass) >= sizeof(settings.wifi_pass)) return false;

	settings_t old = settings;

	if (strcmp(ssid, settings.wifi_ssid) == 0
			&& strcmp(pass, settings.wifi_pass) == 0) return true;

	strcpy(settings.wifi_ssid, ssid);
	strcpy(settings.wifi_pass, pass);
	if (settings_save()) return true;

	settings = old;
	return false;
}

bool settings_set_sensor(uint8_t bme_freq) {
	if (bme_freq == 0 || bme_freq > 10) return false;
	if(bme_freq == settings.bme_freq) return true;

	settings_t old = settings;
	settings.bme_freq = bme_freq;
	if (settings_save()) return true;

	settings = old;
	return false;
}

const char *settings_wifi_ssid(void) { return settings.wifi_ssid; }
const char *settings_wifi_pass(void) { return settings.wifi_pass; }
const uint8_t settings_bme_freq(void) { return settings.bme_freq; }
