#include "settings_routes.h"
#include "utils/network_utils.h"
#include "services/wifi_service.h"
#include "services/stm_bridge.h"
#include "services/sensor_service.h"

#include "protocol.h"
#include "esp_netif_ip_addr.h"
#include "esp_log.h"
#include "esp_err.h"
#include "cJSON.h"
#include <string.h>

static const char *TAG = "SETTINGS_ROUTES";

extern const char settings_page_start[] asm("_binary_settings_page_html_start");

static esp_err_t settings_page_handler(httpd_req_t *req)
{
	httpd_resp_set_type(req, "text/html");
	return httpd_resp_send(req, settings_page_start, HTTPD_RESP_USE_STRLEN);
}

static esp_err_t settings_wifi_save_handler(httpd_req_t *req) {
    char buf[256];

    ESP_LOGI(TAG, "received wifi settings save request");
    if (req->content_len >= sizeof(buf)) {
        return send_result(req, HTTPD_400, false, "Too long");
    }

    ready_req_body(req, buf);

    cJSON *body = cJSON_Parse(buf);
    const cJSON *ssid = cJSON_GetObjectItemCaseSensitive(body, "ssid");
    const cJSON *password = cJSON_GetObjectItemCaseSensitive(body, "password");

    if (!cJSON_IsString(ssid) || !cJSON_IsString(password)) {
        cJSON_Delete(body);
        return send_result(req, HTTPD_400, false, "Invalid JSON");
    }

    size_t ssid_len = strlen(ssid->valuestring);
    size_t pass_len = strlen(password->valuestring);
    if (ssid_len == 0 || ssid_len > 32 || pass_len < 8 || pass_len > 63) {
        cJSON_Delete(body);
        return send_result(req, HTTPD_400, false, "Invalid ssid or password length");
    }

    ESP_LOGI(TAG, "SSID: %s", ssid->valuestring);

    WifiSettingsPackage wifi = {0};
    strncpy(wifi.ssid, ssid->valuestring, sizeof(wifi.ssid) - 1);
    strncpy(wifi.password, password->valuestring, sizeof(wifi.password) - 1);
    cJSON_Delete(body);

    esp_err_t err = wifi_sta_connect(wifi.ssid, wifi.password);

    if (err != ESP_OK) {
        return send_result(req, HTTPD_400, false, "Not correct password or ssid, try again");
    }

    if (!stm_bridge_send(MSG_WIFI_SETTINGS, &wifi, sizeof(wifi))) {
        return send_result(req, HTTPD_500, false, "Busy, try again");
    }

    return send_result(req, HTTPD_200, true, "Saved");
}

static esp_err_t settings_sensor_save_handler(httpd_req_t *req) {
    char buf[64];

    ESP_LOGI(TAG, "received sensor settings save request");
    if (req->content_len >= sizeof(buf)) {
        return send_result(req, HTTPD_400, false, "Too long");
    }

    ready_req_body(req, buf);

    cJSON *body = cJSON_Parse(buf);
    const cJSON *bme_freq = cJSON_GetObjectItemCaseSensitive(body, "bme_freq");
    
    if (!cJSON_IsNumber(bme_freq)) {
        cJSON_Delete(body);
        return send_result(req, HTTPD_400, false, "Invalid JSON");
    }

    if (bme_freq->valueint < 1 || bme_freq->valueint > 10) {
        cJSON_Delete(body);
        return send_result(req, HTTPD_400, false, "Invalid bme freq value");
    }

    SensorSettingsPackage pack = { .bme_freq = bme_freq->valueint };
    cJSON_Delete(body);

    if (!stm_bridge_send(MSG_SENSOR_SETTINGS, &pack, sizeof(pack))) {
        return send_result(req, HTTPD_500, false, "Busy, try again");
    }

    return send_result(req, HTTPD_200, true, "Saved");
}

static esp_err_t get_all_settings(httpd_req_t *req) {
    WifiStaStatus status = {0};
    SensorSettingsPackage sensors = {0};
    wifi_get_status(&status);
    sensors.bme_freq = sensor_get_bme_freq();

    char ip[16];
	esp_ip4_addr_t addr = { .addr = status.ip };
	snprintf(ip, sizeof(ip), IPSTR, IP2STR(&addr));

    cJSON *root = cJSON_CreateObject();
    cJSON *wifi = cJSON_AddObjectToObject(root, "wifi");
    cJSON_AddBoolToObject(wifi, "connected", status.connected);
	cJSON_AddStringToObject(wifi, "ssid", status.ssid);
	cJSON_AddStringToObject(wifi, "ip", ip);
	cJSON_AddNumberToObject(wifi, "rssi", status.rssi);

    cJSON *snrs = cJSON_AddObjectToObject(root, "sensors");
    cJSON_AddNumberToObject(snrs, "bme_freq", sensors.bme_freq);

	httpd_resp_set_hdr(req, "Cache-Control", "no-store");
	return send_json(req, HTTPD_200, root);
}

const httpd_uri_t settings_routes[] = {
    { .uri = "/settings", .method = HTTP_GET, .handler = settings_page_handler },
    { .uri = "/settings/all", .method = HTTP_GET, .handler = get_all_settings },
    { .uri = "/settings/wifi", .method = HTTP_POST, .handler = settings_wifi_save_handler },
    { .uri = "/settings/sensor", .method = HTTP_POST, .handler = settings_sensor_save_handler },
};

const size_t settings_routes_len = sizeof(settings_routes) / sizeof(settings_routes[0]);