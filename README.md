# FreeRTOS Learning Project — UART Command Shell

## Description
A UART command shell built on ESP32 using FreeRTOS and ESP-IDF. Built to understand core FreeRTOS concepts — task creation, preemptive scheduling, queues, and ISR-safe operations.

## Hardware
- ESP32 development board

## Software
- ESP-IDF v6.0 (CLI, no IDE)

## What we built
A UART command shell that accepts commands over serial and responds in real time.

### Commands
- `help` — list available commands
- `tasks` — display all running FreeRTOS tasks with state, priority, and stack watermark
- `baud <rate>` — change UART baud rate at runtime

## Key FreeRTOS concepts covered
- Task creation with `xTaskCreate()`
- Queue-based UART event handling via `uart_driver_install()`
- Blocking with `portMAX_DELAY` and task state transitions
- `vTaskList()` for runtime task inspection
- ISR-safe queue operations (`xQueueSendFromISR`, `pxHigherPriorityTaskWoken`)

## Environment setup
```bash
get_idf
```

## Build
```bash
idf.py build
```

## Flash and monitor
```bash
idf.py -p /dev/ttyUSB0 flash monitor
```
