/*
 * app_data.h
 *
 *  Created on: 28 груд. 2026 р.
 *      Author: pavelsobchenko
 */

#ifndef APP_DATA_H_
#define APP_DATA_H_
#include <stdbool.h>
#include <stdint.h>

typedef struct {
	struct { int8_t temperature; bool valid;  } sensor;
	struct { uint8_t hour, min, sec, day, month, week_day; uint16_t year; } clock;
	struct { const char *wifi_ssid; bool has_settings; bool is_connected; uint8_t ip[4]; uint8_t bme_freq; } system;
} app_data_t;



#endif /* APP_DATA_H_ */
