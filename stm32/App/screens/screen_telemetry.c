/*
 * screen_telemetry.c
 *
 *  Created on: 28 груд. 2026 р.
 *      Author: pavelsobchenko
 */
#include "screen_telemetry.h"
#include "ssd1306/ssd1306.h"
#include "ssd1306/ssd1306_fonts.h"
#include <stdint.h>
#include <stdio.h>

static const char * const DAY_OF_WEEK[] = { "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};

void screen_telemetry_draw(const app_data_t *data) {
	char s_time[9];
	char s_date[15];
	char s_temp[16];

	snprintf(s_time, 9, "%02d:%02d:%02d", data->clock.hour, data->clock.min, data->clock.sec);
	ssd1306_SetCursor(8, 8);
	ssd1306_WriteString(s_time, Font_11x18, White);

	snprintf(
			s_date, 15, "%s %02d.%02d.%04d",
			DAY_OF_WEEK[data->clock.week_day],
			data->clock.day,
			data->clock.month,
			data->clock.year
	);
	ssd1306_SetCursor(8, 38);
	ssd1306_WriteString(s_date, Font_7x10, White);

	if (data->sensor.valid) {
		snprintf(s_temp, sizeof(s_temp), "Temp. %d (c)", data->sensor.temperature);
	} else {
		snprintf(s_temp, sizeof(s_temp), "BME err");
	}

	ssd1306_SetCursor(8, 48);
	ssd1306_WriteString(s_temp, Font_6x8, White);
}

