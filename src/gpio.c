#include "gpio.h"

#include <stddef.h>

static bool is_valid_pin(uint8_t pin)
{
    return pin < GPIO_PIN_COUNT;
}

fw_status_t gpio_init(gpio_registers_t *gpio)
{
    if (gpio == NULL) {
        return FW_ERR_NULL;
    }

    gpio->ctrl = GPIO_CTRL_ENABLE_MASK;
    gpio->direction = 0U;
    gpio->pullup = 0U;
    gpio->output = 0U;
    gpio->input = 0U;

    return FW_OK;
}

fw_status_t gpio_configure_pin(gpio_registers_t *gpio, uint8_t pin, bool output, bool pullup)
{
    if (gpio == NULL) {
        return FW_ERR_NULL;
    }

    if (!is_valid_pin(pin)) {
        return FW_ERR_OUT_OF_RANGE;
    }

    if ((gpio->ctrl & GPIO_CTRL_ENABLE_MASK) == 0U) {
        return FW_ERR_INVALID_ARG;
    }

    if (output) {
        gpio->direction |= (1U << pin);
    } else {
        gpio->direction &= ~(1U << pin);
    }

    if (pullup) {
        gpio->pullup |= (1U << pin);
    } else {
        gpio->pullup &= ~(1U << pin);
    }

    return FW_OK;
}

fw_status_t gpio_write_pin(gpio_registers_t *gpio, uint8_t pin, bool value)
{
    if (gpio == NULL) {
        return FW_ERR_NULL;
    }

    if (!is_valid_pin(pin)) {
        return FW_ERR_OUT_OF_RANGE;
    }

    if ((gpio->direction & (1U << pin)) == 0U) {
        return FW_ERR_INVALID_ARG;
    }

    if (value) {
        gpio->output |= (1U << pin);
        gpio->input |= (1U << pin);
    } else {
        gpio->output &= ~(1U << pin);
        gpio->input &= ~(1U << pin);
    }

    return FW_OK;
}

fw_status_t gpio_read_pin(const gpio_registers_t *gpio, uint8_t pin, bool *value)
{
    if (gpio == NULL || value == NULL) {
        return FW_ERR_NULL;
    }

    if (!is_valid_pin(pin)) {
        return FW_ERR_OUT_OF_RANGE;
    }

    *value = (gpio->input & (1U << pin)) != 0U;
    return FW_OK;
}

fw_status_t gpio_mock_set_input(gpio_registers_t *gpio, uint8_t pin, bool value)
{
    if (gpio == NULL) {
        return FW_ERR_NULL;
    }

    if (!is_valid_pin(pin)) {
        return FW_ERR_OUT_OF_RANGE;
    }

    if (value) {
        gpio->input |= (1U << pin);
    } else {
        gpio->input &= ~(1U << pin);
    }

    return FW_OK;
}
