#include "uart_driver.h"

#include "driver/uart.h"
#include "driver/gpio.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include <string.h>

#define UART_PORT      UART_NUM_0
#define UART_TX_PIN    GPIO_NUM_1
#define UART_RX_PIN    GPIO_NUM_3
#define UART_BUF_SIZE  1024

void uart_init(int baudrate)
{
    uart_config_t config = {
        .baud_rate = baudrate,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT
    };

    uart_param_config(UART_PORT, &config);

    uart_set_pin(
        UART_PORT,
        UART_TX_PIN,
        UART_RX_PIN,
        UART_PIN_NO_CHANGE,
        UART_PIN_NO_CHANGE
    );

    uart_driver_install(
        UART_PORT,
        UART_BUF_SIZE * 2,
        0,
        0,
        NULL,
        0
    );
}

int uart_read(uint8_t *buffer, size_t len)
{
    if (!buffer || len == 0)
        return -1;

    int bytes_read = uart_read_bytes(
        UART_PORT,
        buffer,
        len,
        20 / portTICK_PERIOD_MS
    );

    return bytes_read;
}

int uart_write(const uint8_t *data, size_t len)
{
    if (!data || len == 0)
        return -1;

    int bytes_written = uart_write_bytes(
        UART_PORT,
        data,
        len
    );

    return bytes_written;
}