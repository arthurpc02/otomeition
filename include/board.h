#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>
#include <stdint.h>

#include "fw_status.h"
#include "registers.h"

#define BOARD_FIRMWARE_VERSION 0x00010000U

typedef struct {
    board_registers_t regs;
    bool jtag_connected;
    bool power_good;
    bool fault_injected;
} board_t;

fw_status_t board_init(board_t *board, uint32_t board_id);
fw_status_t board_reset(board_t *board);
fw_status_t board_inject_fault(board_t *board);
fw_status_t board_clear_fault(board_t *board);
fw_status_t board_validate_ready(const board_t *board);

#endif
