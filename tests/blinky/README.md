# Blinky Test

Demonstrates LomRTOS with three concurrent tasks blinking the Nucleo-F439ZI onboard LEDs at different rates.

## Tasks

| Task | LED | Rate |
|------|-----|------|
| blink_task | Blue (PB7) | 500ms |
| blink_task2 | Red (PB14) | 250ms |
| blink_task3 | Green (PB0) | 750ms |

## Build and Flash

```bash
make flash
```

## Requirements
- arm-none-eabi-gcc
- OpenOCD
- st-flash
