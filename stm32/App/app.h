/*
 * app.h
 *
 *  Created on: 28 груд. 2026 р.
 *      Author: pavelsobchenko
 */

#ifndef APP_H_
#define APP_H_
#include "stm32f4xx_hal.h"

void app_init(I2C_HandleTypeDef *hi2c, UART_HandleTypeDef *huart);
void app_run(void);


#endif /* APP_H_ */
