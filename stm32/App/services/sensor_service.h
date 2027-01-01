/*
 * sensor_service.h
 *
 *  Created on: 28 груд. 2026 р.
 *      Author: pavelsobchenko
 */

#ifndef SERVICES_SENSOR_SERVICE_H_
#define SERVICES_SENSOR_SERVICE_H_
#include "app_data.h"
#include <stdint.h>
#include <stdbool.h>
#include "stm32f4xx_hal.h"

bool sensor_bme_init(I2C_HandleTypeDef *hi2c);
void sensor_bme_update(app_data_t *data);


#endif /* SERVICES_SENSOR_SERVICE_H_ */
