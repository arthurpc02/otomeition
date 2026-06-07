#ifndef REGISTERS_H
#define REGISTERS_H

#include <stdint.h>

#define GPIO_PIN_COUNT 32U
#define FLASH_SIZE_BYTES 4096U
#define SENSOR_SAMPLE_COUNT 8U

#define GPIO_CTRL_ENABLE_MASK (1U << 0)
#define GPIO_CTRL_OUTPUT_MASK (1U << 1)
#define GPIO_CTRL_PULLUP_MASK (1U << 2)

#define SENSOR_CTRL_ENABLE_MASK (1U << 0)
#define SENSOR_STATUS_READY_MASK (1U << 0)
#define SENSOR_STATUS_FAULT_MASK (1U << 1)

#define FLASH_CTRL_BUSY_MASK (1U << 0)
#define FLASH_CTRL_ERROR_MASK (1U << 1)

typedef struct {
    uint32_t ctrl;
    uint32_t direction;
    uint32_t pullup;
    uint32_t output;
    uint32_t input;
} gpio_registers_t;

typedef struct {
    uint32_t ctrl;
    uint32_t status;
    int32_t samples[SENSOR_SAMPLE_COUNT];
    int32_t calibration_offset;
} sensor_registers_t;

typedef struct {
    uint32_t ctrl;
    uint32_t status;
    uint8_t memory[FLASH_SIZE_BYTES];
} flash_registers_t;

typedef struct {
    gpio_registers_t gpio;
    sensor_registers_t sensor;
    flash_registers_t flash;
    uint32_t board_id;
    uint32_t firmware_version;
} board_registers_t;

#endif
