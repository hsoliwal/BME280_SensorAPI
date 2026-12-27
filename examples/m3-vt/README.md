<!-- SPDX-License-Identifier: Apache-2.0 -->
# BME280 compensated sample

Include `m3_bosch.h` in a C11 host built in Bosch double mode. Pass `m3_bosch` the completion status, requested conversion mask and data from the same `bme280_get_sensor_data` call. Authorize one requested output per call. `BME280_TEMP` gives °C, `BME280_HUM` gives %RH and `BME280_PRESS` converts Pa to hPa. The three channels share one source. A compensation clamp can hide a fault, so qualify the bus and operating range separately.

The caller must supply current scope and purpose authorization. This optional example starts no collection and provides no publication authority.

## Offline check

Run `sh examples/m3-vt/check.sh` from a [pinned source checkout](https://github.com/boschsensortec/BME280_SensorAPI/tree/c90d419492e26dd95586598a794e65eb2760753a) containing this example. Alternatively, pass the SDK checkout path as the first argument to `check.sh`. Requires a host compiler, `sha256sum` and original source line endings.

Checks compile the API signature and double-mode data layout. The fixture supplies compensated data without invoking a bus.
