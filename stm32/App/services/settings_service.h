/*
 * settings_service.h
 *
 *  Created on: 28 груд. 2026 р.
 *      Author: pavelsobchenko
 */

#ifndef SERVICES_SETTINGS_SERVICE_H_
#define SERVICES_SETTINGS_SERVICE_H_
#include <stdbool.h>
#include <stdint.h>

bool settings_load(void);
bool settings_set_wifi(const char *ssid, const char *pass);
bool settings_set_sensor(uint8_t bme_freq);

const char *settings_wifi_ssid(void);
const char *settings_wifi_pass(void);
const uint8_t settings_bme_freq(void);

#endif /* SERVICES_SETTINGS_SERVICE_H_ */
