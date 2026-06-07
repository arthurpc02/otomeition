#include "flash.h"

#include <stdbool.h>
#include <string.h>

static bool is_valid_range(uint32_t address, size_t length)
{
    if (length == 0U) {
        return false;
    }

    if (address >= FLASH_SIZE_BYTES) {
        return false;
    }

    return length <= (FLASH_SIZE_BYTES - address);
}

static fw_status_t flash_validate_access(const flash_registers_t *flash, uint32_t address, size_t length)
{
    if (flash == NULL) {
        return FW_ERR_NULL;
    }

    if ((flash->ctrl & FLASH_CTRL_BUSY_MASK) != 0U) {
        return FW_ERR_BUSY;
    }

    if ((flash->ctrl & FLASH_CTRL_ERROR_MASK) != 0U) {
        return FW_ERR_HW_FAULT;
    }

    if (!is_valid_range(address, length)) {
        return FW_ERR_OUT_OF_RANGE;
    }

    return FW_OK;
}

fw_status_t flash_init(flash_registers_t *flash)
{
    if (flash == NULL) {
        return FW_ERR_NULL;
    }

    flash->ctrl = 0U;
    flash->status = 0U;
    memset(flash->memory, 0xFF, sizeof(flash->memory));

    return FW_OK;
}

fw_status_t flash_erase(flash_registers_t *flash, uint32_t address, size_t length)
{
    fw_status_t status = flash_validate_access(flash, address, length);
    if (status != FW_OK) {
        return status;
    }

    memset(&flash->memory[address], 0xFF, length);
    return FW_OK;
}

fw_status_t flash_write(flash_registers_t *flash, uint32_t address, const uint8_t *data, size_t length)
{
    fw_status_t status;

    if (data == NULL) {
        return FW_ERR_NULL;
    }

    status = flash_validate_access(flash, address, length);
    if (status != FW_OK) {
        return status;
    }

    memcpy(&flash->memory[address], data, length);
    return FW_OK;
}

fw_status_t flash_read(const flash_registers_t *flash, uint32_t address, uint8_t *data, size_t length)
{
    fw_status_t status;

    if (data == NULL) {
        return FW_ERR_NULL;
    }

    status = flash_validate_access(flash, address, length);
    if (status != FW_OK) {
        return status;
    }

    memcpy(data, &flash->memory[address], length);
    return FW_OK;
}

fw_status_t flash_mock_set_busy(flash_registers_t *flash, bool busy)
{
    if (flash == NULL) {
        return FW_ERR_NULL;
    }

    if (busy) {
        flash->ctrl |= FLASH_CTRL_BUSY_MASK;
    } else {
        flash->ctrl &= ~FLASH_CTRL_BUSY_MASK;
    }

    return FW_OK;
}

fw_status_t flash_mock_set_error(flash_registers_t *flash, bool error)
{
    if (flash == NULL) {
        return FW_ERR_NULL;
    }

    if (error) {
        flash->ctrl |= FLASH_CTRL_ERROR_MASK;
    } else {
        flash->ctrl &= ~FLASH_CTRL_ERROR_MASK;
    }

    return FW_OK;
}
