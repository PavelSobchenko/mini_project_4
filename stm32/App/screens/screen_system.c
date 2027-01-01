/*
 * screen_system.c
 *
 *  Created on: 28 груд. 2026 р.
 *      Author: pavelsobchenko
 */
#include "screen_system.h"
#include "ssd1306/ssd1306.h"
#include "ssd1306/ssd1306_fonts.h"
#include <stdio.h>

void screen_system_draw(const app_data_t *data) {
	if (data->system.has_settings) {
		char buf[21];
		const char *ssid = data->system.wifi_ssid;
		snprintf(buf, sizeof(buf), "WiFi: %.14s", ssid[0] ? ssid : "---");
		ssd1306_SetCursor(8, 8);
		ssd1306_WriteString(buf, Font_6x8, White);

		snprintf(buf, sizeof(buf), "Status: %s", data->system.is_connected ? "connected" : "disconnected");
		ssd1306_SetCursor(8, 18);
		ssd1306_WriteString(buf, Font_6x8, White);

		if (data->system.is_connected) {
			const uint8_t *ip = data->system.ip;
			snprintf(buf, sizeof(buf), "IP: %u.%u.%u.%u", ip[0], ip[1], ip[2], ip[3]);

			ssd1306_SetCursor(8, 28);
			ssd1306_WriteString(buf, Font_6x8, White);
		}

		snprintf(buf, sizeof(buf), "Sensor freq: %d Hz", data->system.bme_freq);
		ssd1306_SetCursor(8, data->system.is_connected ? 40 : 28);
		ssd1306_WriteString(buf, Font_6x8, White);

		return;
	}

	char s_temp[] = "Wifi data is missed";
	ssd1306_SetCursor(8, 8);
	ssd1306_WriteString(s_temp, Font_6x8, White);
}
