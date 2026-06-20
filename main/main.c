#include <string.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/uart.h"

#define UART_NUM    UART_NUM_0
#define BUF_SIZE    1024
#define CMD_SIZE    256

static QueueHandle_t uart_queue;

static void execute_command(char *cmd)
{
    if (strcmp(cmd, "help") == 0) {
        uart_write_bytes(UART_NUM, "\nCommands: help, tasks, baud <rate>\n", 36);
    } else if (strcmp(cmd, "tasks") == 0) {
        char buf[512];
        vTaskList(buf);
        uart_write_bytes(UART_NUM, "\n", 1);
        uart_write_bytes(UART_NUM, buf, strlen(buf));
    } else if (strncmp(cmd, "baud ", 5) == 0) {
        int rate = atoi(cmd + 5);
        if (rate > 0) {
            uart_set_baudrate(UART_NUM, rate);
            uart_write_bytes(UART_NUM, "\nBaud rate changed\n", 19);
        }
    } else {
        uart_write_bytes(UART_NUM, "\nUnknown command\n", 17);
    }
}

static void uart_shell_task(void *pvParameters)
{
    uart_event_t event;
    uint8_t data[CMD_SIZE];
    char cmd_buf[CMD_SIZE];
    int cmd_len = 0;

    uart_write_bytes(UART_NUM, "\nUART Shell Ready\n> ", 20);

    while (1) {
        if (xQueueReceive(uart_queue, &event, portMAX_DELAY)) {
            if (event.type == UART_DATA) {
                int len = uart_read_bytes(UART_NUM, data, event.size, portMAX_DELAY);
                for (int i = 0; i < len; i++) {
                    uart_write_bytes(UART_NUM, (char *)&data[i], 1);
                    if (data[i] == '\n' || data[i] == '\r') {
                        cmd_buf[cmd_len] = '\0';
                        if (cmd_len > 0)
                            execute_command(cmd_buf);
                        cmd_len = 0;
                        uart_write_bytes(UART_NUM, "\n> ", 3);
                    } else if (cmd_len < CMD_SIZE - 1) {
                        cmd_buf[cmd_len++] = data[i];
                    }
                }
            }
        }
    }
}

void app_main(void)
{
    uart_config_t uart_config = {
        .baud_rate  = 115200,
        .data_bits  = UART_DATA_8_BITS,
        .parity     = UART_PARITY_DISABLE,
        .stop_bits  = UART_STOP_BITS_1,
        .flow_ctrl  = UART_HW_FLOWCTRL_DISABLE,
    };

    uart_param_config(UART_NUM, &uart_config);
    uart_driver_install(UART_NUM, BUF_SIZE, BUF_SIZE, 10, &uart_queue, 0);
    xTaskCreate(uart_shell_task, "uart_shell", 4096, NULL, 5, NULL);
}
