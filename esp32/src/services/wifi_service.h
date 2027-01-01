#pragma once
#include <stdint.h>
#include "esp_err.h"

typedef struct {
    bool connected;
	char ssid[33];
	int8_t rssi;
	uint32_t ip;
} WifiStaStatus;

void wifi_init_softap(void);
void run_dns_server(void);
void wifi_get_status(WifiStaStatus *out);
esp_err_t wifi_sta_connect(const char *ssid, const char *password);
uint32_t wifi_sta_get_ip(void);