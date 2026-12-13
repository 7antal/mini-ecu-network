# mini-ecu-network

Bare-metal C firmware for a small simulated vehicle network: STM32H753 ECUs in **Renode**, all drivers written at register level (no HAL).

```
 ECU A (sensor)  --CAN-->  ECU B (gateway)  --LIN-->  ECU C (actuator)
 reads a value             CAN -> decision -> LIN      LED / fan
```

## Setup (macOS)
```
brew install renode/tap/renode
brew install --cask gcc-arm-embedded
```

## Build and run
```
make          # -> build/ecu_a.elf
make run      # opens Renode; a UART window shows the output
```
Expected output: `ECU A: smoke test OK`

Debug: `arm-none-eabi-gdb build/ecu_a.elf` then `target remote :3333`

## Layout
| Path | What |
|---|---|
| `startup/` | vector table + Reset_Handler (C) |
| `linker/` | memory map: code in FLASH 0x08000000, RAM in DTCM 0x20000000 |
| `drivers/` | your register-level drivers (`.h` = API, `.c` = you write) |
| `apps/ecu_a/` | ECU A application |
| `renode/` | Renode scripts |
| `tests/` | host unit tests (Week 3+) |

## Plan
- [ ] **Week 1** - RCC, GPIO, UART (polling TX, interrupt RX + ring buffer), SysTick
- [ ] **Week 2** - FDCAN driver: init, bit timing, filters, TX/RX; two ECUs on a Renode CAN hub
- [ ] **Week 3** - LIN stack over UART: break/sync, PID parity, checksums, schedule table
- [ ] **Week 4** - Gateway integration, error handling, unit tests, Robot tests in CI

## Notes
- Renode does not model `RCC_APB1LENR` (warning in log). Still write it: real silicon needs it.
