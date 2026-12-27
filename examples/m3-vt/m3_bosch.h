// SPDX-License-Identifier: Apache-2.0
#ifndef M3_BOSCH_H
#define M3_BOSCH_H
#include <stdbool.h>
#include <math.h>
#include "bme280.h"
#if !defined(BME280_DOUBLE_ENABLE) || defined(BME280_32BIT_ENABLE) || defined(BME280_64BIT_ENABLE)
#error "Use matching BME280 double compensation mode in the host and driver"
#endif

/** Select exactly the channel authorized and already compensated by the host. */
static inline bool m3_bosch(bool approved, int8_t status, uint8_t sampled,
                            uint8_t requested, const struct bme280_data *data, double *out)
{
    if (!out) return false;
    *out = NAN;
    if (!approved || status != BME280_OK || !data || !(sampled & requested)) return false;
    switch (requested) {
    case BME280_TEMP:
        if (data->temperature >= -40 && data->temperature <= 85) *out = data->temperature;
        break;
    case BME280_HUM:
        if (data->humidity >= 0 && data->humidity <= 100) *out = data->humidity;
        break;
    case BME280_PRESS:
        if (data->pressure >= 30000 && data->pressure <= 110000) *out = data->pressure / 100;
        break;
    }
    return isfinite(*out);
}
#endif
