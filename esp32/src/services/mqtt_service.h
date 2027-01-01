#pragma once
#include <stdbool.h>

void mqtt_service_start(void);
bool mqtt_service_publish(const char *topic, const char *payload);