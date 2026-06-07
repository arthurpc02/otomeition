#ifndef GPIO_H
#define GPIO_H

#include <stdbool.h>
#include <stdint.h>

#include "fw_status.h"
#include "registers.h"

fw_status_t gpio_init(gpio_registers_t *gpio);
fw_status_t gpio_configure_pin(gpio_registers_t *gpio, uint8_t pin, bool output, bool pullup);
fw_status_t gpio_write_pin(gpio_registers_t *gpio, uint8_t pin, bool value);
fw_status_t gpio_read_pin(const gpio_registers_t *gpio, uint8_t pin, bool *value);
fw_status_t gpio_mock_set_input(gpio_registers_t *gpio, uint8_t pin, bool value);

#endif
