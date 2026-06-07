#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "board.h"
#include "flash.h"
#include "gpio.h"
#include "sensor.h"

static int fail_if_error(const char *operation, fw_status_t status)
{
    if (status != FW_OK) {
        printf("%s failed with status %d\n", operation, status);
        return 1;
    }

    printf("%s passed\n", operation);
    return 0;
}

int main(void)
{
    board_t board;
    bool gpio_value = false;
    int32_t average = 0;
    const uint8_t payload[] = {0x41, 0x4D, 0x44, 0x21};
    uint8_t readback[sizeof(payload)] = {0U};

    if (fail_if_error("board_init", board_init(&board, 0xA001U)) != 0) {
        return 1;
    }

    if (fail_if_error("board_validate_ready", board_validate_ready(&board)) != 0) {
        return 1;
    }

    if (fail_if_error("gpio_configure_pin", gpio_configure_pin(&board.regs.gpio, 3U, true, false)) != 0) {
        return 1;
    }

    if (fail_if_error("gpio_write_pin", gpio_write_pin(&board.regs.gpio, 3U, true)) != 0) {
        return 1;
    }

    if (fail_if_error("gpio_read_pin", gpio_read_pin(&board.regs.gpio, 3U, &gpio_value)) != 0) {
        return 1;
    }

    printf("gpio pin 3 value: %s\n", gpio_value ? "high" : "low");

    if (fail_if_error("flash_write", flash_write(&board.regs.flash, 0U, payload, sizeof(payload))) != 0) {
        return 1;
    }

    if (fail_if_error("flash_read", flash_read(&board.regs.flash, 0U, readback, sizeof(readback))) != 0) {
        return 1;
    }

    printf("flash readback: %02X %02X %02X %02X\n", readback[0], readback[1], readback[2], readback[3]);

    for (uint8_t index = 0U; index < SENSOR_SAMPLE_COUNT; index++) {
        if (fail_if_error("sensor_set_sample", sensor_set_sample(&board.regs.sensor, index, 100 + index)) != 0) {
            return 1;
        }
    }

    if (fail_if_error("sensor_apply_calibration", sensor_apply_calibration(&board.regs.sensor, -2)) != 0) {
        return 1;
    }

    if (fail_if_error("sensor_read_average", sensor_read_average(&board.regs.sensor, &average)) != 0) {
        return 1;
    }

    printf("sensor average: %d\n", average);
    return 0;
}
