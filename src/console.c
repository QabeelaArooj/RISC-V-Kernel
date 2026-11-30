
#include "kernel/console.h"

#define UART0 0x10000000UL

static volatile unsigned char *uart =
    (volatile unsigned char *)UART0;

void console_putc(char c)
{
    *uart = (unsigned char)c;
}

void console_puts(const char *s)
{
    while (*s) {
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
