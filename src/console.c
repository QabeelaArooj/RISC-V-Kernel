
#include "kernel/console.h"

#define UART0 0x10000000UL

static volatile unsigned char *uart =
    (volatile unsigned char *)UART0;

static volatile unsigned char *uart_lsr =
    (volatile unsigned char *)(UART0 + 5);

void console_putc(char c)
{
    while ((*uart_lsr & 0x20) == 0) {
    }

    *uart = (unsigned char)c;
}

void console_puts(const char *s)
{
    while (*s) {
        if (*s == '\n') {
            console_putc('\r');
        }

        console_putc(*s++);
    }
}

void console_putint(unsigned int n)
{
    char buffer[12];
    int i = 0;

    if (n == 0) {
        console_putc('0');
        return;
    }

    while (n > 0) {
        buffer[i++] = '0' + (n % 10);
        n /= 10;
    }

    while (i > 0) {
        console_putc(buffer[--i]);
    }
}

char console_getc(void)
{
    while ((*uart_lsr & 0x01) == 0) {
    }

    return (char)*uart;
}
