# Firmware Lab Sim

Small firmware-style C project for practicing unit testing, containers, and CI/CD.

The code simulates a board with memory-mapped register-like structs, GPIO, flash, and sensor drivers. It is intentionally deterministic and hardware-free so tests can exercise normal behavior, defensive validation, and injected fault paths.

## Layout

```text
include/    Public driver headers and register definitions
src/        Firmware-style driver implementations and smoke executable
```

## Build

```bash
cmake -S . -B build
cmake --build build
./build/firmware_lab
```

## Modules

- `board`: mock board lifecycle, readiness checks, and fault injection
- `gpio`: pin configuration, output writes, input reads, and mock input control
- `flash`: erase, write, read, busy simulation, and hardware error simulation
- `sensor`: sample storage, calibration, average reading, and fault simulation

## Testing Ideas

- Null pointer validation returns `FW_ERR_NULL`
- GPIO rejects invalid pins and writes to input pins
- Flash rejects zero-length and out-of-range transfers
- Flash returns `FW_ERR_BUSY` while the busy bit is set
- Sensor returns `FW_ERR_HW_FAULT` when the fault bit is set
- Board readiness detects power, JTAG, firmware version, and injected faults
