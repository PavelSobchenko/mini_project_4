/*
 * clock_service.h
 *
 *  Created on: 28 груд. 2026 р.
 *      Author: pavelsobchenko
 */

#ifndef SERVICES_CLOCK_SERVICE_H_
#define SERVICES_CLOCK_SERVICE_H_
#include "stm32f4xx_hal.h"
#include "app_data.h"

void clock_init(I2C_HandleTypeDef *hi2c);
void clock_update_time(app_data_t *data);
void clock_update_date(app_data_t *data);

#endif /* SERVICES_CLOCK_SERVICE_H_ */
