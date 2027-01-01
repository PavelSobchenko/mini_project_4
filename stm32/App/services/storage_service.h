/*
 * storage_service.h
 *
 *  Created on: 28 груд. 2026 р.
 *      Author: pavelsobchenko
 */

#ifndef SERVICES_STORAGE_SERVICE_H_
#define SERVICES_STORAGE_SERVICE_H_
#include "app_data.h"
#include "stm32f4xx_hal.h"
#include <stdbool.h>
#include <stdint.h>

void storage_service_init(I2C_HandleTypeDef *hi2c);
bool storage_service_read(uint32_t addr, void *buf, uint32_t len);
bool storage_service_save(uint32_t addr, const void *buf, uint32_t len);


#endif /* SERVICES_STORAGE_SERVICE_H_ */
