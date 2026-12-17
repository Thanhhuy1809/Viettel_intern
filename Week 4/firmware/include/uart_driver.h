#ifndef UART_DRIVER_H
#define UART_DRIVER_H

#include <stdint.h>

void uart_putc(char c);
void uart_puts(const char *s);
void uart_put_hex32(uint32_t value);
void uart_put_dec(uint32_t value);

#endif
