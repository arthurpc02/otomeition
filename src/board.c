#include "board.h"

#include "flash.h"
#include "gpio.h"
#include "sensor.h"

fw_status_t board_init(board_t *board, uint32_t board_id)
{
    fw_status_t status;

    if (board == NULL) {
        return FW_ERR_NULL;
    }

    board->regs.board_id = board_id;
    board->regs.firmware_version = BOARD_FIRMWARE_VERSION;
    board->jtag_connected = true;
    board->power_good = true;
    board->fault_injected = false;

    status = gpio_init(&board->regs.gpio);
    if (status != FW_OK) {
        return status;
    }

    status = sensor_init(&board->regs.sensor);
    if (status != FW_OK) {
        return status;
    }

    return flash_init(&board->regs.flash);
}

fw_status_t board_reset(board_t *board)
{
    if (board == NULL) {
        return FW_ERR_NULL;
    }

    return board_init(board, board->regs.board_id);
}

fw_status_t board_inject_fault(board_t *board)
{
    if (board == NULL) {
        return FW_ERR_NULL;
    }

    board->fault_injected = true;
    board->power_good = false;
    return sensor_mock_set_fault(&board->regs.sensor, true);
}

fw_status_t board_clear_fault(board_t *board)
{
    if (board == NULL) {
        return FW_ERR_NULL;
    }

    board->fault_injected = false;
    board->power_good = true;
    return sensor_mock_set_fault(&board->regs.sensor, false);
}

fw_status_t board_validate_ready(const board_t *board)
{
    if (board == NULL) {
        return FW_ERR_NULL;
    }

    if (!board->power_good || board->fault_injected) {
        return FW_ERR_HW_FAULT;
    }

    if (!board->jtag_connected) {
        return FW_ERR_TIMEOUT;
    }

    if (board->regs.firmware_version != BOARD_FIRMWARE_VERSION) {
        return FW_ERR_CRC;
    }

    return FW_OK;
}
