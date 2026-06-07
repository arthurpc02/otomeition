#ifndef SENSOR_H
#define SENSOR_H

#include <stdbool.h>
#include <stdint.h>

#include "fw_status.h"
#include "registers.h"

fw_status_t sensor_init(sensor_registers_t *sensor);
fw_status_t sensor_set_sample(sensor_registers_t *sensor, uint8_t index, int32_t value);
fw_status_t sensor_read_average(const sensor_registers_t *sensor, int32_t *average);
fw_status_t sensor_apply_calibration(sensor_registers_t *sensor, int32_t offset);
fw_status_t sensor_mock_set_fault(sensor_registers_t *sensor, bool faulted);

#endif
