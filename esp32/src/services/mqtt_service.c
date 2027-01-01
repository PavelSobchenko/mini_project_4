#include "mqtt_service.h"
#include "config/app_config.h"

#include <stdatomic.h>
#include <stdint.h>
#include "esp_log.h"
#include "mqtt_client.h"

static const char *TAG = "mqtt";
static esp_mqtt_client_handle_t client;
static atomic_bool connected;

static void mqtt_event_handler(void *arg, esp_event_base_t base, int32_t id, void *data) {
    esp_mqtt_event_handle_t event = data;

    switch(id) {
        case MQTT_EVENT_CONNECTED:
            connected = true;
            ESP_LOGI(TAG, "connected");
            esp_mqtt_client_enqueue(event->client, MQTT_TOPIC_STATUS, "online", 0, 1, 1, true);
            break;
        case MQTT_EVENT_DISCONNECTED:
            connected = false;
            ESP_LOGW(TAG, "disconnected");
            break;
        default:
            break;
    }
}

void mqtt_service_start(void) {
    if (client != NULL) return;

    esp_mqtt_client_config_t cfg = {
        .broker.address.uri = MQTT_BROKER_URI,
        .session.keepalive = 15,
        .session.last_will = {
            .topic = MQTT_TOPIC_STATUS,
            .msg = "offline",
            .qos = 1,
            .retain = 1,
        },
    };

    client = esp_mqtt_client_init(&cfg);
    if (client == NULL) {
        ESP_LOGE(TAG, "init failed");
        return;
    }

    ESP_ERROR_CHECK(esp_mqtt_client_register_event(client, MQTT_EVENT_ANY, mqtt_event_handler, NULL));
    ESP_ERROR_CHECK(esp_mqtt_client_start(client));
}

bool mqtt_service_publish(const char *topic, const char *payload) {
    if (!connected) return false;
    return esp_mqtt_client_enqueue(client, topic, payload, 0, 0, 0, true) >= 0;
}