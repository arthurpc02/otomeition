#include "sensor.h"

#include <stdbool.h>
#include <stddef.h>

static fw_status_t sensor_validate_ready(const sensor_registers_t *sensor)
{
    if (sensor == NULL) {
        return FW_ERR_NULL;
    }

    if ((sensor->status & SENSOR_STATUS_FAULT_MASK) != 0U) {
        return FW_ERR_HW_FAULT;
    }

    if ((sensor->status & SENSOR_STATUS_READY_MASK) == 0U) {
        return FW_ERR_BUSY;
    }

    return FW_OK;
}

fw_status_t sensor_init(sensor_registers_t *sensor)
{
    uint8_t index;

    if (sensor == NULL) {
        return FW_ERR_NULL;
    }

    sensor->ctrl = SENSOR_CTRL_ENABLE_MASK;
    sensor->status = SENSOR_STATUS_READY_MASK;
    sensor->calibration_offset = 0;

    for (index = 0U; index < SENSOR_SAMPLE_COUNT; index++) {
        sensor->samples[index] = 0;
    }

    return FW_OK;
}

fw_status_t sensor_set_sample(sensor_registers_t *sensor, uint8_t index, int32_t value)
{
    fw_status_t status = sensor_validate_ready(sensor);
    if (status != FW_OK) {
        return status;
    }

    if (index >= SENSOR_SAMPLE_COUNT) {
        return FW_ERR_OUT_OF_RANGE;
    }

    sensor->samples[index] = value;
    return FW_OK;
}

fw_status_t sensor_read_average(const sensor_registers_t *sensor, int32_t *average)
{
    int64_t sum = 0;
    uint8_t index;
    fw_status_t status;

    if (average == NULL) {
        return FW_ERR_NULL;
    }

    status = sensor_validate_ready(sensor);
    if (status != FW_OK) {
        return status;
    }

    for (index = 0U; index < SENSOR_SAMPLE_COUNT; index++) {
        sum += sensor->samples[index];
    }

    *average = (int32_t)(sum / SENSOR_SAMPLE_COUNT) + sensor->calibration_offset;
    return FW_OK;
}

fw_status_t sensor_apply_calibration(sensor_registers_t *sensor, int32_t offset)
{
    fw_status_t status = sensor_validate_ready(sensor);
    if (status != FW_OK) {
        return status;
    }

    sensor->calibration_offset = offset;
    return FW_OK;
}

fw_status_t sensor_mock_set_fault(sensor_registers_t *sensor, bool faulted)
{
    if (sensor == NULL) {
        return FW_ERR_NULL;
    }

    if (faulted) {
        sensor->status |= SENSOR_STATUS_FAULT_MASK;
    } else {
        sensor->status &= ~SENSOR_STATUS_FAULT_MASK;
    }

    return FW_OK;
}
