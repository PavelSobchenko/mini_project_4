#pragma once
#include "esp_http_server.h"

httpd_handle_t start_webserver(void);
esp_err_t register_routes(httpd_handle_t server, const httpd_uri_t *routes, size_t len);