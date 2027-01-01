#include "stm_bridge.h"
#include "wifi_service.h"
#include "sensor_service.h"
#include "mqtt_service.h"
#include "config/app_config.h"

#include <stdatomic.h>
#include <stdint.h>
#include <string.h>
#include "esp_log.h"
#include "driver/uart.h"
#include "driver/gpio.h"
#include "esp_timer.h"

#define UART_PORT UART_NUM_1
#define UART_TX_PIN GPIO_NUM_17
#define UART_RX_PIN GPIO_NUM_18
#define UART_RTS_PIN  UART_PIN_NO_CHANGE
#define UART_CTS_PIN  UART_PIN_NO_CHANGE
#define UART_BAUD 115200
#define UART_BUF_SIZE (256)
#define ACK_TIMEOUT_MS 500

static const char *TAG = "stm-uart-bridge";

static Parser parser;
static uint8_t tx_frame[MAX_FRAME_SIZE];
static size_t tx_len;
static bool sent;
static uint32_t sent_at;
static atomic_bool event_busy;
static atomic_bool event_ready;

static void send_ack(uint8_t type) {
    uint8_t frame[5];
    size_t len = frame_build(frame, MSG_ACK, &type, 1);
    uart_write_bytes(UART_PORT, frame, len);
}

static void handle_message(void) {
    if (parser.type == MSG_ACK
        && sent
        && parser.size == 1
        && parser.data[0] == tx_frame[1]) {
            sent = false;
            event_ready = false;
            event_busy = false;
        }

    if (parser.type == MSG_WIFI_SETTINGS && parser.size == sizeof(WifiSettingsPackage)) {
        if (sent && tx_frame[1] == MSG_ESP_READY) {
                sent = false;
                event_ready = false;
                event_busy = false;
        }

        send_ack(parser.type);
        WifiSettingsPackage wifi;
	    memcpy(&wifi, parser.data, sizeof(wifi));
        ESP_LOGI(TAG, "Wifi settings received - ssid: %s;", wifi.ssid);
        if (wifi.ssid[0] != '\0') {
            wifi_sta_connect(wifi.ssid, wifi.password);
        }
    }

    if (parser.type == MSG_SENSOR_SETTINGS && parser.size == sizeof(SensorSettingsPackage)) {
        if (sent && tx_frame[1] == MSG_ESP_READY) {
                sent = false;
                event_ready = false;
                event_busy = false;
        }

        send_ack(parser.type);
        SensorSettingsPackage pack;
        memcpy(&pack, parser.data, sizeof(pack));
        ESP_LOGI(TAG, "Sensor settings received - bme_freq: %d;", pack.bme_freq);
        sensor_set_bme_freq(pack.bme_freq);
    }

    if (parser.type == MSG_TELEMETRY && parser.size == sizeof(TelemetryPackage)) {
        TelemetryPackage telemetry;
        memcpy(&telemetry, parser.data, sizeof(telemetry));
        char json[64];
        snprintf(json, sizeof(json), "{\"temperature\":%d, \"valid\": %s}", telemetry.temperature, telemetry.valid ? "true" : "false");
        mqtt_service_publish(MQTT_TOPIC_TELEMETRY, json);
    }

    if (parser.type == MSG_CLOCK && parser.size == sizeof(TimePackage)) {
        TimePackage time;
        memcpy(&time, parser.data, sizeof(time));
        char json[96];
        snprintf(json, sizeof(json),
            "{\"hour\":%u,\"min\":%u,\"sec\":%u,\"day\":%u,\"month\":%u,\"week_day\":%u,\"year\":%u}",
            time.hour, time.min, time.sec, time.day, time.month, time.week_day, time.year);
        mqtt_service_publish(MQTT_TOPIC_TIME, json);
    }
}

void init_stm_bridge(void) {
    uart_config_t uart_config = {
        .baud_rate = UART_BAUD,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    ESP_ERROR_CHECK(uart_driver_install(UART_PORT, UART_BUF_SIZE, UART_BUF_SIZE, 0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(UART_PORT, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(UART_PORT, UART_TX_PIN, UART_RX_PIN, UART_RTS_PIN, UART_CTS_PIN));

    stm_bridge_send(MSG_ESP_READY, NULL, 0);
}

void handle_stm_bridge_loop(void) {
    uint32_t now = esp_timer_get_time() / 1000;
	uint8_t buf[UART_BUF_SIZE];
	int len;

    while ((len = uart_read_bytes(UART_PORT, buf, sizeof(buf), 0)) > 0) {
		for (int i = 0; i < len; i++) {
			if (parser_feed(&parser, buf[i], now)) handle_message();
		}
	}

    if (event_ready && (!sent || now - sent_at >= ACK_TIMEOUT_MS)) {
        uart_write_bytes(UART_PORT, tx_frame, tx_len);
        sent = true;
        sent_at = now;
    }
}

bool stm_bridge_send(MsgType type, const void *data, size_t size) {
    if (size > MAX_DATA_SIZE) return false;
    if (atomic_exchange(&event_busy, true)) return false;

    tx_len = frame_build(tx_frame, type, data, size);
    event_ready = true;
    return true;
}