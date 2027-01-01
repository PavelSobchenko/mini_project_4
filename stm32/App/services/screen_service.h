/*
 * screen_service.h
 *
 *  Created on: 28 груд. 2026 р.
 *      Author: pavelsobchenko
 */

#ifndef SERVICES_SCREEN_SERVICE_H_
#define SERVICES_SCREEN_SERVICE_H_
#include "app_data.h"

void screen_service_init(void);
void screen_service_update(const app_data_t *data);
bool screen_service_busy(void);

#endif /* SERVICES_SCREEN_SERVICE_H_ */
