#pragma once
#include "esp_http_server.h"
#include "cJSON.h"

esp_err_t ready_req_body(httpd_req_t *req, char *out);
esp_err_t send_json(httpd_req_t *req, const char *status, cJSON *root);
esp_err_t send_result(httpd_req_t *req, const char *status, bool ok, const char *message);