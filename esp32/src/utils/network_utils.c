#include "network_utils.h"

esp_err_t ready_req_body(httpd_req_t *req, char *out) {
	size_t received = 0;
	while(received < req->content_len) {
        int ret = httpd_req_recv(req, out + received, req->content_len - received);
        if (ret <= 0) {
            return ESP_FAIL;
        }
        received += ret;
    }
    out[received] = '\0';
	return ESP_OK;
}

esp_err_t send_json(httpd_req_t *req, const char *status, cJSON *root)
{
	char *json = root ? cJSON_PrintUnformatted(root) : NULL;
	cJSON_Delete(root);

	if (json == NULL) {
		return httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "No memory");
	}

	httpd_resp_set_status(req, status);
	httpd_resp_set_type(req, "application/json");
	esp_err_t err = httpd_resp_sendstr(req, json);

	cJSON_free(json);
	return err;
}

esp_err_t send_result(httpd_req_t *req, const char *status, bool ok, const char *message)
{
	cJSON *root = cJSON_CreateObject();
	cJSON_AddBoolToObject(root, "ok", ok);
	cJSON_AddStringToObject(root, "message", message);
	return send_json(req, status, root);
}