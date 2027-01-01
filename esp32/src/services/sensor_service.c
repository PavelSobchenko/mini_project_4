#include "sensor_service.h"
#include <stdatomic.h>

static atomic_uchar bme_freq;

uint8_t sensor_get_bme_freq(void) {
    return bme_freq;
}

void sensor_set_bme_freq(uint8_t freq) {
    bme_freq = freq;
}