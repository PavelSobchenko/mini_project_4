/*
 * esp_bridge.h
 *
 *  Created on: 31 груд. 2026 р.
 *      Author: pavelsobchenko
 */

#ifndef SERVICES_ESP_BRIDGE_H_
#define SERVICES_ESP_BRIDGE_H_

#include "app_data.h"
#include "stm32f4xx_hal.h"

void esp_bridge_init(UART_HandleTypeDef *huart);
void esp_bridge_update(app_data_t *data);
void esp_bridge_send_telemetry(app_data_t *data);
void esp_bridge_send_time(app_data_t *data);

#endif /* SERVICES_ESP_BRIDGE_H_ */
