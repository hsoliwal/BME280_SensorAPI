// SPDX-License-Identifier: Apache-2.0
#include "m3_bosch.h"
#include <assert.h>
typedef int8_t (*read_fn)(uint8_t, struct bme280_data *, struct bme280_dev *);
_Static_assert(_Generic(&bme280_get_sensor_data, read_fn: 1, default: 0), "driver API");
int main(void) {
    struct bme280_data d = {.pressure=101325, .temperature=-2.5, .humidity=25};
    double value;
    assert(m3_bosch(true, 0, BME280_ALL, BME280_PRESS, &d, &value) && value == 1013.25);
    assert(m3_bosch(true, 0, BME280_TEMP, BME280_TEMP, &d, &value) && value == -2.5);
    assert(m3_bosch(true, 0, BME280_HUM, BME280_HUM, &d, &value) && value == 25);
    assert(!m3_bosch(false, 0, BME280_ALL, BME280_HUM, &d, &value) && isnan(value));
    assert(!m3_bosch(true, -1, BME280_ALL, BME280_HUM, &d, &value));
    assert(!m3_bosch(true, 0, BME280_TEMP, BME280_HUM, &d, &value));
    assert(!m3_bosch(true, 0, BME280_ALL, BME280_ALL, &d, &value));
    d.pressure = NAN;
    assert(!m3_bosch(true, 0, BME280_ALL, BME280_PRESS, &d, &value));
}
