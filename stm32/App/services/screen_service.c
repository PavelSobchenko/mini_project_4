/*
 * screen_service.c
 *
 *  Created on: 28 груд. 2026 р.
 *      Author: pavelsobchenko
 */
#include "screen_service.h"

#include "stm32f4xx_hal.h"
#include "ssd1306/ssd1306.h"

#include "screens/screen_telemetry.h"
#include "screens/screen_system.h"

typedef struct {
	void (*draw)(const app_data_t *data);
	uint32_t duration_ms;
} screen_t;

static const screen_t screens[] = {
		{ screen_telemetry_draw, 10000},
		{ screen_system_draw, 5000 },
};

#define REFRESH_MS 500
#define SCREEN_COUNT (sizeof(screens) / sizeof(screens[0]))

static uint8_t current;
static uint32_t shown_at;
static uint32_t drawn_at;

void screen_service_init(void) {
	ssd1306_Init();
	shown_at = HAL_GetTick();
}

void screen_service_update(const app_data_t *data) {
	uint32_t now = HAL_GetTick();

	if (now - shown_at >= screens[current].duration_ms) {
		current = (current + 1) % SCREEN_COUNT;
		shown_at = now;
	} else if (now - drawn_at < REFRESH_MS) {
		return;
	}

	drawn_at = now;
	ssd1306_Fill(Black);
	screens[current].draw(data);
	ssd1306_FillRectangle(0, 62, ((now - shown_at) * 127) / screens[current].duration_ms, 63, White);
	ssd1306_UpdateScreenDMA();
}

bool screen_service_busy(void) {
	return ssd1306_IsBusy();
}
