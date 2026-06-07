#ifndef FLASH_H
#define FLASH_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "fw_status.h"
#include "registers.h"

fw_status_t flash_init(flash_registers_t *flash);
fw_status_t flash_erase(flash_registers_t *flash, uint32_t address, size_t length);
fw_status_t flash_write(flash_registers_t *flash, uint32_t address, const uint8_t *data, size_t length);
fw_status_t flash_read(const flash_registers_t *flash, uint32_t address, uint8_t *data, size_t length);
fw_status_t flash_mock_set_busy(flash_registers_t *flash, bool busy);
fw_status_t flash_mock_set_error(flash_registers_t *flash, bool error);

#endif
