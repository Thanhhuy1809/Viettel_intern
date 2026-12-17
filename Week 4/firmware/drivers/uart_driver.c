#include <stdint.h>
#include "uart_driver.h"

#define UART0_BASE       0x10000000UL

#define UART_THR         0x00
#define UART_LSR         0x05
#define UART_LSR_THRE    (1U << 5)

static volatile uint8_t * const uart =
    (volatile uint8_t *)UART0_BASE;

void uart_putc(char c)
{
    while ((uart[UART_LSR] & UART_LSR_THRE) == 0U) {
        /* Wait for UART transmitter */
    }

    uart[UART_THR] = (uint8_t)c;
}

void uart_puts(const char *s)
{
    while (*s != '\0') {
        if (*s == '\n') {
            uart_putc('\r');
        }

        uart_putc(*s++);
    }
}

void uart_put_hex32(uint32_t value)
{
    static const char hex[] = "0123456789ABCDEF";

    uart_puts("0x");

    for (int shift = 28; shift >= 0; shift -= 4) {
        uart_putc(hex[(value >> (unsigned int)shift) & 0xFU]);
    }
}

void uart_put_dec(uint32_t value)
{
    char buffer[10];
    unsigned int count = 0;

    if (value == 0U) {
        uart_putc('0');
        return;
    }

    while (value > 0U) {
        buffer[count++] = (char)('0' + (value % 10U));
        value /= 10U;
    }

    while (count > 0U) {
        uart_putc(buffer[--count]);
    }
}
