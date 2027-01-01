#include "app.h"
#include "protocol.h"
#include "services/wifi_service.h"
#include "services/server_service.h"
#include "services/stm_bridge.h"
#include "services/mqtt_service.h"
#include "routes/settings_routes.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include <stddef.h>
#include <stdint.h>

static void sync_wifi_status(void) {
    static uint32_t last_ip = UINT32_MAX;
    uint32_t ip = wifi_sta_get_ip();

    if (ip == last_ip) return;

    WifiStatusPackage status = { .connected = ip != 0 };
    memcpy(status.ip, &ip, sizeof(status.ip));

    if (stm_bridge_send(MSG_WIFI_STATUS, &status, sizeof(status))) {
        last_ip = ip;
    }
}

void app_init(void) {
    wifi_init_softap();
    httpd_handle_t server = start_webserver();

    if (server != NULL) {
        register_routes(server, settings_routes, settings_routes_len);
    }

    init_stm_bridge();
    // run_dns_server();
}

void app_run(void) {
    handle_stm_bridge_loop();
    sync_wifi_status();
    if (wifi_sta_get_ip() != 0) mqtt_service_start();
    vTaskDelay(pdMS_TO_TICKS(10));
}