/*
 * storage_service.c
 *
 *  Created on: 28 груд. 2026 р.
 *      Author: pavelsobchenko
 */
#include "storage_service.h"
#include "i2c_memory/i2c_memory.h"
#include <stddef.h>

#define STORAGE_TIMEOUT_MS 100
static I2C_MemoryTypeDef eeprom;

void storage_service_init(I2C_HandleTypeDef *hi2c) {
	eeprom.I2Cx = *hi2c;
	eeprom.WP_GPIO = NULL;
	eeprom.MemoryCode = I2C_MEM_CODE_AT24C32;
	I2C_Memory_Init(&eeprom);
}

bool storage_service_read(uint32_t addr, void *buf, uint32_t len) {
	if (len == 0) return false;
	return I2C_Memory_BurstRead(&eeprom, addr, buf, len, STORAGE_TIMEOUT_MS) == I2C_MEM_STATUS_OK;
}

bool storage_service_save(uint32_t addr, const void *buf, uint32_t len) {
	if (len == 0) return false;
	return I2C_Memory_BurstWrite(&eeprom, addr, (uint8_t *)buf, len, STORAGE_TIMEOUT_MS) == I2C_MEM_STATUS_OK;
}
