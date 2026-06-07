#ifndef FW_STATUS_H
#define FW_STATUS_H

typedef enum {
    FW_OK = 0,
    FW_ERR_NULL = -1,
    FW_ERR_INVALID_ARG = -2,
    FW_ERR_OUT_OF_RANGE = -3,
    FW_ERR_BUSY = -4,
    FW_ERR_TIMEOUT = -5,
    FW_ERR_HW_FAULT = -6,
    FW_ERR_CRC = -7
} fw_status_t;

#endif
