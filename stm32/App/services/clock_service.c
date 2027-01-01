/*
 * clock_service.c
 *
 *  Created on: 28 груд. 2026 р.
 *      Author: pavelsobchenko
 */
#include "clock_service.h"
#include "ds1307/ds1307.h"

void clock_init(I2C_HandleTypeDef *hi2c) {
	DS1307_Init(hi2c);
}

void clock_update_time(app_data_t *data) {
	data->clock.sec = DS1307_GetSecond();
	data->clock.min = DS1307_GetMinute();
	data->clock.hour = DS1307_GetHour();
}

void clock_update_date(app_data_t *data) {
	data->clock.week_day = DS1307_GetDayOfWeek();
	data->clock.day = DS1307_GetDate();
	data->clock.month = DS1307_GetMonth();
	data->clock.year = DS1307_GetYear();
}
